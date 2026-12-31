/* PLASMAadv v0.1.1 - Cardputer ADV (ESP32-S3) BLE gamepad pendant for Proma MyPlasm + rev0.3b virtual table UI.
 * BLE gamepad: ESP32-BLE-Gamepad 0.8.0 + NimBLE-Arduino, same configuration as PLASMAcyd (read-only source
 * codebot-plasmacyd/wt-35/test-ble-35). UI: plasmaadv_ui.h = rev0.3 mock draw code on the BOTcorps v1.2.37 helpers.
 * Build only. Not flashed here. */
#include <M5Cardputer.h>
#include <BleGamepad.h>
#include <math.h>
#include "lvsrc/live/lv_core.h"
#include "plasmaadv_ui.h"

static const char *kDeviceName = "PLASMAadv";
BleGamepad bleGamepad(kDeviceName, "PLASMAbot", 100);

static const int16_t AXIS_MIN = -32767, AXIS_MAX = 32767, AXIS_CTR = 0;
static const int16_t TRIG_OFF = 0, TRIG_ON = 0x7FFF;
static const uint32_t kStopPulseMs = 200;
static const uint32_t kSelectPulseMs = 200;
static const uint32_t kFlashMs = 1500;

static bool gWasConnected = false;
static uint32_t gSelectPulse = 0, gStopPulse = 0;
static bool gStartHeld = false;
static bool gEnterWas = false;
static uint32_t gEnterDownMs = 0;
static bool gEnterLong = false;

static float gX = 0, gY = 0;
static int gSpeed = 100;
static bool gPlasma = false;
static bool gRunning = false;
static bool gStopped = false;
static bool gLegend = false;
static uint32_t gXY0Flash = 0, gZ0Flash = 0;
static bool gLWas = false, gOWas = false, gPWas = false, gMWas = false, gNWas = false, gKWas = false;
static const char *gZ = "--";
static uint32_t gLastMs = 0;

static float gTX[256], gTY[256];
static int gTrailN = 0;
static bool gTrailOn = false;

static M5Canvas canvas(&M5Cardputer.Display);

static void sendNeutral()
{
    bleGamepad.resetButtons();
    bleGamepad.release(BUTTON_5); bleGamepad.release(BUTTON_6);
    bleGamepad.releaseStart(); bleGamepad.releaseSelect();
    bleGamepad.setHat(HAT_CENTERED);
    bleGamepad.setLeftThumb(AXIS_CTR, AXIS_CTR);
    bleGamepad.setRightThumb(AXIS_CTR, AXIS_CTR);
    bleGamepad.setAccelerator(TRIG_OFF);
    bleGamepad.setBrake(TRIG_OFF);
    if (bleGamepad.isConnected()) bleGamepad.sendReport();
}

static void beginGamepad()
{
    BleGamepadConfiguration cfg;
    cfg.setControllerType(CONTROLLER_TYPE_GAMEPAD);
    cfg.setAutoReport(false);
    cfg.setButtonCount(16);
    cfg.setHatSwitchCount(1);
    cfg.setIncludeStart(true);
    cfg.setIncludeSelect(true);
    cfg.setWhichAxes(true, true, true, false, false, true, false, false);
    cfg.setWhichSimulationControls(false, false, true, true, false);
    cfg.setSimulationMin(TRIG_OFF);
    cfg.setSimulationMax(TRIG_ON);
    cfg.setAxesMin(AXIS_MIN);
    cfg.setAxesMax(AXIS_MAX);
    cfg.setTXPowerLevel(9);
    bleGamepad.begin(&cfg);
    bleGamepad.setTXPowerLevel(9);
    sendNeutral();
}

static bool key(char c) { return M5Cardputer.Keyboard.isKeyPressed(c); }

static void trailAdd(float x, float y)
{
    if (gTrailN && fabsf(gTX[gTrailN - 1] - x) < 0.05f && fabsf(gTY[gTrailN - 1] - y) < 0.05f) return;
    if (gTrailN < 256) { gTX[gTrailN] = x; gTY[gTrailN] = y; ++gTrailN; }
    else { memmove(gTX, gTX + 1, sizeof(float) * 255); memmove(gTY, gTY + 1, sizeof(float) * 255); gTX[255] = x; gTY[255] = y; }
}

void setup()
{
    auto cfg = M5.config();
    M5Cardputer.begin(cfg, true);
    M5Cardputer.Display.setRotation(1);
    canvas.setColorDepth(16);
    canvas.createSprite(240, 135);
    lv_theme = 22;
    lv_now = 2400;
    lv_rain = 1;
    pal_init();
    pa_live = true;
    beginGamepad();
    gLastMs = millis();
}

static void drawLive(bool link, int jx, int jy, uint32_t now)
{
    St s{};
    s.link = link;
    s.x = gX; s.y = gY;
    s.spd = gSpeed;
    s.z = gZ;
    s.plasma = gPlasma;
    s.jx = jx; s.jy = jy;
    s.xy0 = gXY0Flash && (now - gXY0Flash) < kFlashMs;
    s.z0 = !s.xy0 && gZ0Flash && (now - gZ0Flash) < kFlashMs;
    s.hold = gStartHeld && !gEnterLong;
    s.cut = gRunning;
    s.stopped = gStopped && !gRunning;
    if (!link) { s.id = S_BOOT; s.mode = "BOOT"; s.ble = "BLE NO LINK"; }
    else { s.id = S_IDLE; s.mode = gRunning ? "CUT" : s.stopped ? "STOP" : gStartHeld ? "START" : "JOG"; s.ble = "BLE LINKED"; }
    if (gLegend) { s.id = S_LEGEND; s.mode = "KEYS"; }
    pa_lx = gTX; pa_ly = gTY; pa_live_n = gTrailOn ? gTrailN : 0;
    pa_render(s);
    const uint16_t *px = scr;
    canvas.pushImage(0, 0, 240, 135, px);
    canvas.pushSprite(0, 0);
}

