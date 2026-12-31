// ============================================================================
//  pet.h - Pet mode: look after him like a Tamagotchi.
//    * Needs: hunger, fun, clean, energy (and health on Classic/Hardcore)
//    * Care: meal, treat, tidy up, bath, lights off/on, medicine, train
//    * Growth: egg > baby > kid > teen > adult, adult form decided by your care
//    * The Care page (one swipe left from his face) and its Settings menu
//  Included from Desk_Buddy_C3.ino.
// ============================================================================
#pragma once
#include "petart.h"

// life.h
enum DiaryLine : uint8_t { DL_NONE, DL_QUIET, DL_MESS, DL_BATH, DL_PETS, DL_RAIN, DL_PLAYED, DL_SNACK, DL_YUCK, DL_CHEER, DL_WON3, DL_LOST3, DL_SICK, DL_THUNDER, DL_NAME, DL_MISSED,
                           DL_PROJ, DL_BEST, DL_TRICK, DL_FEAR, DL_DAYS, DL_FALL, DL_BOND, DL_HOME, DL_GREW, DL_HATCH };
void lifeNote(uint8_t kind, uint8_t a, uint16_t b);          // something for his diary
bool lifeTastes(uint8_t food);                               // what he thinks of it: true if he's saying so
void drawBooks(float t);
void booksTap(int16_t x, int16_t y);
void careStart(uint8_t a, uint16_t ms);
bool careBusy();
static void careMenuTap(int16_t x, int16_t y);
static void kitchenTap(int16_t x, int16_t y);
static const Scene SC_OOPS = { { { XP_STARTLE, 900 }, { XP_INNOCENT, 2200 }, { XP_INNOPEEK, 900 }, { XP_INNOCENT, 900 } }, 1 };

// ------------------------------------------------------------------ data ----
enum PetStage : uint8_t { ST_EGG, ST_BABY, ST_KID, ST_TEEN, ST_ADULT };
enum PetForm  : uint8_t { PF_NORMAL, PF_STAR, PF_BRAINY, PF_SPORTY, PF_CHILL, PF_SCRUFFY };
static const char* STAGE_NAMES[] = { "Egg", "Baby", "Kid", "Teen", "Adult" };
static const char* FORM_NAMES[]  = { "", "Star", "Brainy", "Sporty", "Chill", "Scruffy" };
static const float STAGE_HOURS[] = { 0.15f, 5, 16, 36 };        // active hours in each stage before growing
static const char* TRICK_NAMES[] = { "Spin", "Jump", "Wink", "Roll", "Dance", "Sing" };
#define TRICKS 6
static const char* DIFF_NAMES[]   = { "Gentle", "Classic", "Hardcore" };
static const char* PACE_NAMES[]   = { "Desk", "Real time", "Slow" };
static const char* GROWTH_NAMES[] = { "Evolves", "Grows", "Levels" };

#define CARE_FEED  1
#define CARE_CLEAN 2
#define CARE_SLEEP 4
#define CARE_TRAIN 8

struct PetState {
  uint8_t  ver, stage, form, poops;
  float    hunger, fun, clean, health, weight, energy;
  float    ageH, stageH, xp;                 // active hours lived / in this stage, experience (levels mode)
  float    poopDueH, lowSinceH, neglectH;    // timers, in active hours
  uint16_t mistakes, meals, treats, baths, trainings, plays, generation;
  uint8_t  trickSkill[TRICKS];
  bool     sick, lightsOff, awayFriend, calling;
  uint32_t birthEpoch, lastEpoch;
  float    treatH;                           // treats eaten recently (decays)
};
#define PET_VER 1

PetState P;
bool     petDirty = false;
uint32_t petSaveAt = 0, petCheckAt = 0;
uint8_t  petTrickShow = 0;                   // which trick he's showing off (activity A_TRICK)

// care-page state
enum CareMode : uint8_t { CM_MENU, CM_TRAIN, CM_STATS, CM_SETTINGS, CM_NAME, CM_MEMORIES, CM_WIFI, CM_UPDATES, CM_SPORTS, CM_LAB, CM_FOOD, CM_BOOKS, CM_DIARY, CM_LIKES, CM_HW };
uint8_t  careMode = CM_MENU, careIdx = 0;
uint32_t careMsgUntil = 0;
char     careMsg[48] = "";

// feeding / bath / medicine animation on the face
enum PetAnim : uint8_t { PA_NONE, PA_MEAL, PA_TREAT, PA_BATH, PA_MEDICINE, PA_REFUSE, PA_HATCH, PA_GROW };
uint8_t  petAnim = PA_NONE;
uint32_t petAnimAt = 0;
uint16_t petAnimMs = 0;                       // how long this one lasts (care.h)
uint8_t  petFood = 0, petPend = PA_NONE;       // what he's eating; what comes after he's said what he thinks of it
uint32_t petPendAt = 0, careWantAt = 0;
float    formZ = 1;                            // his face is a bit smaller when he wears something

// training
uint8_t  trTrick = 0, trRound = 0, trScore = 0;
bool     trGood = false, trJudged = false, trLearned = false;
uint32_t trAt = 0;

// name editor
char     nameBuf[12] = "";
uint8_t  nameLetter = 0;                     // 0-25 = A-Z, 26 = space, 27 = delete, 28 = OK


// ---------------------------------------------------------------- helpers ---
bool petHatching();
bool petOn()            { return ST.petOn; }
bool careOn(uint8_t f)  { return ST.petOn && (ST.careFlags & f); }
bool petHidesFace()     { return ST.petOn && (P.stage == ST_EGG || P.awayFriend || petHatching()); }
int  learnedTricks()    { int n = 0; for (int i = 0; i < TRICKS; i++) if (P.trickSkill[i] >= 100) n++; return n; }
int  petLevel()         { return 1 + (int)sqrtf(P.xp / 20.0f); }

float petEyeScale() { return xmZ.p * formZ; }                // (xmZ: leaning in close, express.h. Growing up: his camera, care.h)
float petSepScale() { return (1 + (xmZ.p - 1) * 0.7f) * formZ; }

void petNote(const char* m) { strlcpy(careMsg, m, sizeof(careMsg)); careMsgUntil = millis() + 3500; }

