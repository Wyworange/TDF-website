/* keys.h · 按键换时区（不用连电脑）
 *
 * 按 1 → 地图盘转一个时区（+1 小时，15°）；按 0 → 回到真正的黎明。
 * 三种按法，效果一样：
 *   1. 蓝牙键盘（BLE）直接连唱片机 —— 完全不需要电脑。
 *      第一次：键盘进入配对模式，唱片机会自己找到它、配对并记住；以后开机自动重连。
 *      键盘必须支持「蓝牙低功耗 / BLE」（老式只有经典蓝牙的键盘连不上）。
 *   2. 同一个 Wi-Fi 下，手机/任何电脑打开 http://dawn.local（或串口打印的 IP），
 *      按键盘 1 或点按钮。
 *   3. 插着 USB 调试时，串口监视器里输入 1 回车。
 *
 * 需要的库：NimBLE-Arduino（2.x，库管理器里搜 NimBLE）。
 * 不想用蓝牙：把 USE_BLE_KEYBOARD 改成 0，网页和串口照常能用。
 */
#pragma once
#include <atomic>
#include <WebServer.h>
#include <ESPmDNS.h>

#define USE_BLE_KEYBOARD 0
const int KEY_STEP_H = 1;          // 每按一次 1 加几小时；想反方向转就改成 -1

int offsetHours = 0;               // 0 = 真正的黎明；1–23 = 唱针指向「当地时间是 6 点 + N 小时」的地方
std::atomic<int>  keySteps{0};     // 蓝牙任务 / 网页 / 串口 → 主循环
std::atomic<bool> keyReset{false};

/* ---------------- 蓝牙键盘 ---------------- */
#if USE_BLE_KEYBOARD
#include <NimBLEDevice.h>

static void keyHit(uint8_t usage) {                  // HID 键码
  if (usage == 0x1E || usage == 0x59) keySteps++;    // 主键盘 1 / 小键盘 1
  else if (usage == 0x27 || usage == 0x62) keyReset = true;   // 主键盘 0 / 小键盘 0
}

static uint8_t kbPrev[6];
static void kbKeys(const uint8_t* k, size_t n) {     // 只认「新按下」的键，按住不放不会连发
  uint8_t now[6] = {0};
  for (size_t i = 0; i < n && i < 6; i++) now[i] = k[i];
  for (int i = 0; i < 6; i++) {
    if (now[i] < 4) continue;                        // 0 = 空，1–3 = 错误码
    bool was = false;
    for (int j = 0; j < 6; j++) if (kbPrev[j] == now[i]) was = true;
    if (!was) keyHit(now[i]);
  }
  memcpy(kbPrev, now, 6);
}

// 启动报告：固定 8 字节 [修饰键, 保留, 键1..键6]
static void onBootReport(NimBLERemoteCharacteristic*, uint8_t* p, size_t n, bool) { if (n >= 3) kbKeys(p + 2, n - 2); }
// 普通报告：只认 8 字节的键盘报告（音量键之类的多媒体报告长度不同，忽略）
static void onReport(NimBLERemoteCharacteristic*, uint8_t* p, size_t n, bool) { if (n == 8) kbKeys(p + 2, 6); }

static const NimBLEAdvertisedDevice* kbFound = nullptr;
static volatile bool kbConnected = false;

class KbScanCB : public NimBLEScanCallbacks {
  void onResult(const NimBLEAdvertisedDevice* d) override {
    if (kbFound) return;
    if (d->isAdvertisingService(NimBLEUUID((uint16_t)0x1812)) || NimBLEDevice::isBonded(d->getAddress())) {
      kbFound = d;
      NimBLEDevice::getScan()->stop();
    }
  }
} kbScanCB;

class KbClientCB : public NimBLEClientCallbacks {
  void onDisconnect(NimBLEClient*, int reason) override { kbConnected = false; Serial.printf("keyboard disconnected (%d)\n", reason); }
} kbClientCB;

