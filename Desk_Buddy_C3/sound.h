// ============================================================================
//  sound.h (3.6) - his speaker and microphone (S3 board only).
//    Speaker chip ES8311, microphone chip ES7210, both on the shared wires.
//    16,000 samples a second, one channel. Recordings are squeezed to a quarter
//    of the size (IMA ADPCM), about 8 KB a second, and kept in PSRAM until
//    memos.h puts them away.
//  The chips' start-up settings follow Espressif's own drivers (Apache 2.0, see NOTICES.md).
//  One task on the other core does the listening and playing, so a busy screen
//  never makes the sound stutter. Everything here is called from the main loop.
// ============================================================================
#pragma once
#if BUDDY_S3
#include <driver/i2s.h>

#define SND_RATE   16000
#define SND_BLOCK  256                                        // samples handled at a time: 16 ms
#define ES8311_ADDR 0x18
#define ES7210_ADDR 0x40

enum SndMode : uint8_t { SN_IDLE, SN_TUNE, SN_PLAY, SN_REC };
static volatile uint8_t  sndMode = SN_IDLE;
static volatile bool     sndEnded = false;                    // the last thing finished by itself
static volatile uint32_t sndPos = 0;                          // samples played or recorded so far
static volatile float    sndLevel = 0;                        // how loud it is right now, 0 to 1 (for the bars and his mouth)
static volatile float    sndPeak = 0;                         // the loudest since recording started
static bool     sndTried = false, spkOK = false, micOK = false, sndRunning = false;
uint8_t         sndVol = 3, micGain = 10;                     // volume 0 to 5, microphone 0 to 14 (3 dB a step)
static uint8_t* sndBuf = nullptr;                             // what's being recorded into, or played
static uint32_t sndLen = 0;                                   // samples
static TaskHandle_t sndTask = nullptr;

// ---------------------------------------------------- squeezing the sound ---
static const int16_t ADP_STEP[89] = { 7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,
  1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767 };
static const int8_t ADP_MOVE[8] = { -1, -1, -1, -1, 2, 4, 6, 8 };
struct Adp { int32_t v; int8_t i; };
static inline void adpNext(Adp& s, uint8_t c) {
  int st = ADP_STEP[s.i], d = st >> 3;
  if (c & 4) d += st;
  if (c & 2) d += st >> 1;
  if (c & 1) d += st >> 2;
  s.v += c & 8 ? -d : d;
  s.v = s.v > 32767 ? 32767 : s.v < -32768 ? -32768 : s.v;
  int i = s.i + ADP_MOVE[c & 7]; s.i = i < 0 ? 0 : i > 88 ? 88 : i;
}
static inline uint8_t adpPack(Adp& s, int32_t x) {
  int st = ADP_STEP[s.i], d = x - s.v; uint8_t c = 0;
  if (d < 0) { c = 8; d = -d; }
  if (d >= st) { c |= 4; d -= st; }
  if (d >= st >> 1) { c |= 2; d -= st >> 1; }
  if (d >= st >> 2) c |= 1;
  adpNext(s, c);
  return c;
}
static Adp sndA;

// ------------------------------------------------------------- the chips ----
static bool cxW(uint8_t a, uint8_t reg, uint8_t v) { Wire.beginTransmission(a); Wire.write(reg); Wire.write(v); return Wire.endTransmission() == 0; }
static bool cxList(uint8_t a, const uint8_t (*l)[2], int n) { for (int i = 0; i < n; i++) if (!cxW(a, l[i][0], l[i][1])) return false; return true; }
static const uint8_t VOL_REG[6] = { 0, 155, 171, 183, 193, 203 };       // 191 = as recorded, each step of 1 is half a decibel