void petFresh(bool keepGeneration) {                  // a brand new egg
  uint16_t gen = keepGeneration ? P.generation + 1 : 1;
  memset(&P, 0, sizeof(P));
  P.ver = PET_VER;
  P.stage = (ST.petGrowth == 2) ? ST_ADULT : ST_EGG;
  P.hunger = 80; P.fun = 80; P.clean = 100; P.health = 100; P.energy = 90; P.weight = 1.0f;
  P.generation = gen;
  if (keepGeneration) memEvent(EV_NEWEGG, (uint8_t)min<int>(gen, 255), 0);
  P.birthEpoch = timeOK ? (uint32_t)time(nullptr) : 0;
  petDirty = true;
}

void petSave() {
  P.energy = energy;
  P.lastEpoch = timeOK ? (uint32_t)time(nullptr) : P.lastEpoch;
  prefs.putBytes("pet", &P, sizeof(P));
  petDirty = false;
  petSaveAt = millis();
}

void petLoad() {
  PetState tmp;
  if (prefs.getBytes("pet", &tmp, sizeof(tmp)) == sizeof(tmp) && tmp.ver == PET_VER) { P = tmp; energy = clampf(P.energy, 5, 100); }
  else petFresh(false);
  if (ST.petGrowth == 2 && P.stage != ST_ADULT) P.stage = ST_ADULT;
}

// He played a game with you (from games.h) / ate a snack in Snack Attack.
void petPlayed() { if (!ST.petOn) return; P.fun = clampf(P.fun + 25, 0, 100); P.plays++; P.xp += 4; P.hunger = clampf(P.hunger - 3, 0, 100); petDirty = true; }
void petPetted() { if (!ST.petOn) return; P.fun = clampf(P.fun + 3, 0, 100); petDirty = true; }   // a pat cheers him up a little
void petSnack()  { if (!ST.petOn) return; P.hunger = clampf(P.hunger + 2, 0, 100); P.weight += 0.02f; }

// ------------------------------------------------------------- growing up ---
PetForm chooseForm() {
  int tricks = learnedTricks();
  if (P.mistakes <= 2 && tricks >= 3) return PF_STAR;
  if (P.trainings >= 12 || tricks >= 4) return PF_BRAINY;
  if (P.plays >= 15) return PF_SPORTY;
  if (P.mistakes >= 8) return PF_SCRUFFY;
  return PF_CHILL;
}

void petGrowUp() {
  if (ST.petGrowth == 2 || P.stage >= ST_ADULT) return;
  P.stage++;
  P.stageH = 0;
  char b[44];
  memBond(5);
  if (P.stage == ST_BABY) charHatch();
  if (P.stage == ST_BABY) memEvent(EV_HATCH, (uint8_t)min<int>(P.generation, 255), 0);
  else if (P.stage == ST_ADULT && ST.petGrowth == 0) memEvent(EV_FORM, chooseForm(), 0);
  else memEvent(EV_GREW, P.stage, 0);
  if (P.stage == ST_BABY) {
    petAnim = PA_HATCH; petAnimAt = millis();
    snprintf(b, sizeof(b), "Hello! I'm %s!", buddyName);
  } else if (P.stage == ST_ADULT && ST.petGrowth == 0) {
    P.form = chooseForm();
    petAnim = PA_GROW; petAnimAt = millis();
    snprintf(b, sizeof(b), "I grew up! I'm a %s buddy!", FORM_NAMES[P.form]);
  } else {
    petAnim = PA_GROW; petAnimAt = millis();
    snprintf(b, sizeof(b), "Look! I'm a %s now!", STAGE_NAMES[P.stage]);
  }
  say(b, 4500);
  setMood(M_EXCITED, 3000);
  for (int i = 0; i < 10; i++) spawn(P_SPARK, frand(30, 210), frand(30, 200), 0, frand(-14, -4), frand(0.6f, 1.2f), frand(4, 9));
  if (page != PG_FACE) { page = PG_FACE; pageAnimStart = 0; }
  Con.printf("Pet: grew up -> %s %s\n", STAGE_NAMES[P.stage], P.stage == ST_ADULT ? FORM_NAMES[P.form] : "");
  petDirty = true;
}

// ------------------------------------------------------------------ care ----
void petGoFace() { careMode = CM_MENU; goPage(PG_FACE, 1); }

void careStart(uint8_t a, uint16_t ms) {              // a scene on his face: eating, the bath, medicine
  actFinish(); sceneEnd(); cardUntil = 0; hasQueued = false; soulStop();
  setMood(M_NEUTRAL); moodUntil = millis() + ms + 80;
  petAnim = a; petAnimAt = millis(); petAnimMs = ms;
}
void doFood(uint8_t f) {
  const bool meal = f < FD_APPLE; petFood = f;
  if (meal && P.hunger > 92) { petGoFace(); petAnim = PA_REFUSE; petAnimAt = millis(); say("I'm full!"); return; }
  memBond(0.5f);
  if (meal) { P.hunger = clampf(P.hunger + 35, 0, 100); P.weight += 0.1f; P.meals++; P.xp += 3; P.poopDueH = P.ageH + frand(0.6f, 1.2f); }
  else if (f == FD_APPLE) { P.hunger = clampf(P.hunger + 12, 0, 100); P.fun = clampf(P.fun + 8, 0, 100); P.weight += 0.05f; P.treats++; P.xp += 1; }
  else { P.hunger = clampf(P.hunger + 8, 0, 100); P.fun = clampf(P.fun + 15, 0, 100); P.weight += 0.2f; P.treats++; P.treatH += 1; P.xp += 1; soulSnack(); }
  petGoFace(); petDirty = true;
  if (lifeTastes(f)) { petPend = meal ? PA_MEAL : PA_TREAT; petPendAt = millis(); return; }      // he has something to say about it first
  careStart(meal ? PA_MEAL : PA_TREAT, meal ? 4600 : 4300);
}

void doLights() {
  if (!P.lightsOff && energy > 70 && !isNight()) { petAnim = PA_REFUSE; petAnimAt = millis(); say("I'm not sleepy!"); petGoFace(); return; }
  P.lightsOff = !P.lightsOff;
  if (P.lightsOff) { setMood(M_ASLEEP); say("Night night...", 2000); }
  else { setMood(M_SURPRISED, 700); queueMood(M_HAPPY, 1500); }
  petGoFace(); petDirty = true;
}

