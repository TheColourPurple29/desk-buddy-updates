// ============================================================================
//  asks.h - he asks for what he needs.
//    When he's hungry, grubby, sick, bored or tired he says so, and a tap on his
//    face takes you straight to the right thing (the Care page with Meal ready,
//    or the Play page with a game picked). At break time he asks for a game, and
//    when the break is over he asks if you're ready for another focus round.
//    Settings > "Asks for things": Never, Sometimes (default), Often.
//  Included from Desk_Buddy_C3.ino, after memory.h.
// ============================================================================
#pragma once

enum AskTo : uint8_t { ASK_NONE, ASK_CARE, ASK_PLAY, ASK_FOCUS };
uint8_t  askTo = ASK_NONE, askArg = 0;
uint32_t askUntil = 0, askNextAt = 0;
uint32_t askLastNeed[8] = { 0 };                 // when he last asked for each kind of thing

bool askShowing() { return askTo != ASK_NONE && millis() < askUntil; }

void askNow(const char* text, uint8_t to, uint8_t arg) {
  askTo = to; askArg = arg;
  askUntil = millis() + 25000;
  say(text, 20000);
  sayForced = true;                             // shows even with speech bubbles off
  setMood(M_CURIOUS, 1500); queueMood(M_HAPPY, 2000);
  Con.printf("Asks: \"%s\" (tap his face)\n", text);
}

// A game for a break: a quick one, mostly his favourite.
uint8_t askGameIdx() {
  int fav = 0;
  for (int i = 1; i < NGAMES; i++) if (playedOf(i) > playedOf(fav) && i != G_20Q - 1 && gameHere(i + 1)) fav = i;
  static const uint8_t QUICK[] = { G_SNACK - 1, G_RUN - 1, G_BOP - 1, G_SAYS - 1, G_HIDE - 1, G_LOOP - 1, G_SIX - 1, G_FOOTY - 1, G_STACK - 1 };
  if (random(3) == 0 || playedOf(fav) < 2) return QUICK[random(sizeof(QUICK))];
  return fav;
}

bool askTap() {
  if (!askShowing() || page != PG_FACE) return false;
  uint8_t to = askTo; askTo = ASK_NONE; sayUntil = 0;
  switch (to) {
    case ASK_CARE:
      careMode = askArg == CA_MEAL ? CM_FOOD : CM_MENU; careIdx = askArg; careWantAt = millis();
      goPage(PG_CARE, -1);
      break;
    case ASK_PLAY:
      goPage(PG_PLAY, -1);
      gameOpen(askArg % NGAMES + 1);                      // straight to the game he asked for
      break;
    case ASK_FOCUS:
      pomoStart(PO_FOCUS);
      say("Let's go!");
      break;
    default: return false;
  }
  memBond(0.5f);
  return true;
}

void askBrain(uint32_t now) {
  static int lastPomo = -1;
  static bool lastWaiting = false;
  if (askTo != ASK_NONE && now >= askUntil) askTo = ASK_NONE;   // nobody answered; that's fine
  if (!ST.asks) { lastPomo = pomo; lastWaiting = pomoWaiting; return; }

  // focus timer moments (straight after the colour flash)
  bool brk = (pomo == PO_SHORT || pomo == PO_LONG);
  bool brkStarted = brk && lastPomo == PO_FOCUS;
  bool readyAgain = pomoWaiting && !lastWaiting;
  lastPomo = pomo; lastWaiting = pomoWaiting;
  static uint32_t pendingAt = 0; static uint8_t pendingKind = 0;
  if (brkStarted && GAMES_ON) { pendingKind = 1; pendingAt = now + 3000; }
  if (readyAgain) { pendingKind = 2; pendingAt = now + 3000; }
  if (pendingKind && now >= pendingAt && (page == PG_FACE || page == homePage()) && !rem && !msgVisible()) {
    if (pendingKind == 1 && brk) {
      uint8_t g = askGameIdx();
      char b[48]; snprintf(b, sizeof(b), "Break! Play %s with me?", GAME_NAMES[g + 1]);
      askNow(b, ASK_PLAY, g);
    } else if (pendingKind == 2 && pomoWaiting) {
      askNow("Ready for another round?", ASK_FOCUS, 0);
    }
    pendingKind = 0;
    return;
  }

  // his own needs, now and then
  if (now < askNextAt || askShowing() || soulBusy()) return;
  if ((page != PG_FACE && page != homePage()) || mood == M_ASLEEP || rem || act || msgVisible() || cardUntil || petHidesFace()) return;
  if (pomo == PO_FOCUS && !pomoPaused) return;        // never interrupts your focus
  if (!memYouAreHere()) return;
  askNextAt = now + 60000;                            // look again in a minute
  uint32_t gap = (ST.asks == 2 ? 8 : 20) * 60000UL;   // how long before he asks for the same thing again
  auto due = [&](int k) { return !askLastNeed[k] || now - askLastNeed[k] > gap; };
  auto ask = [&](int k, const char* text, uint8_t to, uint8_t arg) { askLastNeed[k] = now; askNow(text, to, arg); };

  if (ST.petOn && P.stage != ST_EGG && !P.awayFriend) {
    if (P.sick && due(0))                                          { ask(0, "I don't feel well... medicine?", ASK_CARE, CA_MEDICINE); return; }
    if (careOn(CARE_FEED) && P.hunger < 30 && due(1))              { ask(1, "I'm hungry! Feed me?", ASK_CARE, CA_MEAL); return; }
    if (careOn(CARE_CLEAN) && P.poops && due(2))                   { ask(2, "Oops... help me tidy up?", ASK_CARE, CA_TIDY); return; }
    if (careOn(CARE_CLEAN) && P.clean < 30 && due(3))              { ask(3, "I'm grubby! Bath time?", ASK_CARE, CA_BATH); return; }
    if (careOn(CARE_SLEEP) && energy < 20 && !P.lightsOff && due(4)) { ask(4, "So sleepy... lights off?", ASK_CARE, CA_LIGHTS); return; }
  }
  bool bored = (ST.petOn && P.fun < 35) || mood == M_BORED || (now - lastInteraction > 40 * 60000UL);
  if (GAMES_ON && bored && due(5)) {
    uint8_t g = askGameIdx();
    char b[48]; snprintf(b, sizeof(b), "I'm bored! %s?", GAME_NAMES[g + 1]);
    ask(5, b, ASK_PLAY, g);
    return;
  }
  if (ST.asks == 2 && GAMES_ON && due(6) && random(4) == 0) {      // often: just wants to play sometimes
    uint8_t g = askGameIdx();
    char b[48]; snprintf(b, sizeof(b), "Wanna play %s?", GAME_NAMES[g + 1]);
    ask(6, b, ASK_PLAY, g);
  }
}

// a little "tap me" under his bubble while he's asking
void drawAskHint(float ox, float t) {
  if (!askShowing() || page != PG_FACE) return;
  spr.setTextDatum(MC_DATUM);
  uint8_t a = (uint8_t)(150 + 100 * sinf(t * 5));
  spr.setTextColor(tft.alphaBlend(a, COL_GOLD, COL_BG));
  spr.drawString("tap me!", 120 + ox, 208, 2);
}