static bool spkSetup() {
  if (!cxW(ES8311_ADDR, 0x00, 0x1F)) return false;            // start afresh
  delay(20);
  static const uint8_t L[][2] = { { 0x00, 0x00 }, { 0x00, 0x80 }, { 0x01, 0x3F }, { 0x02, 0x00 }, { 0x03, 0x10 }, { 0x04, 0x10 }, { 0x05, 0x00 }, { 0x06, 0x03 }, { 0x07, 0x00 }, { 0x08, 0xFF },
    { 0x09, 0x0C }, { 0x0A, 0x0C }, { 0x0D, 0x01 }, { 0x0E, 0x02 }, { 0x12, 0x00 }, { 0x13, 0x10 }, { 0x1C, 0x6A }, { 0x37, 0x08 }, { 0x31, 0x00 }, { 0x32, 0x00 } };      // clocks for 16 kHz, 16-bit, output on, silent
  return cxList(ES8311_ADDR, L, sizeof(L) / 2);
}
static void micSetGain() {                                    // microphones 1 and 2 are the ones on the front
  cxW(ES7210_ADDR, 0x43, 0x10 | micGain); cxW(ES7210_ADDR, 0x44, 0x10 | micGain);
}
static bool micSetup() {
  if (!cxW(ES7210_ADDR, 0x00, 0xFF)) return false;
  delay(10);
  static const uint8_t A[][2] = { { 0x00, 0x41 }, { 0x01, 0x1F }, { 0x09, 0x30 }, { 0x0A, 0x30 }, { 0x23, 0x2A }, { 0x22, 0x0A }, { 0x20, 0x0A }, { 0x21, 0x2A }, { 0x40, 0xC3 }, { 0x41, 0x70 }, { 0x42, 0x70 },
    { 0x07, 0x20 }, { 0x02, 0xC1 }, { 0x04, 0x01 }, { 0x05, 0x00 }, { 0x11, 0x60 }, { 0x12, 0x00 }, { 0x45, 0x00 }, { 0x46, 0x00 }, { 0x4B, 0x00 }, { 0x4C, 0xFF } };
  static const uint8_t B[][2] = { { 0x01, 0x14 }, { 0x06, 0x00 }, { 0x40, 0x43 }, { 0x47, 0x08 }, { 0x48, 0x08 }, { 0x49, 0xFF }, { 0x4A, 0xFF }, { 0x4B, 0x00 }, { 0x4C, 0xFF }, { 0x40, 0x43 }, { 0x00, 0x71 }, { 0x00, 0x41 } };
  if (!cxList(ES7210_ADDR, A, sizeof(A) / 2)) return false;
  micSetGain();
  if (!cxList(ES7210_ADDR, B, sizeof(B) / 2)) return false;
  micSetGain();
  return true;
}
static void sndVolume(bool on) { if (spkOK) { Wire.setClock(100000); cxW(ES8311_ADDR, 0x32, on ? VOL_REG[min<int>(sndVol, 5)] : 0); Wire.setClock(400000); } }

// --------------------------------------------------- a little tune he hums ---
struct TuneNote { uint16_t at; float f; };                    // ms, Hz
static const TuneNote TUNE[] = { { 0, 392 }, { 260, 523.3f }, { 520, 659.3f }, { 780, 587.3f }, { 1040, 523.3f }, { 1430, 440 }, { 1690, 523.3f }, { 1950, 587.3f }, { 2210, 659.3f }, { 2470, 523.3f }, { 2470, 329.6f } };
#define TUNE_MS 3700
static float tnPh[4], tnF[4], tnA[4]; static uint8_t tnNext = 0, tnSlot = 0;
static int16_t tuneSample(uint32_t i) {
  while (tnNext < sizeof(TUNE) / sizeof(TUNE[0]) && i >= TUNE[tnNext].at * (SND_RATE / 1000)) { tnF[tnSlot] = TUNE[tnNext++].f / SND_RATE; tnPh[tnSlot] = 0; tnA[tnSlot] = 1; tnSlot = (tnSlot + 1) & 3; }
  float o = 0;
  for (int k = 0; k < 4; k++) if (tnA[k] > 0.002f) {          // soft wooden notes
    tnPh[k] += tnF[k]; if (tnPh[k] >= 1) tnPh[k] -= 1;
    const float w = tnPh[k] * 6.28318f, a = tnA[k]; o += (sinf(w) * 0.8f + sinf(w * 3) * 0.13f * a * a + sinf(w * 2) * 0.1f) * a; tnA[k] = a * 0.99972f;
  }
  o *= 0.34f;
  return (int16_t)(clampf(o, -0.95f, 0.95f) * 32767);
}