void doMedicine() {
  memBond(0.5f);
  P.sick = false; P.health = clampf(P.health + 30, 0, 100); P.xp += 2;
  petGoFace(); careStart(PA_MEDICINE, 5200); petDirty = true;
  Con.println("Pet: better now");
}

void trainStart() {
  int best = -1;                                      // practise the trick he's furthest along with, not yet learned
  for (int i = 0; i < TRICKS; i++) if (P.trickSkill[i] < 100 && (best < 0 || P.trickSkill[i] > P.trickSkill[best])) best = i;
  if (best < 0) { petNote("He knows every trick!"); return; }
  if (energy < 15) { petNote("Too tired to train."); return; }
  trTrick = best; trRound = 0; trScore = 0;
  careMode = CM_TRAIN; trAt = millis(); trJudged = trLearned = false;
  trGood = random(100) < 35 + P.trickSkill[trTrick] / 2;
}

void trainJudge(bool youSaidYes) {
  if (trJudged || millis() - trAt < 1300) return;      // wait until he's tried
  trJudged = true; trAt = millis();
  bool right = (youSaidYes == trGood);
  if (right) {
    trScore++;
    P.trickSkill[trTrick] = min(100, P.trickSkill[trTrick] + (trGood ? 18 : 10));
    setMood(trGood ? M_HAPPY : M_CURIOUS, 1200);
  } else {
    P.trickSkill[trTrick] = min(100, P.trickSkill[trTrick] + 3);
    setMood(M_CURIOUS, 1200);
  }
  energy = max(0.0f, energy - 2);
  P.hunger = clampf(P.hunger - 1.5f, 0, 100);
  petDirty = true;
}

void trainNext() {
  if (trLearned) {                                     // off the stage, and he shows you
    trLearned = false; petTrickShow = trTrick; careMode = CM_MENU; goPage(PG_FACE, 1);
    char b[40]; snprintf(b, sizeof(b), "I learned %s!", TRICK_NAMES[trTrick]); say(b, 3500);
    actFinish(); actBegin(A_TRICK);
    return;
  }
  if (P.trickSkill[trTrick] >= 100) {                  // learned it!
    P.trainings++; P.xp += 8; P.fun = clampf(P.fun + 10, 0, 100);
    memEvent(EV_TRICK, trTrick, 0); memBond(3);
    trLearned = true; trAt = millis(); petDirty = true;
    return;
  }
  if (++trRound >= 5) {
    P.trainings++; P.xp += 5; P.fun = clampf(P.fun + 5, 0, 100);
    char b[40]; snprintf(b, sizeof(b), "%s: %d%% learned", TRICK_NAMES[trTrick], P.trickSkill[trTrick]);
    petNote(b);
    careMode = CM_MENU;
    petDirty = true;
    return;
  }
  trAt = millis(); trJudged = false;
  trGood = random(100) < 35 + P.trickSkill[trTrick] / 2;
}

// --------------------------------------------------------- the care menu ---
enum CareAct : uint8_t { CA_SETTINGS, CA_MEAL, CA_TREAT, CA_TIDY, CA_BATH, CA_LIGHTS, CA_MEDICINE, CA_TRAIN, CA_STATS, CA_MEMORIES, CA_COUNT };
static const char* CARE_LABELS[CA_COUNT] = { "Settings", "Meal", "Treat", "Tidy up", "Bath", "Lights", "Medicine", "Train", "Stats", "Memories" };

bool careAvailable(uint8_t a) {
  if (a == CA_SETTINGS || a == CA_MEMORIES) return true;
  if (!ST.petOn) return false;
  if (P.awayFriend || P.stage == ST_EGG) return a == CA_STATS;
  switch (a) {
    case CA_MEAL: case CA_TREAT: return careOn(CARE_FEED);
    case CA_TIDY: case CA_BATH:  return careOn(CARE_CLEAN);
    case CA_LIGHTS:              return careOn(CARE_SLEEP);
    case CA_MEDICINE:            return P.sick;
    case CA_TRAIN:               return careOn(CARE_TRAIN) && P.stage >= ST_KID;
    default:                     return true;
  }
}

uint8_t careStep(int dir) {
  int a = careIdx;
  for (int i = 0; i < CA_COUNT; i++) { a = (a + dir + CA_COUNT) % CA_COUNT; if (careAvailable(a)) return a; }
  return CA_SETTINGS;
}

void careDo(uint8_t a) {
  switch (a) {
    case CA_MEAL: case CA_TREAT: careMode = CM_FOOD; break;
    case CA_LIGHTS:   doLights(); break;
    case CA_MEDICINE: doMedicine(); break;
    case CA_TRAIN:    trainStart(); break;
    case CA_STATS:    careMode = CM_STATS; break;
    case CA_MEMORIES: careMode = CM_MEMORIES; memIdx = 0; break;
    default:          menuOpen(); break;
  }
}

// -------------------------------------------------------- settings menu ---
enum SetItem : uint8_t { SI_WIFI, SI_UPDATES, SI_LAB, SI_SPORTS, SI_BATTERY, SI_PET, SI_DIFF, SI_PACE, SI_GROWTH, SI_HATCH, SI_FEED, SI_CLEAN, SI_SLEEP, SI_TRAIN,
                         SI_GAMES, SI_MEMCHAT, SI_ASKS, SI_FOCUS, SI_SHORT, SI_LONG, SI_EVERY,
                         SI_CLOCK, SI_CHOME, SI_CSKIN, SI_CWX, SI_C24, SI_TIMERPG, SI_NAME, SI_EYE, SI_STYLE, SI_MOUTH, SI_MOTION, SI_PUPILS, SI_PUPILCOL, SI_BG, SI_ACC, SI_CRT, SI_LOOK, SI_FEEL, SI_TURN, SI_FEELCHK, SI_BOARD, SI_CHAR, SI_RESTART,
                         SI_WATER, SI_MOVE, SI_GRASS, SI_SPEECH, SI_BRIGHT, SI_HW, SI_VOL, SI_COUNT };