static bool kbConnect(NimBLEClient* c, const NimBLEAdvertisedDevice* d) {
  if (!c->connect(d)) return false;
  c->secureConnection();                             // 配对 + 记住（键盘不加密就不发按键）
  NimBLERemoteService* hid = c->getService(NimBLEUUID((uint16_t)0x1812));
  if (!hid) return false;
  bool ok = false;
  NimBLERemoteCharacteristic* boot = hid->getCharacteristic(NimBLEUUID((uint16_t)0x2A22));
  NimBLERemoteCharacteristic* mode = hid->getCharacteristic(NimBLEUUID((uint16_t)0x2A4E));
  if (boot && mode && boot->canNotify()) {           // 优先用启动模式：所有键盘格式都一样
    uint8_t bootMode = 0;
    mode->writeValue(&bootMode, 1, false);
    ok = boot->subscribe(true, onBootReport);
  }
  if (!ok)
    for (auto* ch : hid->getCharacteristics(true))
      if (ch->getUUID() == NimBLEUUID((uint16_t)0x2A4D) && ch->canNotify()) ok |= ch->subscribe(true, onReport);
  return ok;
}

static void kbTask(void*) {                          // 独立任务：下载鸟叫时也能随时收按键
  NimBLEScan* scan = NimBLEDevice::getScan();
  scan->setScanCallbacks(&kbScanCB, false);
  scan->setActiveScan(true);
  scan->setInterval(400); scan->setWindow(60);       // 低占空比扫描，少抢 Wi-Fi 的天线时间
  NimBLEClient* c = NimBLEDevice::createClient();
  c->setClientCallbacks(&kbClientCB, false);
  for (;;) {
    kbFound = nullptr;
    scan->start(0, false, true);                     // 一直找，直到看到键盘
    while (!kbFound) vTaskDelay(pdMS_TO_TICKS(100));
    vTaskDelay(pdMS_TO_TICKS(100));
    if (kbConnect(c, kbFound)) {
      kbConnected = true; memset(kbPrev, 0, 6);
      Serial.println("keyboard connected");
      while (c->isConnected()) vTaskDelay(pdMS_TO_TICKS(500));
      kbConnected = false;
    } else {
      Serial.println("keyboard connect failed, retrying");
      if (c->isConnected()) c->disconnect();
      vTaskDelay(pdMS_TO_TICKS(2000));
    }
  }
}
#endif

/* ---------------- 网页遥控（同一个 Wi-Fi 下的手机/电脑） ---------------- */
WebServer web(80);
static const char PAGE[] PROGMEM = R"HTML(<!doctype html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>黎明鸟鸣唱片机</title>
<style>body{font-family:sans-serif;text-align:center;padding:2em;background:#111;color:#eee}
button{font-size:1.4em;padding:.7em 1.2em;margin:.4em;border-radius:12px;border:0}
#o{font-size:3em;margin:.5em}</style></head><body>
<h2>黎明鸟鸣唱片机</h2><div id="o">…</div>
<button onclick="k(1)">+1 小时（按 1）</button><button onclick="k(0)">回到黎明（按 0）</button>
<script>
function show(t){document.getElementById('o').textContent=t=='0'?'黎明 06:00':'06:00 +'+t+' h'}
function k(c){fetch('/k?c='+c).then(r=>r.text()).then(show)}
document.addEventListener('keydown',e=>{if(e.key=='1')k(1);if(e.key=='0')k(0)});
fetch('/k').then(r=>r.text()).then(show);
</script></body></html>)HTML";

void keysBegin() {
#if USE_BLE_KEYBOARD
  NimBLEDevice::init("Dawn Turntable");
  NimBLEDevice::setSecurityAuth(true, false, true);              // 绑定，不需要输入配对码
  NimBLEDevice::setSecurityIOCap(BLE_HS_IO_NO_INPUT_OUTPUT);
  xTaskCreatePinnedToCore(kbTask, "kb", 6144, nullptr, 1, nullptr, 0);
#endif
  web.on("/", [] { web.send_P(200, "text/html", PAGE); });
  web.on("/k", [] {
    String c = web.arg("c");
    int shown = offsetHours;
    if (c == "1") { keySteps++; shown = ((offsetHours + KEY_STEP_H) % 24 + 24) % 24; }
    if (c == "0") { keyReset = true; shown = 0; }
    web.send(200, "text/plain", String(shown));
  });
  web.begin();
  MDNS.begin("dawn");
  MDNS.addService("http", "tcp", 80);
  Serial.printf("remote: http://dawn.local  or  http://%s\n", WiFi.localIP().toString().c_str());
}

void keysPoll() {                                    // 在 serviceMap() 里调用
  web.handleClient();
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '1') keySteps++;
    if (c == '0') keyReset = true;
  }
}