// --------------------------------------------------- one block at a time ----
static int16_t sndIO[SND_BLOCK * 2];                          // left and right
static float   sndHp = 0, sndHpIn = 0;
static volatile bool sndHalt = false;
static uint8_t sndTail = 0;                                   // quiet blocks after the end, so it isn't cut off
static void sndStep() {
  size_t moved = 0; float peak = 0;
  if (sndMode == SN_REC) {
    i2s_read(I2S_NUM_0, sndIO, sizeof(sndIO), &moved, 60 / portTICK_PERIOD_MS);
    const int n = moved / 4;
    for (int i = 0; i < n && sndPos < sndLen; i++) {
      float x = (sndIO[i * 2] + sndIO[i * 2 + 1]) * 0.5f;     // both microphones together: a bit less hiss
      sndHp = 0.972f * (sndHp + x - sndHpIn); sndHpIn = x;    // drop the rumble below about 70 Hz
      const float v = clampf(sndHp, -32000, 32000);
      if (sndPos < SND_RATE / 8) { sndPos = sndPos + 1; const uint32_t p = sndPos - 1; const uint8_t c = adpPack(sndA, 0); if (p & 1) sndBuf[p >> 1] |= c << 4; else sndBuf[p >> 1] = c; continue; }      // the chip clicks as it wakes
      peak = max(peak, fabsf(v));
      const uint32_t p = sndPos; const uint8_t c = adpPack(sndA, (int32_t)v);
      if (p & 1) sndBuf[p >> 1] |= c << 4; else sndBuf[p >> 1] = c;
      sndPos = p + 1;
    }
    if (sndPos >= sndLen) { sndEnded = true; sndMode = SN_IDLE; }
  } else {
    const uint32_t len = sndMode == SN_TUNE ? TUNE_MS * (SND_RATE / 1000) : sndLen;
    for (int i = 0; i < SND_BLOCK; i++) {
      int16_t v = 0; const uint32_t p = sndPos;
      if (p < len) { if (sndMode == SN_TUNE) v = tuneSample(p); else { adpNext(sndA, p & 1 ? sndBuf[p >> 1] >> 4 : sndBuf[p >> 1] & 15); v = (int16_t)sndA.v; } sndPos = p + 1; }
      peak = max(peak, fabsf((float)v)); sndIO[i * 2] = sndIO[i * 2 + 1] = v;
    }
    i2s_write(I2S_NUM_0, sndIO, sizeof(sndIO), &moved, 200 / portTICK_PERIOD_MS);
    if (sndPos >= len && ++sndTail > 9) { sndEnded = true; sndMode = SN_IDLE; }
  }
  peak /= 32768; if (peak > sndPeak) sndPeak = peak;
  sndLevel = peak > sndLevel ? peak : sndLevel * 0.8f + peak * 0.2f;
}
static void sndTaskFn(void*) {
  for (;;) {
    if (sndHalt) { sndMode = SN_IDLE; sndHalt = false; }
    if (sndMode == SN_IDLE) { ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(200)); continue; }
    sndStep();
  }
}