void hwOpen(); void hwTap(int16_t x, int16_t y); void hwLong(); void drawHw(float ox, float t); int volNow(); void quickOpen(uint8_t what);      // (hwcheck.h, S3 only)
static const char* SET_LABELS[SI_COUNT] = { "Wi-Fi", "Updates", "Eye lab", "My sports", "Battery", "Pet mode", "Difficulty", "Pace", "Growing up", "Quick hatch", "Feeding", "Cleaning",
                                            "Bedtime", "Training", "Game level", "Memory chat", "Asks for things",
                                            "Focus length", "Short break", "Long break", "Long break after",
                                            "Clock page", "Clock as home", "Clock style", "Weather on it", "24-hour time",
                                            "Stopwatch page", "Name", "Eye colour", "Eye style", "Mouth", "Movement", "Pupils",
                                            "Pupil colour", "Background", "Accessory", "Old TV effect", "Look", "Feels movement", "Screen turns", "Movement check", "Scoreboard", "Character", "Start over",
                                            "Drink water", "Move", "Touch grass", "Speech bubbles", BUDDY_S3 ? "Volume and light" : "Brightness", "Hardware check", "Volume" };
static const uint32_t EYE_PRESETS[] = { 0x00E5FF, 0xFFFFFF, 0x7CFF6B, 0xFFB000, 0xFF7EC8, 0xB48CFF, 0xFF5A4A };
static const char* EYE_PRESET_NAMES[] = { "Cyan", "White", "Green", "Amber", "Pink", "Purple", "Red" };
static const char* LOOK_NAMES[]  = { "Glass", "Hologram", "Storybook", "Original" };
static const char* STYLE_NAMES[] = { "Classic", "Round", "Sparkly", "Pixel", "Little", "Oval", "Square", "Tall", "Wide" };
static const char* PUPIL_NAMES[] = { "None", "Dots", "Big", "Cat", "Sparkle" };
static const uint32_t PUPIL_PRESETS[] = { 0x0A1620, 0x000000, 0xFFFFFF, 0xFFB000, 0xFF7EC8, 0x2A6BFF };
static const char* PUPIL_PRESET_NAMES[] = { "Ink", "Black", "White", "Gold", "Pink", "Blue" };
static const char* CRT_NAMES[] = { "Off", "Subtle", "Strong" };
static const char* BG_NAMES[]    = { "Black", "Midnight", "Plum", "Forest", "Charcoal" };
static const char* ACC_NAMES[]   = { "None", "Bow", "Party hat", "Cap", "Glasses", "Flower" };

void settingsChangedHere() {                          // changed on the buddy: save, and tell the relay
  settingsSave();
  applyLooks();
  reportLocal = true;
  reportDone = false;
}

const char* minsText(uint16_t m, char* buf, size_t n) {
  if (!m) return "Off";
  if (m % 60) snprintf(buf, n, "%u min", m); else snprintf(buf, n, "%u hour%s", m / 60, m == 60 ? "" : "s");
  return buf;
}

const char* setValue(uint8_t i, char* buf, size_t n) {
  switch (i) {
    case SI_WIFI:   return WiFi.status() == WL_CONNECTED ? wifiSsid : (wifiSsid[0] ? "Not connected" : "Set up");
    case SI_UPDATES: return updNewVer[0] ? "New!" : DESK_BUDDY_VERSION;
    case SI_LAB:    return "On phone";
    case SI_SPORTS: { int c = sportsPicked(); if (!c) return "None yet"; snprintf(buf, n, "%d picked", c); return buf; }
    case SI_BATTERY: return batteryText(buf, n);
    case SI_PET:    return ST.petOn ? "On" : "Off";
    case SI_DIFF:   return DIFF_NAMES[ST.petDifficulty % 3];
    case SI_PACE:   return PACE_NAMES[ST.petPace % 3];
    case SI_GROWTH: return GROWTH_NAMES[ST.petGrowth % 3];
    case SI_HATCH:  return ST.quickHatch ? "On (1 minute)" : "Off";
    case SI_FEED:   return (ST.careFlags & CARE_FEED) ? "On" : "Off";
    case SI_CLEAN:  return (ST.careFlags & CARE_CLEAN) ? "On" : "Off";
    case SI_SLEEP:  return (ST.careFlags & CARE_SLEEP) ? "On" : "Off";
    case SI_TRAIN:  return (ST.careFlags & CARE_TRAIN) ? "On" : "Off";
    case SI_GAMES:  return GLEVEL_NAMES[ST.gameLevel % 4];
    case SI_MEMCHAT: return ST.memChat ? "On" : "Off";
    case SI_ASKS:   return ST.asks == 0 ? "Never" : ST.asks == 1 ? "Sometimes" : "Often";
    case SI_FOCUS:  snprintf(buf, n, "%u min", ST.focusMin); return buf;
    case SI_SHORT:  snprintf(buf, n, "%u min", ST.shortMin); return buf;
    case SI_LONG:   snprintf(buf, n, "%u min", ST.longMin); return buf;
    case SI_EVERY:  snprintf(buf, n, "%u", ST.longEvery); return buf;
    case SI_CLOCK:  return ST.clockOn ? "On" : "Off";
    case SI_CHOME:  return ST.clockHome ? "On" : "Off";
    case SI_CSKIN:  return CLOCK_SKINS[ST.clockSkin % CLOCK_SKIN_COUNT];
    case SI_CWX:    return ST.clockWeather ? "On" : "Off";
    case SI_C24:    return ST.clock24 ? "On" : "Off";
    case SI_TIMERPG: return ST.timerOn ? "On" : "Off";
    case SI_NAME:   return buddyName;
    case SI_EYE: {
      for (unsigned k = 0; k < sizeof(EYE_PRESETS) / 4; k++) if ((ST.eyeColor & 0xFFFFFF) == EYE_PRESETS[k]) return EYE_PRESET_NAMES[k];
      return "Custom";
    }
    case SI_STYLE:  return STYLE_NAMES[ST.eyeStyle % 9];
    case SI_MOUTH:  { static const char* M[] = { "None", "Classic", "Small", "Cat", "Pixel" }; return M[ST.mouthStyle % 5]; }
    case SI_MOTION: return ST.motion ? "Lively" : "Classic";
    case SI_PUPILS: return PUPIL_NAMES[ST.pupils % 5];
    case SI_PUPILCOL: {
      for (unsigned k = 0; k < sizeof(PUPIL_PRESETS) / 4; k++) if ((ST.pupilColor & 0xFFFFFF) == PUPIL_PRESETS[k]) return PUPIL_PRESET_NAMES[k];
      return "Custom";
    }
    case SI_CRT:    return CRT_NAMES[ST.crt % 3];
    case SI_BG:     return BG_NAMES[ST.bgTint % 5];
    case SI_ACC:    return ACC_NAMES[ST.accessory % 6];
    case SI_LOOK:   return LOOK_NAMES[ST.look % 4];
    case SI_CHAR:   { extern const char* CHAR_NAMES_(uint8_t); return CHAR_NAMES_(ST.character); }
    case SI_FEEL:   return ST.moves ? "On" : "Off";
    case SI_TURN:   return ST.turn ? "On" : "Off";
    case SI_FEELCHK: return "Start";
#if BUDDY_S3
    case SI_HW:     return "Start";
    case SI_VOL:    if (!volNow()) return "Off"; snprintf(buf, n, "%d of 5", volNow()); return buf;
#endif
    case SI_BOARD:  { extern const char* boardLabel(); return boardLabel(); }
    case SI_RESTART: return "New egg";
    case SI_WATER:  return minsText(ST.waterMin, buf, n);
    case SI_MOVE:   return minsText(ST.moveMin, buf, n);
    case SI_GRASS:  return minsText(ST.grassMin, buf, n);
    case SI_BRIGHT: snprintf(buf, n, "%d%%", (ST.brightness * 100 + 127) / 255); return buf;
    default:        return "";
  }
}