void loop()
{
    M5Cardputer.update();
    const uint32_t now = millis();
    float dt = (now - gLastMs) / 1000.0f; if (dt > 0.2f) dt = 0.2f;
    gLastMs = now;
    const bool link = bleGamepad.isConnected();

    if (link && !gWasConnected) sendNeutral();
    if (!link && gWasConnected) { sendNeutral(); gStartHeld = false; gSelectPulse = 0; gStopPulse = 0; }
    gWasConnected = link;

    const bool kL = key(','), kR = key('/'), kD = key('.'), kU = key(';');
    const bool zU = key('['), zD = key(']');
    const bool kO = key('o'), kP = key('p'), kLp = key('l'), kM = key('m'), kN = key('n'), kK = key('k');
    const bool enter = M5Cardputer.Keyboard.keysState().enter;
    const bool esc = key((char)0x60);
    const bool space = key(' ');

    if (kK && !gKWas) gLegend = !gLegend;
    gKWas = kK;
    if (kM && !gMWas) gSpeed = 100;
    if (kN && !gNWas) gSpeed = 10;
    gMWas = kM; gNWas = kN;
    if (kLp && !gLWas) gPlasma = !gPlasma;
    gLWas = kLp;

    int jx = (kR ? 1 : 0) - (kL ? 1 : 0);
    int jy = (kU ? 1 : 0) - (kD ? 1 : 0);
    if (zU && !zD) gZ = "UP"; else if (zD && !zU) gZ = "DOWN"; else if (gZ0Flash && (now - gZ0Flash) < kFlashMs) gZ = "0"; else gZ = "--";

    const float v = gSpeed == 10 ? 0.2f : 2.0f;
    if (jx || jy) {
        const float n = (jx && jy) ? 0.70710678f : 1.0f;
        gX += jx * v * n * dt; gY += jy * v * n * dt;
        if (gX < 0) gX = 0; if (gX > 120) gX = 120;
        if (gY < 0) gY = 0; if (gY > 60) gY = 60;
        if (!gRunning) gStopped = false;
    }
    if (gRunning && gPlasma) { gTrailOn = true; trailAdd(gX, gY); }

    if (kO && !gOWas) { gX = 0; gY = 0; gXY0Flash = now ? now : 1; gTrailN = 0; gTrailOn = false; gSelectPulse = now ? now : 1; }
    gOWas = kO;
    if (kP && !gPWas) gZ0Flash = now ? now : 1;
    gPWas = kP;

    if (enter && !gEnterWas) { gEnterDownMs = now; gEnterLong = false; gStartHeld = true; gStopPulse = 0; }
    if (enter && gStartHeld && !gEnterLong && (now - gEnterDownMs) >= 2000) {
        gEnterLong = true; gRunning = true; gStopped = false; gTrailN = 0;
        if (gPlasma) { gTrailOn = true; trailAdd(gX, gY); }
    }
    if (!enter && gEnterWas) {
        if (gStartHeld && !gEnterLong) { gStopPulse = now ? now : 1; gRunning = false; gStopped = true; }
        gStartHeld = false;
    }
    gEnterWas = enter;
    static bool stopWas = false;
    const bool stopKey = esc || space;
    if (stopKey && !stopWas) { gStopPulse = now ? now : 1; gRunning = false; gStopped = true; gStartHeld = false; }
    stopWas = stopKey;

    if (link) {
        int16_t ax = AXIS_CTR, ay = AXIS_CTR; signed char hat = HAT_CENTERED;
        if (jx < 0) { ax = AXIS_MIN; hat = HAT_LEFT; } else if (jx > 0) { ax = AXIS_MAX; hat = HAT_RIGHT; }
        if (jy > 0) { ay = AXIS_MIN; if (jx == 0) hat = HAT_UP; }
        else if (jy < 0) { ay = AXIS_MAX; if (jx == 0) hat = HAT_DOWN; }
        bleGamepad.setLeftThumb(ax, ay);
        bleGamepad.setHat(hat);
        int16_t rz = AXIS_CTR;
        if (zU && !zD) rz = AXIS_MIN; else if (zD && !zU) rz = AXIS_MAX;
        bleGamepad.setRightThumb(AXIS_CTR, rz);
        const bool jogging = jx || jy || rz != AXIS_CTR;
        if (jogging && gSpeed == 100) bleGamepad.press(BUTTON_6); else bleGamepad.release(BUTTON_6);
        bleGamepad.setAccelerator((jogging && gSpeed == 10) ? TRIG_ON : TRIG_OFF);
        if (gPlasma) bleGamepad.press(BUTTON_5); else bleGamepad.release(BUTTON_5);
        if (kP) bleGamepad.setBrake(TRIG_ON); else bleGamepad.setBrake(TRIG_OFF);

        if (gSelectPulse) { if (now - gSelectPulse < kSelectPulseMs) bleGamepad.pressSelect(); else { bleGamepad.releaseSelect(); gSelectPulse = 0; } }
        else bleGamepad.releaseSelect();

        if (gStartHeld && enter) bleGamepad.pressStart();
        else if (gStopPulse) { if (now - gStopPulse < kStopPulseMs) bleGamepad.pressStart(); else { bleGamepad.releaseStart(); gStopPulse = 0; } }
        else bleGamepad.releaseStart();

        bleGamepad.sendReport();
    }

    drawLive(link, jx, jy, now);
    delay(10);
}