// ------------------------------------------------------- the main loop's side
static bool sndReady() {                                      // wakes the chips the first time they're needed
  if (sndTried) return spkOK || micOK;
  sndTried = true;
  sndVol = min<int>(prefs.getUChar("vol", 3), 5); micGain = min<int>(prefs.getUChar("micg", 10), 14);
  pinMode(PIN_AMP_EN, OUTPUT); digitalWrite(PIN_AMP_EN, LOW);
  i2s_config_t c; memset(&c, 0, sizeof(c));
  c.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX | I2S_MODE_RX);
  c.sample_rate = SND_RATE; c.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
  c.channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT; c.communication_format = I2S_COMM_FORMAT_STAND_I2S;
  c.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1; c.dma_buf_count = 8; c.dma_buf_len = SND_BLOCK;
  c.use_apll = false; c.tx_desc_auto_clear = true; c.fixed_mclk = 0;
  c.mclk_multiple = I2S_MCLK_MULTIPLE_256; c.bits_per_chan = I2S_BITS_PER_CHAN_DEFAULT;
  if (i2s_driver_install(I2S_NUM_0, &c, 0, nullptr) != ESP_OK) { Con.println("Sound: couldn't start"); return false; }
  i2s_pin_config_t p; memset(&p, 0, sizeof(p));
  p.mck_io_num = PIN_I2S_MCLK; p.bck_io_num = PIN_I2S_BCLK; p.ws_io_num = PIN_I2S_WS; p.data_out_num = PIN_I2S_DOUT; p.data_in_num = PIN_I2S_DIN;
  i2s_set_pin(I2S_NUM_0, &p);
  i2s_zero_dma_buffer(I2S_NUM_0);
  delay(20);                                                  // the chips need the clock running before they'll listen
  Wire.setClock(100000);
  spkOK = spkSetup(); micOK = micSetup();
  Wire.setClock(400000);
  i2s_stop(I2S_NUM_0);
  if (xTaskCreatePinnedToCore(sndTaskFn, "sound", 4096, nullptr, 5, &sndTask, 0) != pdPASS) sndTask = nullptr;
  Con.printf("Sound: speaker %s, microphone %s\n", spkOK ? "ok" : "not found", micOK ? "ok" : "not found");
  return spkOK || micOK;
}
static void sndStop() {                                       // and wait until it really has
  if (sndTask && sndMode != SN_IDLE) { sndHalt = true; xTaskNotifyGive(sndTask); for (int i = 0; i < 150 && sndMode != SN_IDLE; i++) vTaskDelay(pdMS_TO_TICKS(2)); }
  sndMode = SN_IDLE; sndHalt = false; sndLevel = 0;
}
static uint32_t sndQuietAt = 0; static uint8_t sndSet = SN_IDLE;      // which chip was set up last
static void sndGo(uint8_t mode) {
  sndEnded = false; sndPos = 0; sndLevel = sndPeak = 0; sndTail = 0; sndA.v = 0; sndA.i = 0; sndHp = sndHpIn = 0;
  if (!sndRunning) {                                          // the chips lose their place when the clock stops, so set them up again
    i2s_zero_dma_buffer(I2S_NUM_0); i2s_start(I2S_NUM_0); sndRunning = true; delay(3);
    Wire.setClock(100000); if (mode == SN_REC) micSetup(); else spkSetup(); Wire.setClock(400000); sndSet = mode;
  } else if ((sndSet == SN_REC) != (mode == SN_REC)) { Wire.setClock(100000); if (mode == SN_REC) micSetup(); else spkSetup(); Wire.setClock(400000); sndSet = mode; }
  if (mode == SN_REC) { digitalWrite(PIN_AMP_EN, LOW); sndVolume(false); }
  else { sndVolume(true); digitalWrite(PIN_AMP_EN, HIGH); }
  sndMode = mode;
  if (sndTask) xTaskNotifyGive(sndTask);
}
static bool sndTune() { if (!sndReady() || !spkOK) return false; sndStop(); memset(tnA, 0, sizeof(tnA)); tnNext = tnSlot = 0; sndGo(SN_TUNE); return true; }
static bool sndPlay(uint8_t* b, uint32_t samples) { if (!sndReady() || !spkOK || !b || !samples) return false; sndStop(); sndBuf = b; sndLen = samples; sndGo(SN_PLAY); return true; }
static bool sndRec(uint8_t* b, uint32_t samples) { if (!sndReady() || !micOK || !b) return false; sndStop(); sndBuf = b; sndLen = samples; sndGo(SN_REC); return true; }
static void sndResume(uint32_t at) {                          // carry on from a pause: the squeezed sound has to be unpacked from the start
  if (!sndBuf || at >= sndLen) return;
  Adp a = { 0, 0 }; for (uint32_t p = 0; p < at; p++) adpNext(a, p & 1 ? sndBuf[p >> 1] >> 4 : sndBuf[p >> 1] & 15);
  sndGo(SN_IDLE); sndA = a; sndPos = at; sndMode = SN_PLAY; if (sndTask) xTaskNotifyGive(sndTask);
}
static void sndSetVol(uint8_t v) { sndVol = v > 5 ? 5 : v; prefs.putUChar("vol", sndVol); if (sndMode == SN_TUNE || sndMode == SN_PLAY) sndVolume(true); }
static void sndBrain(uint32_t now) {                          // put the chips back to sleep when nothing's happening
  if (!sndTask && sndMode != SN_IDLE) { static uint32_t last = 0; if (now - last > 200) last = now - 16; while (now - last >= 16 && sndMode != SN_IDLE) { last += 16; sndStep(); } }
  if (sndMode != SN_IDLE) { sndQuietAt = now; return; }
  sndLevel = 0;
  if (sndRunning && now - sndQuietAt > 400) { digitalWrite(PIN_AMP_EN, LOW); sndVolume(false); i2s_stop(I2S_NUM_0); sndRunning = false; }
}
#endif