// The settings that open their own screen, or are just on or off. (menu.h does the ones with choices.)
void menuStartOver() {
  petFresh(true);
  say("A new egg!");
  careMode = CM_MENU;
  goPage(PG_FACE, 1);
  Con.println("Pet: started over with a new egg");
}

void setChange(uint8_t i) {
  switch (i) {
    case SI_WIFI:    wifiUiOpen(false); return;
    case SI_UPDATES: updUiOpen(); return;
    case SI_LAB:     labUiOpen("eyes", "Eye lab"); return;
    case SI_SPORTS:  sportsUiOpen(PG_CARE); return;
    case SI_NAME:    strlcpy(nameBuf, buddyName, sizeof(nameBuf)); nameLetter = 28; careMode = CM_NAME; return;
    case SI_PET:     ST.petOn = !ST.petOn; break;
    case SI_HATCH:   ST.quickHatch = !ST.quickHatch; break;
    case SI_FEED:    ST.careFlags ^= CARE_FEED; break;
    case SI_CLEAN:   ST.careFlags ^= CARE_CLEAN; break;
    case SI_SLEEP:   ST.careFlags ^= CARE_SLEEP; break;
    case SI_TRAIN:   ST.careFlags ^= CARE_TRAIN; break;
    case SI_MEMCHAT: ST.memChat = !ST.memChat; break;
    case SI_CLOCK:   ST.clockOn = !ST.clockOn; if (!ST.clockOn) ST.clockHome = false; break;
    case SI_CHOME:   ST.clockHome = !ST.clockHome; if (ST.clockHome) ST.clockOn = true; break;
    case SI_CWX:     ST.clockWeather = !ST.clockWeather; break;
    case SI_C24:     ST.clock24 = !ST.clock24; break;
    case SI_TIMERPG: ST.timerOn = !ST.timerOn; break;
    case SI_SPEECH:  ST.speech = !ST.speech; break;
    case SI_FEEL:    ST.moves = !ST.moves; break;
    case SI_TURN:    ST.turn = !ST.turn; break;
#if BUDDY_S3
    case SI_FEELCHK: movesCheckStart(); return;
    case SI_HW:      hwOpen(); return;
#endif
    case SI_BRIGHT:  quickOpen(0); return;                    // (quick.h: volume and brightness)
    case SI_VOL:     quickOpen(1); return;
    default: return;
  }
  settingsChangedHere();
  petDirty = true;
}
bool setIsOn(uint8_t i) {
  switch (i) {
    case SI_PET:     return ST.petOn;
    case SI_HATCH:   return ST.quickHatch;
    case SI_FEED:    return ST.careFlags & CARE_FEED;
    case SI_CLEAN:   return ST.careFlags & CARE_CLEAN;
    case SI_SLEEP:   return ST.careFlags & CARE_SLEEP;
    case SI_TRAIN:   return ST.careFlags & CARE_TRAIN;
    case SI_MEMCHAT: return ST.memChat;
    case SI_CLOCK:   return ST.clockOn;
    case SI_CHOME:   return ST.clockHome;
    case SI_CWX:     return ST.clockWeather;
    case SI_C24:     return ST.clock24;
    case SI_TIMERPG: return ST.timerOn;
    case SI_SPEECH:  return ST.speech;
    case SI_FEEL:    return ST.moves;
    case SI_TURN:    return ST.turn;
    default:         return false;
  }
}

// name editor: left/right pick a letter, middle adds it
char nameChar(uint8_t k) { return k < 26 ? 'A' + k : (k == 26 ? ' ' : 0); }

void nameTap(int z) {
  if (z == 0) nameLetter = (nameLetter + 28) % 29;
  else if (z == 2) nameLetter = (nameLetter + 1) % 29;
  else if (nameLetter == 27) { size_t l = strlen(nameBuf); if (l) nameBuf[l - 1] = 0; }
  else if (nameLetter == 28) {                          // OK
    String s = nameBuf; s.trim();
    if (s.length()) {
      char clean[12]; strlcpy(clean, s.c_str(), sizeof(clean));
      for (size_t i = 0; clean[i]; i++) clean[i] = (i == 0 || clean[i - 1] == ' ') ? toupper(clean[i]) : tolower(clean[i]);
      if (strcmp(clean, buddyName) != 0) memEvent(EV_NAME, 0, 0);
      strlcpy(buddyName, clean, sizeof(buddyName));
      savePrefs(true);
      settingsChangedHere();
      char b[40]; snprintf(b, sizeof(b), "Call me %s!", buddyName);
      say(b);
      setMood(M_EXCITED, 2000);
    }
    careMode = CM_SETTINGS;
  } else if (strlen(nameBuf) < 10) {
    size_t l = strlen(nameBuf); nameBuf[l] = nameChar(nameLetter); nameBuf[l + 1] = 0;
    if (l == 0 && nameLetter < 26) nameLetter = 0;        // after the first letter, start again from A
  }
}

// What he needs most right now (also what the "!" on his face is about).
enum PetNeed : uint8_t { PN_NONE, PN_MEDICINE, PN_FOOD, PN_TIDY, PN_BATH, PN_SLEEP, PN_PLAY };
uint8_t petNeed() {
  if (!ST.petOn || P.stage == ST_EGG || P.awayFriend) return PN_NONE;
  if (P.sick) return PN_MEDICINE;
  if (careOn(CARE_FEED) && P.hunger < 20) return PN_FOOD;
  if (careOn(CARE_CLEAN) && P.poops >= 2) return PN_TIDY;
  if (careOn(CARE_CLEAN) && P.clean < 20) return PN_BATH;
  if (careOn(CARE_SLEEP) && (energy < 15 || mood == M_ASLEEP) && !P.lightsOff) return PN_SLEEP;
  if (P.fun < 20) return PN_PLAY;
  return PN_NONE;
}
const char* petNeedText(uint8_t n) {
  static const char* T[] = { "nothing", "medicine", "food", "a tidy up", "a bath", "lights off", "a game" };
  return T[min<int>(n, 6)];
}

// ----------------------------------------------------------------- hooks ----
bool petTap(int16_t x, int16_t y) {
  if (page != PG_CARE) return false;
  int z = x < 80 ? 0 : (x > 160 ? 2 : 1);
  Con.printf("Care page tap at %d,%d (%s)\n", x, y, z == 0 ? "left" : z == 2 ? "right" : "middle");
  switch (careMode) {
    case CM_MENU:
      careMenuTap(x, y); return true;
    case CM_FOOD:
      kitchenTap(x, y); return true;
    case CM_BOOKS: case CM_DIARY: case CM_LIKES:
      booksTap(x, y); return true;
    case CM_TRAIN:
      if (trJudged || trLearned) { if (millis() - trAt > 700) trainNext(); return true; }
      if (y > 160) trainJudge(x >= 120);
      return true;
    case CM_STATS:
      careMode = CM_MENU; return true;
    case CM_SETTINGS:
      return menuTap(x, y);
    case CM_NAME:
      nameTap(z); return true;
    case CM_WIFI:
      wifiTap(x, y); return true;
    case CM_UPDATES:
      updTap(x, y); return true;
    case CM_SPORTS:
      sportsTap(x, y); return true;
    case CM_LAB:
      labUiClose(); return true;
#if BUDDY_S3
    case CM_HW:
      hwTap(x, y); return true;
#endif
    case CM_MEMORIES: {
      int total = 2 + memEventCount();
      memIdx = (z == 0) ? (memIdx + total - 1) % total : (memIdx + 1) % total;
      return true;
    }
  }
  return true;
}

bool petLongPress() {
  if (page != PG_CARE) return false;
  if (careMode == CM_SETTINGS) return menuLong();
  if (careMode == CM_WIFI) { wifiLong(); return true; }
  if (careMode == CM_UPDATES) { updLong(); return true; }
  if (careMode == CM_SPORTS) { sportsUiClose(); return true; }
  if (careMode == CM_LAB) { labUiClose(); return true; }
#if BUDDY_S3
  if (careMode == CM_HW) { hwLong(); return true; }
#endif
  if (careMode == CM_DIARY || careMode == CM_LIKES || careMode == CM_MEMORIES) { careMode = CM_BOOKS; return true; }
  if (careMode == CM_NAME) careMode = CM_SETTINGS;      // hold = cancel
  else if (careMode == CM_MENU) menuOpen();                    // hold on the menu = straight to settings
  else careMode = CM_MENU;                               // hold = back
  return true;
}

// Taps on his face page (egg / away).
bool petFaceTap() {
  if (!ST.petOn) return false;
  if (P.awayFriend) {                                    // call him back home
    P.awayFriend = false; P.hunger = 50; P.fun = 50; P.clean = 80; P.health = max(P.health, 60.0f); P.neglectH = 0;
    setMood(M_SURPRISED, 800); queueMood(M_HAPPY, 2500);
    say("I'm home! I missed you!");
    memEvent(EV_HOME, 0, 0);
    for (int i = 0; i < 3; i++) spawn(P_HEART, frand(70, 170), frand(150, 190), frand(-10, 10), frand(-45, -30), 1.6f, 6);
    petDirty = true;
    return true;
  }
  if (P.stage == ST_EGG) {                               // a warm tap: the egg wiggles (and hatches a little sooner)
    P.stageH += 0.002f;
    petAnim = PA_REFUSE; petAnimAt = millis();
    return true;
  }
  if (P.lightsOff && mood == M_ASLEEP) return false;      // normal "wake up" handling
  return false;
}

// A tap on what he's thinking about: straight to it.
bool petThinking();
bool petBadgeTap(int16_t x, int16_t y) {
  if (!petThinking() || x < 130 || y > 85) return false;
  uint8_t n = petNeed();
  if (n == PN_PLAY && GAMES_ON) { game = G_NONE; goPage(PG_PLAY, -1); return true; }
  static const uint8_t TO[] = { 0, CA_MEDICINE, CA_MEAL, CA_TIDY, CA_BATH, CA_LIGHTS, CA_MEAL };
  careMode = n == PN_FOOD || n == PN_PLAY ? CM_FOOD : CM_MENU; careIdx = TO[n]; careWantAt = millis(); goPage(PG_CARE, -1);
  return true;
}

// how fast time passes for him right now (1 = one active hour per real hour)
float petPace() {
  if (P.awayFriend) return 0;
  switch (ST.petPace) {
    case 1:  return 1.0f * petSpeed;                     // real time, all day
    case 2:  return 0.35f * petSpeed;                    // slow
    default:                                             // desk pace: only while you're around
      if (isNight()) return 0;
      if (ST.presence && rd.ok && pcKnown) return away ? 0 : petSpeed;
      return petSpeed;
  }
}

void careTick(uint32_t now);
void petBrain(uint32_t now) {
  careTick(now);
  static uint32_t last = 0;
  float dt = last ? min(1.0f, (now - last) / 1000.0f) : 0;
  last = now;
  if (!ST.petOn) return;

  // catching up on time passed while unplugged (real time / slow pace only, once the clock is known)
  static bool caught = false;
  if (!caught && timeOK) {
    caught = true;
    if (!P.birthEpoch) P.birthEpoch = (uint32_t)time(nullptr);
    if (ST.petPace != 0 && P.lastEpoch && time(nullptr) > (time_t)P.lastEpoch) {
      float h = min(24.0f, (time(nullptr) - P.lastEpoch) / 3600.0f) * (ST.petPace == 2 ? 0.35f : 1.0f);
      P.hunger = clampf(P.hunger - h * 10, 0, 100); P.fun = clampf(P.fun - h * 8, 0, 100); P.clean = clampf(P.clean - h * 4, 0, 100);
      P.ageH += h; P.stageH += h;
      if (h > 1) Con.printf("Pet: caught up %.1f hours\n", h);
    }
  }

  float pace = petPace();
  float dh = dt / 3600.0f * pace;
  if (P.stage == ST_EGG && ST.quickHatch && !P.awayFriend)   // quick hatch: about a minute of real time, any pace
    P.stageH = max(P.stageH, min(STAGE_HOURS[ST_EGG], P.stageH + dt / 60.0f * STAGE_HOURS[ST_EGG] * petSpeed));
  float diff = ST.petDifficulty == 0 ? 0.7f : (ST.petDifficulty == 2 ? 1.25f : 1.0f);
  bool asleep = (mood == M_ASLEEP);
  if (dh > 0) {
    P.ageH += dh; P.stageH += dh;
    float k = dh * diff * (asleep ? 0.4f : 1.0f);
    if (careOn(CARE_FEED))  P.hunger = clampf(P.hunger - 14 * k, 0, 100); else P.hunger = 80;
    P.fun = clampf(P.fun - (asleep ? 0 : 11) * k, 0, 100);
    if (careOn(CARE_CLEAN)) P.clean = clampf(P.clean - (5 + 6 * P.poops) * k, 0, 100); else { P.clean = 100; P.poops = 0; }
    P.treatH = max(0.0f, P.treatH - dh * 0.5f);
    if (ST.petDifficulty > 0) {
      if (P.sick) P.health = clampf(P.health - 6 * k, 0, 100);
      else if (P.hunger > 30 && P.clean > 30) P.health = clampf(P.health + 3 * dh, 0, 100);
    }
    // little messes, a while after meals
    if (careOn(CARE_CLEAN) && !asleep && P.stage != ST_EGG && P.poopDueH > 0 && P.ageH >= P.poopDueH && P.poops < 3) {
      P.poops++; P.poopDueH = P.meals ? P.ageH + frand(1.5f, 3.0f) : 0;
      P.clean = clampf(P.clean - 10, 0, 100);
      scenePlay(SC_OOPS, "It wasn't me."); lifeNote(DL_MESS, 0, 0);
      petDirty = true;
    }
    if (!P.sick && P.poopDueH == 0 && P.meals) P.poopDueH = P.ageH + frand(1.5f, 3.0f);
  }

  // growing up
  if (ST.petGrowth != 2 && P.stage < ST_ADULT && P.stageH >= STAGE_HOURS[P.stage]) petGrowUp();

  // the "!" goes away as soon as he's looked after, whatever the time of day
  if (P.calling && (petNeed() == PN_NONE || P.stage == ST_EGG || P.awayFriend)) { P.calling = false; petDirty = true; }

  // every 10 seconds: sickness, calls for attention, care mistakes, neglect
  if (now - petCheckAt > 10000) {
    petCheckAt = now;
    if (P.stage != ST_EGG && !P.awayFriend && pace > 0) {
      // getting sick (not on Gentle)
      if (ST.petDifficulty > 0 && !P.sick) {
        float risk = P.poops * 0.001f + (P.clean < 20 ? 0.0015f : 0) + (P.hunger < 10 ? 0.0012f : 0) + (P.treatH > 3 ? 0.002f : 0);
        if (random(100000) < (long)(risk * diff * 100000 * pace)) {
          P.sick = true; say("I feel all wobbly.", 3500); lifeNote(DL_SICK, 0, 0);
          Con.println("Pet: he's sick - give him medicine");
          petDirty = true;
        }
      }
      // asking for help
      bool needs = petNeed() != PN_NONE;
      if (needs && !P.calling) { P.calling = true; P.lowSinceH = P.ageH; if (mood != M_ASLEEP) say("Hey! I need you!", 2500); }
      if (P.calling && P.ageH - P.lowSinceH > 0.25f) {   // a call left too long = a care mistake
        P.mistakes++; P.lowSinceH = P.ageH + 1000;      // count once per call
        Con.printf("Pet: care mistake (%u)\n", P.mistakes);
        petDirty = true;
      }
      // neglect
      bool starving = careOn(CARE_FEED) ? P.hunger <= 0.5f : false;
      if ((starving && P.fun <= 0.5f) || (P.sick && P.health <= 0.5f)) P.neglectH += 10000 / 3600000.0f * pace;
      else P.neglectH = 0;
      if (ST.petDifficulty == 1 && P.neglectH > 8) {
        P.awayFriend = true; P.neglectH = 0; P.sick = false; P.mistakes++;
        Con.println("Pet: he went to stay with a friend - tap his page to call him back");
        petDirty = true;
      } else if (ST.petDifficulty == 2 && P.neglectH > 6) {
        Con.println("Pet: he packed his bags - a new egg appeared");
        petFresh(true);
        say("...");
      }
    }
  }

  // lights: back on once he's up; lights left on at night while he's tired = his sleep suffers
  if (P.lightsOff && mood != M_ASLEEP) P.lightsOff = false;
  if (careOn(CARE_SLEEP) && asleep && !P.lightsOff && P.stage != ST_EGG && !P.awayFriend)
    energy -= dt * (100.0f / 1800.0f) * 0.5f;          // lights left on: he only sleeps half as well

  static uint32_t nextNote = 0;
  bool singing = (act == A_TRICK && petTrickShow == 5) || (careMode == CM_TRAIN && page == PG_CARE && trTrick == 5 && trGood && now - trAt < 1300);
  if (singing && now > nextNote) { nextNote = now + 300; spawn(P_NOTE, frand(140, 190), frand(130, 160), frand(6, 18), -34, 1.4f, 1); }

  if (petDirty && now - petSaveAt > 15000) petSave();
  if (now - petSaveAt > 300000) petSave();
}

// Showing off a trick he's learned (the A_TRICK activity): pick one he knows.
int petTrickWeight() {
  if (!ST.petOn || !careOn(CARE_TRAIN)) return 0;
  int known[TRICKS], n = 0;
  for (int i = 0; i < TRICKS; i++) if (P.trickSkill[i] >= 100) known[n++] = i;
  if (!n) return 0;
  petTrickShow = known[random(n)];
  return 8;
}

// ------------------------------------------------------------ his face ------
void petFaceOverride(FaceP& tgt) {
  if (!ST.petOn) return;
  if (P.form == PF_CHILL && P.stage == ST_ADULT && mood == M_NEUTRAL) { tgt.lidT = max(tgt.lidT, 0.22f); }
  if (P.form == PF_SCRUFFY && P.stage == ST_ADULT && mood == M_NEUTRAL) { tgt.lidA = 4; }
  if (P.stage == ST_BABY) tgt.blush = max(tgt.blush, 0.35f);
  if (careOn(CARE_FEED) && P.hunger < 20 && mood == M_NEUTRAL) { tgt.mCurve = -0.3f; }
}

void petLook(float& lx, float& ly) {
  if (careBusy() && petAnim != PA_BATH) { lx = 0; ly = petAnim == PA_MEDICINE ? 6 : 12; }
}

void petBob(float& bob, float& wob, float t) {
  if (!ST.petOn) return;
  uint32_t e = millis() - petAnimAt;
  if (petAnim == PA_REFUSE && e < 1200) wob += sinf(e / 50.0f) * 8;                  // shakes his head
  if (petAnim == PA_GROW && e < 2500) bob -= fabsf(sinf(e / 140.0f)) * 18;
  if (act == A_TRICK || careMode == CM_TRAIN) {
    float k = (act == A_TRICK) ? (millis() - actStart) / 1000.0f : (millis() - trAt) / 1000.0f;
    uint8_t tr = (act == A_TRICK) ? petTrickShow : trTrick;
    bool flop = (careMode == CM_TRAIN && act != A_TRICK && !trGood);
    if (careMode == CM_TRAIN && act != A_TRICK && k > 1.3f) return;                    // finished trying
    if (flop) { wob += sinf(k * 30) * 4 * (k < 1 ? 1 : 0); bob += (k > 0.7f ? 10 : 0); return; }   // a wobbly fumble
    switch (tr) {
      case 0: wob += cosf(k * 2 * PI) * 22 - 22; bob += sinf(k * 2 * PI) * 12; break;     // spin
      case 1: bob -= fabsf(sinf(k * 6)) * 26; break;                                      // jump
      case 3: wob += sinf(k * 3) * 32; break;                                             // roll
      case 4: wob += sinf(k * 8) * 12; bob -= fabsf(sinf(k * 16)) * 6; break;             // dance
      default: break;
    }
  }
  if (ST.petOn && P.form == PF_SPORTY && P.stage == ST_ADULT && mood == M_HAPPY) bob -= fabsf(sinf(t * 7)) * 3;
}

// wink / sing are drawn with the face settings
void petTrickFace(FaceP& tgt) {
  if (!ST.petOn) return;
  bool showing = act == A_TRICK || (careMode == CM_TRAIN && trGood && millis() - trAt < 1300);
  uint8_t tr = act == A_TRICK ? petTrickShow : trTrick;
  if (!showing) return;
  if (tr == 2) { tgt.rS = 0.12f; tgt.mCurve = 0.9f; }                                    // wink
  if (tr == 5) { tgt.mOpen = 0.6f; tgt.mW = 16; }                                         // sing
}

#include "care.h"

void drawArrows(float X) {
  spr.fillTriangle(X - 98, 106, X - 98, 130, X - 110, 118, COL_DIM);
  spr.fillTriangle(X + 98, 106, X + 98, 130, X + 110, 118, COL_DIM);
}

void drawCarePage(float ox, float t) {
  float X = 120 + ox;
  spr.setTextDatum(MC_DATUM);
  char b[48];

  aOx = ox;
  switch (careMode) {
    case CM_MENU:  drawCareMenu(t); return;
    case CM_FOOD:  drawKitchen(); return;
    case CM_TRAIN: drawTraining(t); return;
    case CM_STATS: drawCard35(t); return;
    case CM_BOOKS: case CM_DIARY: case CM_LIKES: drawBooks(t); return;
    default: break;
  }
  if (careMode == CM_SETTINGS) { drawMenu(X, t); return; }
  if (careMode == CM_MEMORIES) { drawMemories(X); return; }
  if (careMode == CM_WIFI) { drawWifiUI(X, t); return; }
  if (careMode == CM_UPDATES) { drawUpdatesUI(X, t); return; }
  if (careMode == CM_SPORTS) { drawSportsUI(X, t); return; }
  if (careMode == CM_LAB) { drawLabUI(X, t); return; }
#if BUDDY_S3
  if (careMode == CM_HW) { drawHw(ox, t); return; }
#endif

  if (careMode == CM_NAME) {
    spr.setTextColor(COL_GOLD); spr.drawString("Name", X, 34, 2);
    snprintf(b, sizeof(b), "%s_", nameBuf);
    spr.setTextColor(COL_TEXT); spr.drawString(b, X, 70, 4);
    const char* cur = nameLetter == 26 ? "space" : nameLetter == 27 ? "delete" : nameLetter == 28 ? "OK" : nullptr;
    spr.fillSmoothRoundRect(X - 34, 100, 68, 50, 10, RGB565(0x1E2A33), COL_BG);
    spr.setTextColor(nameLetter >= 27 ? COL_GOLD : COL_EYE);
    if (cur) spr.drawString(cur, X, 126, 2);
    else { char c2[2] = { nameChar(nameLetter), 0 }; spr.drawString(c2, X, 126, 4); }
    drawArrows(X);
    spr.setTextColor(COL_DIM);
    spr.drawString("left / right to pick, middle to add", X, 176, 1);
    spr.drawString("hold to cancel", X, 192, 1);
    return;
  }
}
