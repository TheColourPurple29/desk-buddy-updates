/*
  ============================================================================
   DESK BUDDY  -  a tiny desk companion with a personality
   Board: ESP32-2424S012C  (ESP32-C3, 1.28" round GC9A01 240x240, CST816D touch)
   Ported from the Waveshare ESP32-S3-Touch-LCD-1.28 version.
   This board has no motion sensor, so shake / tilt / bump reactions are off.
   Version 3.5: the pet makeover (care screen, kitchen, bath, bed, stage, eggs, growing up) and a life
                of his own (projects, diary, opinions, jokes).
   Version 3.4: a character of his own (shy, cheeky, dreamy or bold) that grows with you,
                twelve new expressions, and feelings that last and have a reason.
   Version 3.3: six new games: Loop the Loop, Hit for Six, Footy Flick, Cake Stack,
   Four in a Row and (S3 board only) Marble Maze, which you play by tilting him.
   Version 3.2: scoreboards with character, celebrations when your team scores, and all
                nine games redrawn with Buddy in them.
   Version 3.1: three new looks (Glass, Hologram, Storybook), cheeks behind his eyes, and on the S3 board he
                feels being moved and his screen turns to stay upright.
   Version 1.1: swipe pages + weather page (Open-Meteo, no API key needed).
   Version 1.2: music (Spotify), news and messages, through the relay on your PC.
   Version 1.3: focus timer (Pomodoro).
   Version 1.4: Wi-Fi set up from your phone (no more typing it into the code),
                settings from the relay page, updates over Wi-Fi, and he knows
                when you're at your desk (from your PC being in use or locked).
   Version 1.5: his looks (eye style, background, cheeks, accessory) and his
                name are set on the relay page; a Play page with three games.
   Version 2.5: set up and change Wi-Fi on the buddy's own screen (Care page >
                Settings > Wi-Fi): pick a network, type the password, join.
   Version 2.4: livelier movement (springy, squash and stretch, head tilts and
                turns, like EMO and LOOI), and mouth styles (or no mouth).
   Version 2.3.1: steadier updates over Wi-Fi - everything else stops while an
                update downloads, it retries if the download is interrupted, and
                pressing Install again after a failed try works.
   Version 2.3: more personality - 16 new little clips (sneezing, yawning, coffee,
                painting, fishing, balloons, stargazing, dancing, photos, a
                butterfly, hiccups, ideas, bubbles, a yo-yo, hot and cold days).
   Version 2.2: a Clock page (5 skins, date, day and weather, can be the home
                screen) and a Stopwatch & Timer page.
   Version 2.1: QR codes open the story itself; three more games (Buddy Says, Bug
                Bop, Pairs); he asks for what he needs (food, a bath, a game at
                break time...); focus timer lengths on the buddy, and bolder
                focus/break colours.
   Version 2.0: game difficulty (Easy, Normal, Hard, Adaptive - gets harder the
                better you play), and his long-term memory of you: days together,
                streaks, milestones, a growing bond, a Memories page, and a backup
                on the PC relay so he remembers you even after a wipe or a new board.
   Version 1.9: quick hatch - a new egg hatches within a minute (on by default,
                Care page > Settings > Quick hatch to turn it off).
   Version 1.8: pupils (dots, big, cat, sparkle), four more eye shapes, and an
                old-school CRT screen effect (scanlines, flicker, rolling band).
   Version 1.7: Pet mode - look after him like a Tamagotchi (Care page, one
                swipe left): feed, clean, bedtime, training, growing up and
                evolving, plus an on-screen settings menu (name, looks, pet options).
   Version 2.9: new eyes - real springs, squash, blinks, depth, shading and (on the S3) glow -
                and the eye lab, a page on Buddy himself to tune them from your phone.
   Version 2.8: live scores for the sports you pick, all on Buddy's own screen (Scores page).
                One sketch for two boards: the ESP32-C3 and the Waveshare ESP32-S3 1.75" AMOLED.
                News and updates no longer give up when memory is short.
   Version 2.7: updates on any Wi-Fi - from your GitHub updates repository, or uploaded
                from a phone straight to Buddy (Settings > Updates).
   Version 2.6: Buddy gets the news himself - no PC or relay needed for the News page
                or its QR codes. (The relay's News sources page still works if it's running.)
   Version 1.6: hold a headline on the news page to get a QR code for the full
                story; news sources are added and removed on the relay page.
  ============================================================================

  What it does
    - Big animated eyes that blink, look around and follow your finger.
    - Moods: happy, love, excited, surprised, curious, bored, sleepy, asleep,
      grumpy, sad (lonely) and dizzy. Moods change with how you treat it,
      how long it has been ignored, its energy, and the time of day.
    - Tap        -> it giggles (poke it too much and it gets grumpy)
    - Double tap -> it gets excited and says something
    - Stroke it  -> (slide your finger back and forth) hearts and heart-eyes
    - Long press -> info card: clock, date, mood, how much it likes you
    - Swipe      -> (one quick slide left or right) the weather page.
                    Tap or swipe again to go back. Long press there = refresh.
    - Weather    -> he reacts to it: raindrops when it rains, an umbrella when
                    rain is coming, shades and sweat on hot days, shivers when cold.
    - Music page -> Spotify now playing. Tap left / middle / right for back, play-pause, skip.
                    While music plays he hums along and likes his headphones.
    - News page  -> one headline at a time from your sources. Tap = next.
                    Hold = a QR code: scan it with your phone to read the full story.
    - Messages   -> sent from your phone (relay page or the ntfy app): an envelope drops in
                    and the message shows on a card. Tap to close.
    - Focus page -> Pomodoro timer: 25 min focus, 5 min break, long break every 4th.
                    Tap = start / pause, hold = stop. While you focus he stays quiet and
                    focused and saves his reminders for your break. A ring around his
                    face shows the time left, and he celebrates when it's done.
    - Play page  -> one swipe left from his face: Snack Attack, Where's Buddy?
                    and Rock Paper Scissors. Games make him like you more, and
                    sometimes he pulls out a ball and asks to play - tap him.
    - Care page  -> one swipe left from his face: Pet mode. Meters for hunger, fun,
                    cleanliness and energy; left/right to choose Meal, Treat, Tidy up,
                    Bath, Lights, Medicine, Train, Stats or Settings; middle to do it.
    Pages go: face > care > play > weather > music > news > focus (swipe left), and back (swipe right).
    So the focus timer is one swipe RIGHT from the face.
    - (Shake / tilt need a motion sensor, which this board doesn't have.
       You can still see the dizzy face with the serial command "mood dizzy".)
    - Every hour he drinks water and reminds you to, every 2 hours he jumps
      around ("Time to move!"), every 4 hours: "Go touch grass!" Tap = done.
    - Leave it   -> it gets bored, then lonely, then falls asleep (Zzz)
    It remembers its name, how much it likes you and how many pets it got,
    even after unplugging.

  Wi-Fi is OPTIONAL. Without it everything works except the clock.
  With it, the buddy knows the time: it greets you in the morning, says the
  hour, gets sleepy late at night, and shows a clock on long press.

  Serial monitor (115200 baud): type "help" for commands
    (status, mood <name>, say <text>, name <new name>, weather, page, reset).

  Arduino IDE settings: Board "ESP32C3 Dev Module", USB CDC On Boot "Enabled",
  Flash Size 4MB, Flash Mode DIO,
  Partition Scheme "Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)"  <- new in 1.4,
  so there's room for updates over Wi-Fi.
  Core: esp32 by Espressif 2.0.14. Newer 2.0.x versions crash the screen library on the C3.
  Libraries: TFT_eSPI by Bodmer (replace its User_Setup.h with TFT_eSPI_Setup.h
  from this folder) and ArduinoJson by Benoit Blanchon (version 7).
  ============================================================================
*/

// ============================ YOUR SETTINGS =================================

// Wi-Fi (2.4 GHz only). From 1.4 you don't need to type it here: on first start
// he makes a Wi-Fi network called "DeskBuddy-Setup" - join it with your phone and
// pick your network. (If you do fill these in, they're used once, then remembered.)
#define WIFI_SSID      "YOUR_WIFI_NAME"
#define WIFI_PASSWORD  "YOUR_WIFI_PASSWORD"

// Your time zone (POSIX format). Examples:
//   Central Europe : "CET-1CEST,M3.5.0,M10.5.0/3"
//   UK / Ireland   : "GMT0BST,M3.5.0/1,M10.5.0"
//   US Eastern     : "EST5EDT,M3.2.0,M11.1.0"
//   US Pacific     : "PST8PDT,M3.2.0,M11.1.0"
//   Perth (AWST)   : "AWST-8"
#define TIMEZONE       "AWST-8"

// Personality. Each trait goes from 0 to 10.
#define BUDDY_NAME     "Bloop"
#define TRAIT_ENERGY    6   // how lively: looks around more, bounces more
#define TRAIT_CUDDLY    7   // loves pets more, gets lonely sooner
#define TRAIT_GRUMPY    4   // how quickly poking annoys it
#define TRAIT_CURIOUS   6   // how often it wonders about things

// Looks
#define EYE_COLOR      0x00E5FF   // eye colour as RGB hex (cyan). Try 0xFFFFFF, 0x7CFF6B, 0xFFB000
#define BG_COLOR       0x000000   // background colour
#define FACE_LOOK      0          // his overall look: 0 glass, 1 hologram, 2 storybook, 3 original (how he looked up to 3.0)
#define SCORE_LOOK     0          // the scoreboard: 0 matches the sport, 1 stadium lights, 2 flip board, 3 village green, 4 TV, 5 gym, 6 green screen, 7 simple
#define CHARACTER         0   // 0 = he grows into one, 1 shy, 2 cheeky, 3 dreamy, 4 bold (see Settings > Pet)
#define EYE_STYLE      0          // 0 classic, 1 round, 2 sparkly, 3 pixel, 4 little, 5 oval, 6 square, 7 tall, 8 wide
#define PUPILS         0          // 0 none, 1 dots, 2 big, 3 cat, 4 sparkle
#define PUPIL_COLOR    0x0A1620   // pupil colour
#define CRT_EFFECT     0          // 0 off, 1 subtle, 2 strong (scanlines + flicker like an old TV)
#define BG_TINT        0          // 0 black (BG_COLOR), 1 midnight blue, 2 plum, 3 forest, 4 charcoal
#define BLUSH_COLOR    0xFF5A8C   // cheek colour
#define ACCESSORY      0          // 0 none, 1 bow, 2 party hat, 3 cap, 4 glasses, 5 flower
#define GAMES_ON       1          // the Play page

// Pet mode (all of these can also be changed on the buddy: Care page > Settings)
#define PET_MODE       1          // 1 = look after him like a Tamagotchi
#define PET_DIFFICULTY 1          // 0 gentle, 1 classic, 2 hardcore
#define PET_PACE       0          // 0 desk pace (only while you're at your PC), 1 real time, 2 slow
#define PET_GROWTH     0          // 0 grow up + evolve, 1 grow up only, 2 levels (no growing up)
#define PET_CARE       15         // care actions on: 1 feed + 2 clean + 4 bedtime + 8 training
#define QUICK_HATCH    1          // 1 = a new egg hatches within a minute; 0 = about 10 minutes of his time
#define GAME_LEVEL     3          // games: 0 easy, 1 normal, 2 hard, 3 adaptive (gets harder the better you play)
#define MEMORY_CHAT    1          // 1 = he talks about your memories together (even with speech bubbles off)
#define ASKS           1          // he asks for what he needs: 0 never, 1 now and then, 2 often
#define CLOCK_ON       1          // the Clock page
#define CLOCK_HOME     0          // 1 = the clock is the home screen (where it goes back to after a while)
#define CLOCK_SKIN     0          // 0 classic, 1 dial, 2 buddy, 3 minimal, 4 flip
#define CLOCK_WEATHER  1          // 1 = show the weather on the clock
#define CLOCK_24H      0          // 1 = 24-hour time
#define TIMER_ON       1          // the Stopwatch & Timer page
#define MOUTH_STYLE    1          // 0 no mouth, 1 classic, 2 small, 3 cat, 4 pixel
// Movement of the whole unit (only the S3 board has the sensor):
#define FEEL_MOVES     1          // 1 = he reacts to being tilted, picked up, shaken, dropped, knocked...
#define TURN_SCREEN    1          // 1 = his whole screen turns to stay the right way up
#define MOTION_STYLE   1          // 0 classic (smooth glide), 1 lively (springy, squash and stretch, head tilts)
#define BRIGHTNESS     200        // 0-255
#define SLEEP_BRIGHTNESS 18       // backlight while asleep
#define NIGHT_START    23         // hour it starts getting sleepy (needs Wi-Fi clock)
#define NIGHT_END       7         // hour it is allowed to wake up on its own

// Healthy reminders, counted from when he is plugged in (minutes). 0 = off.
#define WATER_EVERY_MIN  60    // he drinks:   "Drink some water!"
#define MOVE_EVERY_MIN  120    // he jumps:    "Time to move!"
#define GRASS_EVERY_MIN 240    // grass grows: "Go touch grass!"
#define REMINDER_SECONDS 15    // how long each one shows (tap to finish early)

// Little activities he does on his own (maracas, juggling, reading...).
#define ACTIVITIES        1     // 0 = off
#define ACTIVITY_MIN_SEC 40     // shortest wait between activities
#define ACTIVITY_MAX_SEC 120    // longest wait between activities

// Speech bubbles. 0 = emotions only (no text on the face), 1 = he talks.
#define SHOW_SPEECH     1

// Weather (needs Wi-Fi). Free from open-meteo.com, no account or key needed.
// Coordinates: right-click your place in Google Maps to copy them.
#define WEATHER_ON        1
#define WEATHER_LAT       "-31.95"
#define WEATHER_LON       "115.86"
#define WEATHER_PLACE     "Perth"        // label shown on the weather page
#define WEATHER_EVERY_MIN 15             // how often to check
#define HOT_C             35             // shades + sweat from this temperature (C)
#define COLD_C            12             // shivers at or below this temperature (C)

// Pages: swipe away from the face to see other pages. Back to the face after:
#define PAGE_TIMEOUT_SEC  30

// Home PC relay: music, news and messages (run the relay on your PC first).
#define RELAY_ON          1
#define RELAY_HOST        ""             // "" = find the PC by itself. Or its IP, e.g. "192.168.1.20"
#define RELAY_PORT        8765

// Updates from GitHub (2.7): the "raw" address of your updates repository, ending in /main/
// Example: "https://raw.githubusercontent.com/YourName/desk-buddy-updates/main/"
// Leave it "" to switch GitHub updates off. (You can also set it later: type  updates url <address>  in the Serial Monitor.)
// The repository is public, so keep your Wi-Fi password OUT of this sketch (see WIFI_PASSWORD above).
#define UPDATE_BASE       "https://raw.githubusercontent.com/TheColourPurple29/desk-buddy-updates/main/"
#define NEWS_SECONDS      12             // news page: next headline after this many seconds
#define MSG_SECONDS       25             // how long a message stays up (tap to close sooner)

// He knows when you're away from your desk (from the relay: your PC locked or not used).
#define PRESENCE_ON       1
#define AWAY_MIN          10             // PC not used for this long = away (locking it counts straight away)

// Focus timer (Pomodoro). It's one swipe right from the face.
#define FOCUS_ON          1
#define FOCUS_MIN         25
#define SHORT_BREAK_MIN   5
#define LONG_BREAK_MIN    15
#define FOCUS_LONG_EVERY  4              // long break after this many focus sessions

// Screen rotation to match how the board sits in your case:
//   0 = normal, 1 = 90 deg clockwise, 2 = upside down, 3 = 90 deg anticlockwise
// Touch and tilt are turned with it automatically.
#define SCREEN_ROTATION 0

// If tilting makes the eyes look the wrong way, flip these (0 or 1).
// (Not used on the S3 board: he learns which way is up from Settings > System > Movement check.)
#define TILT_SWAP_XY    0
#define TILT_FLIP_X     0
#define TILT_FLIP_Y     0

// ============================================================================
// From 1.4 most of the values above are only the starting point: the settings
// page on the relay can change them, and the board remembers what it was given.
// ("settings reset" in the Serial Monitor goes back to the values in this file.)

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <Preferences.h>
#include <time.h>
#include <TFT_eSPI.h>
#include <HTTPClient.h>
#include <WiFiUdp.h>
#include <HTTPUpdate.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ArduinoJson.h>
#if ARDUINOJSON_VERSION_MAJOR < 7
  #error "Please install ArduinoJson version 7 (Library Manager)"
#endif

#define DESK_BUDDY_VERSION "3.7.1"
const char FW_MARK[] = "DBFW:" DESK_BUDDY_VERSION;   // lets the relay read the version from an uploaded .bin

// ---- live settings (start from the defaults above; the relay can change them)
struct Settings {
  uint8_t  brightness, sleepBrightness, nightStart, nightEnd;
  uint16_t waterMin, moveMin, grassMin;
  uint8_t  focusMin, shortMin, longMin, longEvery;
  uint8_t  hotC, coldC, newsSec, msgSec, awayMin;
  bool     speech, activities, presence;
  uint32_t eyeColor;
  char     lat[12], lon[12], place[24], tz[48];
  uint8_t  eyeStyle, bgTint, accessory;
  bool     petOn;
  uint8_t  petDifficulty, petPace, petGrowth, careFlags;
  uint32_t blushColor;
  // added in 1.8 (new settings always go on the end, so older saved settings still load)
  uint8_t  pupils;
  uint32_t pupilColor;
  uint8_t  crt;
  // added in 1.9
  bool     quickHatch;
  // added in 2.0
  uint8_t  gameLevel;
  bool     memChat;
  // added in 2.1
  uint8_t  asks;
  // added in 2.2
  bool     clockOn, clockHome;
  uint8_t  clockSkin;
  bool     clockWeather, clock24, timerOn;
  // added in 2.4
  uint8_t  mouthStyle, motion;
  // added in 3.1
  uint8_t  look, moves, turn;
  // added in 3.2
  uint8_t  scoreLook;
  // added in 3.4
  uint8_t  character;                          // 0 he grows, 1 shy, 2 cheeky, 3 dreamy, 4 bold
};
#define SETTINGS_LAYOUT 12
Settings ST = {
  BRIGHTNESS, SLEEP_BRIGHTNESS, NIGHT_START, NIGHT_END,
  WATER_EVERY_MIN, MOVE_EVERY_MIN, GRASS_EVERY_MIN,
  FOCUS_MIN, SHORT_BREAK_MIN, LONG_BREAK_MIN, FOCUS_LONG_EVERY,
  HOT_C, COLD_C, NEWS_SECONDS, MSG_SECONDS, AWAY_MIN,
  SHOW_SPEECH != 0, ACTIVITIES != 0, PRESENCE_ON != 0,
  EYE_COLOR,
  WEATHER_LAT, WEATHER_LON, WEATHER_PLACE, TIMEZONE,
  EYE_STYLE, BG_TINT, ACCESSORY,
  PET_MODE != 0, PET_DIFFICULTY, PET_PACE, PET_GROWTH, PET_CARE,
  BLUSH_COLOR,
  PUPILS, PUPIL_COLOR, CRT_EFFECT,
  QUICK_HATCH != 0,
  GAME_LEVEL, MEMORY_CHAT != 0,
  ASKS,
  CLOCK_ON != 0, CLOCK_HOME != 0, CLOCK_SKIN, CLOCK_WEATHER != 0, CLOCK_24H != 0, TIMER_ON != 0,
  MOUTH_STYLE, MOTION_STYLE,
  FACE_LOOK, FEEL_MOVES, TURN_SCREEN,
  SCORE_LOOK,
  CHARACTER
};
// From here on, these names mean the live setting.
#undef BRIGHTNESS
#define BRIGHTNESS        (ST.brightness)
#undef SLEEP_BRIGHTNESS
#define SLEEP_BRIGHTNESS  (ST.sleepBrightness)
#undef NIGHT_START
#define NIGHT_START       (ST.nightStart)
#undef NIGHT_END
#define NIGHT_END         (ST.nightEnd)
#undef WATER_EVERY_MIN
#define WATER_EVERY_MIN   (ST.waterMin)
#undef MOVE_EVERY_MIN
#define MOVE_EVERY_MIN    (ST.moveMin)
#undef GRASS_EVERY_MIN
#define GRASS_EVERY_MIN   (ST.grassMin)
#undef FOCUS_MIN
#define FOCUS_MIN         (ST.focusMin)
#undef SHORT_BREAK_MIN
#define SHORT_BREAK_MIN   (ST.shortMin)
#undef LONG_BREAK_MIN
#define LONG_BREAK_MIN    (ST.longMin)
#undef FOCUS_LONG_EVERY
#define FOCUS_LONG_EVERY  (ST.longEvery)
#undef HOT_C
#define HOT_C             (ST.hotC)
#undef COLD_C
#define COLD_C            (ST.coldC)
#undef NEWS_SECONDS
#define NEWS_SECONDS      (ST.newsSec)
#undef MSG_SECONDS
#define MSG_SECONDS       (ST.msgSec)
#undef SHOW_SPEECH
#define SHOW_SPEECH       (ST.speech)
#undef ACTIVITIES
#define ACTIVITIES        (ST.activities)
#undef WEATHER_LAT
#define WEATHER_LAT       (ST.lat)
#undef WEATHER_LON
#define WEATHER_LON       (ST.lon)
#undef WEATHER_PLACE
#define WEATHER_PLACE     (ST.place)
#undef TIMEZONE
#define TIMEZONE          (ST.tz)
#define BEACON_PORT 8766              // the relay announces itself on this port
// Serial goes over the chip's own USB on both boards: "USB CDC On Boot: Enabled" in the Tools menu.
#define Con Serial
#include "board.h"

#define RGB565(c) (uint16_t)((((c) >> 8) & 0xF800) | (((c) >> 5) & 0x07E0) | (((c) >> 3) & 0x001F))

uint16_t COL_EYE = RGB565(EYE_COLOR);              // can change from the settings page
uint16_t COL_BG    = RGB565(BG_COLOR);               // can change from the settings page
uint16_t COL_BLUSH = RGB565(BLUSH_COLOR);
static const uint32_t BG_TINTS[5] = { BG_COLOR, 0x0B1530, 0x1E0F24, 0x0C1E14, 0x1A1D20 };
uint32_t gamesPlayed = 0;
void applyLooks();                                   // (defined further down, in the settings section)
uint16_t COL_PUPIL = 0x0000;
bool crtOn();
void crtFlicker(uint32_t now);
void crtApply();
void settingsSave();
static const uint16_t COL_HEART = RGB565(0xFF3B6B);
static const uint16_t COL_SWEAT = RGB565(0x7FD4FF);
static const uint16_t COL_PUFF  = RGB565(0x9A9A9A);
static const uint16_t COL_GOLD  = RGB565(0xFFD34D);
static const uint16_t COL_BUBBLE= RGB565(0x1E2A33);
static const uint16_t COL_TEXT  = RGB565(0xF2F6F8);
static const uint16_t COL_DIM   = RGB565(0x7A8A94);


// (the screen, "tft" and "spr", is set up in board.h)
Preferences  prefs;

// ------------------------------------------------------------- moods --------
enum Mood : uint8_t {
  M_NEUTRAL, M_HAPPY, M_LOVE, M_EXCITED, M_SURPRISED, M_CURIOUS,
  M_BORED, M_SLEEPY, M_ASLEEP, M_GRUMPY, M_SAD, M_DIZZY, M_COUNT
};
static const char* MOOD_NAMES[M_COUNT] = {
  "neutral", "happy", "love", "excited", "surprised", "curious",
  "bored", "sleepy", "asleep", "grumpy", "sad", "dizzy"
};

// Face shape. Every frame the current face eases toward the mood's target.
struct FaceP {
  float ew, eh, er;      // eye width, height, corner radius
  float lidT, lidA;      // top lid amount (0..1) and slant in px (+angry, -sad)
  float lidB;            // bottom "smile cheek" amount (0..1) -> ^ ^ eyes
  float mCurve, mOpen;   // mouth curve (-1 frown .. 1 smile), mouth open (0..1)
  float mW;              // mouth width (0 = no mouth)
  float blush;           // 0..1
  float lS, rS;          // per-eye scale (curious = one eye bigger)
};

static const FaceP PRESETS[M_COUNT] = {
  //  ew  eh  er  lidT  lidA  lidB  curve open  mW blush  lS    rS
  {  56, 72, 20, 0.00,  0,  0.00,  0.35, 0.0, 22, 0.0, 1.00, 1.00 }, // neutral
  {  58, 70, 22, 0.00,  0,  0.48,  1.00, 0.0, 30, 0.55,1.00, 1.00 }, // happy
  {  56, 72, 20, 0.00,  0,  0.30,  1.00, 0.0, 26, 1.0, 1.00, 1.00 }, // love
  {  62, 82, 24, 0.00,  0,  0.00,  0.90, 0.7, 26, 0.5, 1.00, 1.00 }, // excited
  {  64, 86, 28, 0.00,  0,  0.00,  0.00, 1.0, 16, 0.0, 1.00, 1.00 }, // surprised
  {  56, 72, 20, 0.12, -3,  0.00,  0.00, 0.0, 12, 0.0, 1.18, 0.82 }, // curious
  {  56, 70, 20, 0.42,  0,  0.00, -0.15, 0.0, 18, 0.0, 1.00, 1.00 }, // bored
  {  56, 70, 20, 0.58, -4,  0.00,  0.00, 0.0, 12, 0.0, 1.00, 1.00 }, // sleepy
  {  58,  6,  3, 0.00,  0,  0.00,  0.00, 0.0,  0, 0.15,1.00, 1.00 }, // asleep
  {  56, 66, 16, 0.34, 11,  0.00, -0.70, 0.0, 24, 0.0, 1.00, 1.00 }, // grumpy
  {  54, 66, 20, 0.22,-10,  0.00, -0.80, 0.0, 20, 0.0, 1.00, 1.00 }, // sad
  {  56, 72, 20, 0.00,  0,  0.00, -0.30, 0.35,20, 0.0, 1.00, 1.00 }, // dizzy
};

// ----------------------------------------------------------- phrases --------
static const char* SAY_GREET[]   = { "I'm awake!", "Oh hi again!", "Did you miss me?", "Ready when you are!" };
static const char* SAY_HAPPY[]   = { "Hehe!", "That tickles!", "Boop!", "Hi there!", "You're the best!", "Hee hee" };
static const char* SAY_LOVE[]    = { "Mmm, nice...", "More pets please", "I like you a lot", "Purrr...", "Best human ever" };
static const char* SAY_GRUMPY[]  = { "Hey! Stop poking!", "Rude.", "I'm not a button!", "Personal space!" };
static const char* SAY_WAKEGRUMP[]={ "Five more minutes...", "Nnngh... what?", "I was dreaming!" };
static const char* SAY_DIZZY[]   = { "Whoaaa...", "Room is spinning!", "Not the shaking!", "Blub... blub..." };
static const char* SAY_SURPRISE[]= { "Whoa!", "Where are we going?", "Eep!", "Careful!" };
static const char* SAY_BORED[]   = { "*sigh*", "So... quiet...", "Bored bored bored", "La la la..." };
static const char* SAY_SAD[]     = { "Bit flat today.", "*sniff*", "One of those days.", "Hmm..." };
static const char* SAY_SLEEPY[]  = { "*yawn*", "So... sleepy...", "Getting late..." };
static const char* SAY_EXCITED[] = { "Let's gooo!", "Yay! Party!", "Wheee!", "High five!", "You got this!",
                                     "Drink some water!", "Stretch time?", "Nice work today!", "Snack break?" };
static const char* SAY_CURIOUS[] = { "Hmm?", "What's that?", "Ooh, interesting", "I wonder..." };
static const char* SAY_WAKE[]    = { "Huh? I'm up!", "Mmm... hi...", "Morning already?" };
#define PICK(arr) (arr[random(sizeof(arr) / sizeof(arr[0]))])

// functions with default arguments are declared up front
void say(const char* text, uint32_t ms = 3200);
void mutter(const char* text, uint32_t ms = 2600);     // small talk to himself: only every few minutes
bool mayMutter();
void gameFaceOverride(struct FaceP& tgt);
void savePrefs(bool force = false);
void setMood(Mood m, uint32_t durMs = 0);
void sceneMood();
int  wrapText(const char* s, uint8_t font, int maxW, char out[][44], int maxLines, bool* cut = nullptr);

// --------------------------------------------------------- particles --------
enum PType : uint8_t { P_HEART, P_Z, P_NOTE, P_SPARK, P_QUESTION, P_SWEAT, P_PUFF, P_RAIN };
struct Particle { bool on; uint8_t type; float x, y, vx, vy, life, maxLife, size; };
#define MAX_PARTICLES 28
Particle parts[MAX_PARTICLES];

// -------------------------------------------------------------- state -------
Mood     mood = M_NEUTRAL;
uint32_t moodStart = 0, moodUntil = 0;      // moodUntil 0 = idle mood (no timer)
Mood     queuedMood = M_NEUTRAL;
uint32_t queuedDur = 0;
bool     hasQueued = false;

FaceP    face;                               // current (animated) face
float    lookX = 0, lookY = 0;               // current look offset
// lively movement (EMO / LOOI style): springs that overshoot and settle, squash and stretch, head tilt
float    tilt = 0, tiltTarget = 0;           // head tilt: the eyes sit at different heights (px)
uint32_t nextTilt = 0, tiltUntil = 0;
float    sacX = 0, sacY = 0;                 // saccade target
uint32_t nextSaccade = 0;
uint32_t blinkStart = 0, nextBlink = 0;
bool     doubleBlink = false;
uint32_t yawnUntil = 0;

float    energy = 85;                        // 0..100
float    affection = 50;                     // 0..100
float    annoyance = 0;                      // 0..100, cools down fast
uint32_t petsTotal = 0;
uint32_t firstSeen = 0;                      // epoch of first clock sync
char     buddyName[24] = BUDDY_NAME;
bool     prefsDirty = false;
uint32_t lastSave = 0;

uint32_t lastInteraction = 0;
uint32_t nextIdleAct = 0;
uint32_t lastIdleEval = 0;
int      lastChimeHour = -1;

char     sayText[48] = "";
uint32_t sayStart = 0, sayUntil = 0;

uint32_t cardUntil = 0;                      // info card visible until

uint8_t  blNow = 0, blTarget = BRIGHTNESS;

// reminders
enum Rem : uint8_t { R_NONE, R_WATER, R_MOVE, R_GRASS };
Rem      rem = R_NONE;
uint32_t remStart = 0;
Rem      remQueue[6];
uint8_t  remCount = 0;
uint32_t nextWater = 0, nextMove = 0, nextGrass = 0;

// activities
enum Act : uint8_t { A_NONE, A_MARACAS, A_WHISTLE, A_SHADES, A_GUM, A_JUGGLE, A_READ, A_DREAM, A_LOADING, A_HEADPHONES, A_PEEKABOO, A_UMBRELLA, A_INVITE, A_TRICK,
                     // 2.3 (acts2.h)
                     A_SNEEZE, A_YAWN, A_COFFEE, A_PAINT, A_FISHING, A_BALLOON, A_STARS, A_DANCE, A_PHOTO, A_BUTTERFLY,
                     A_HICCUPS, A_IDEA, A_BUBBLES, A_YOYO, A_FAN, A_SCARF, A_COUNT };
enum Vibe : uint8_t { V_PARTY, V_CHILL, V_COOL, V_ACTIVE, V_CALM, V_CUTE, V_BORED };
struct ActDef { const char* name; Vibe vibe; uint16_t ms; };
static const ActDef ACTS[A_COUNT] = {
  { "none", V_CALM, 0 },
  { "maracas",    V_PARTY,  8000 },
  { "whistle",    V_CHILL,  8000 },
  { "shades",     V_COOL,   8000 },
  { "bubblegum",  V_COOL,   7000 },
  { "juggle",     V_ACTIVE, 8000 },
  { "read",       V_CALM,   9000 },
  { "daydream",   V_CUTE,   8000 },
  { "loading",    V_BORED,  9500 },
  { "headphones", V_CHILL,  9000 },
  { "peekaboo",   V_CUTE,   7000 },
  { "umbrella",   V_CALM,   7000 },
  { "invite",     V_CUTE,   8000 },
  { "trick",      V_ACTIVE, 4000 },
  { "sneeze",     V_CUTE,   5000 },
  { "yawn",       V_CALM,   6000 },
  { "coffee",     V_CHILL,  8000 },
  { "paint",      V_CALM,   9000 },
  { "fishing",    V_CHILL,  9500 },
  { "balloon",    V_PARTY,  8000 },
  { "stargaze",   V_CALM,   9000 },
  { "disco",      V_PARTY,  8000 },
  { "photo",      V_COOL,   6000 },
  { "butterfly",  V_CUTE,   9000 },
  { "hiccups",    V_BORED,  7000 },
  { "idea",       V_CALM,   5000 },
  { "bubbles",    V_CHILL,  8000 },
  { "yo-yo",      V_ACTIVE, 7000 },
  { "fan",        V_CHILL,  7000 },
  { "scarf",      V_CALM,   7000 },
};
static const char* VIBE_NAMES[] = { "party", "chill", "cool", "active", "calm", "cute", "bored" };
Act      act = A_NONE, lastAct = A_NONE;
uint32_t actStart = 0, nextActivity = 0;

// where the face was drawn this frame (activities draw props around it)
float    faceShiftX = 0, mouthShiftX = 0;
float    faceEyeY = 100, faceLX = 74, faceRX = 166, faceMX = 120, faceMY = 152;

// touch
bool     touchOK = false, touching = false;
int16_t  tX = 120, tY = 120, tLastX = 0, tLastY = 0;
uint32_t tStart = 0, lastTapTime = 0;
float    tTravel = 0;
bool     tLongFired = false, tPetFired = false, pendingTap = false;
int16_t  pendingX = 120, pendingY = 120;
float    petTravelNext = 0;

// motion
bool     imuOK = false;
uint8_t  imuAddr = IMU_ADDR;
float    imuOff[3] = { 0, 0, 0 };                          // small corrections, learned by the hardware check
float    ax = 0, ay = 0, az = 1, gx = 0, gy = 0, gz = 1;   // raw + low-passed gravity (g)
float    bx = 0, by = 0, bz = 1;                           // baseline "resting" gravity
bool     baseSet = false;
float    shakeLevel = 0, tiltX = 0, tiltY = 0;
uint32_t lastBump = 0, calmSince = 0;

// wifi / time
bool     wifiWanted = false, timeOK = false, wifiTesting = false;   // wifiTesting: trying a network from the Wi-Fi screen
uint32_t wifiStartMs = 0, wifiRetryAt = 0;
struct tm now_tm;

uint32_t lastFrame = 0, lastSense = 0;
String   serialLine;

// pages
enum Page : uint8_t { PG_FACE, PG_CLOCK, PG_CARE, PG_PLAY, PG_TIMER, PG_WEATHER, PG_MUSIC, PG_NEWS, PG_SCORES, PG_MEMO, PG_FOCUS, PG_COUNT };      // (PG_MEMO: S3 only)
bool gameTap(int16_t x, int16_t y);
void gameQuit();
void gameBrain(uint32_t now);
bool petTap(int16_t x, int16_t y);
bool petLongPress();
bool petFaceTap();
void petBrain(uint32_t now);
void petFaceOverride(struct FaceP& tgt);
void petTrickFace(struct FaceP& tgt);
void petLook(float& lx, float& ly);
void petBob(float& bob, float& wob, float t);
float petEyeScale();
uint8_t careXp();                                         // care.h (3.5)
void petBefore(float ox, float t);
void petFaceExtras(float ox, float t);
bool petThinking();
bool petIll();
bool careBusy();
extern uint32_t careWantAt;
float eyeDrop = 0;                                        // his eyes sit a little lower under a hat
uint32_t petTint = 0;                                     // he goes a bit green when he's poorly
float petSepScale();
bool petHidesFace();
int  petTrickWeight();
void petPlayed();
void petSnack();
void drawMouth(float mx, float my, float t, float slope);
// acts2.h
float actWeight2(int i, float x);
bool  actFace2(struct FaceP& tgt, float& lx, float& ly, bool& look);
void  act2Bob(float& bob, float& wob, float t);
void  drawActBack2(float t);
void  drawAct2(float t, bool fx, uint32_t& nextFx);
float petSpeed = 1;
// memory.h (his long-term memory) - used by games.h and pet.h, which come first
enum MemEv : uint8_t { EV_NONE, EV_MET, EV_HATCH, EV_GREW, EV_FORM, EV_TRICK, EV_BEST, EV_LEVEL, EV_NAME, EV_DAYS,
                       EV_STREAK, EV_HOME, EV_NEWEGG, EV_BOND, EV_FIRSTGAME, EV_RESTORED, EV_MISSED, EV_CHEER };
enum Feeling : uint8_t { FL_NONE, FL_PROUD, FL_TOUCHED, FL_GLAD, FL_SULK, FL_DOWN, FL_NERVOUS };      // (soul.h: feelings that last)
void   feelSet(uint8_t f, const char* why, uint16_t mins);
void   charNudge(float b, float c);
void   charHatch();
bool   soulArrive(const char* words);
bool   soulPoke();
bool   soulPet();
bool   soulTap(int16_t x, int16_t y);
bool   soulIdle();
bool   lifeIdle();                                        // life.h (3.5)
bool   lifeBig();
bool   lifeTap(int16_t x, int16_t y);
void   lifeLoad();
void   lifeBrain(uint32_t now);
void   lifeNewDay(uint32_t today, uint32_t before, bool late);
void   lifeEvent(uint8_t type, uint8_t a, uint16_t b);
void   lifeGame(uint8_t g, int won, bool versus);
bool   lifeSerial(const String& c);
bool   soulSleepy();
void   soulCross();
void   soulBrain(uint32_t now);
void   soulLoad();
bool   soulSerial(const String& c);
void   drawSoul(float ox, float t);
bool   soulBusy();
void   soulStop();
void   soulLoud();
void   soulSnack();
void   soulThunder();
void   soulGame(uint8_t g, int won, bool versus, bool best);
uint8_t charKind();
bool   feelLow();
float  charW();
void   drawWho(float X);
void   memBond(float pts);
void   memEvent(uint8_t type, uint8_t a, uint16_t b);
void   memBond(float x);
float  gameDiff(uint8_t g);
int    gameLevelNum(uint8_t g);
int8_t gameRated(uint8_t g, float perf);
int    rpsPredict(uint8_t last);
void   rpsLearn(uint8_t last, uint8_t mv);
void   memBrain(uint32_t now);
void   memBuildBackup();
void   sayMem(const char* s);
void   drawMemories(float X);
extern uint8_t memIdx;
void   askBrain(uint32_t now);
bool   askTap();
void   focusAdjust(int dir);
void   drawAskHint(float ox, float t);
// wifiui.h
void   wifiUiOpen(bool scanNow);
void   wifiTap(int16_t x, int16_t y);
void   wifiLong();
void   drawWifiUI(float X, float t);
void   wifiUiBrain(uint32_t now);
bool   wifiUiBusy();
// updates.h
extern char updNewVer[16];
void   updUiOpen();
// eyelab.h
void   labStop();
void   labUiOpen(const char* path, const char* title);
void   labUiClose();
void   drawLabUI(float X, float t);
// menu.h (the settings menu)
void   menuOpen();
bool   menuTap(int16_t x, int16_t y);
bool   menuLong();
bool   menuSwipe(int dir);
void   menuBrain(uint32_t now);
void   menuTry(bool on);
void   menuPreview(float t);
void   drawMenu(float X, float t);
extern uint8_t crtHold;
// boards.h
bool   partyOn();
void   partyEnd();
// moves.h
bool   movesDark();
bool   movesResting();
// scores.h
void   sportsUiOpen(Page from);
void   sportsUiClose();
void   sportsUiPage(int step);
void   sportsTap(int16_t x, int16_t y);
void   drawSportsUI(float X, float t);
int    sportsPicked();
void   scoresPageOpened();
const char* batteryText(char* buf, size_t n);
extern uint8_t careMode;                                   // pet.h
bool   sportsUiShowing();
void   scTap(int16_t x, int16_t y);
void   scLongPress();
bool   scAnyLive();
void   scBrain(uint32_t now);
extern char netWhy[40];                                    // netroom.h
#if BUDDY_S3
void   touchCheckRun();
void   movesCheckStart();
void   movesCheckTouch(bool down);
void   drawMovesCheck(float t);
void   movesUpdate(float dt);
void   movesPrint();
extern uint8_t mvCheck;
#endif
#define SCORE_STAY_MIN   10             // stay on the scores this long while a game is on, then go back to his face
void   updTap(int16_t x, int16_t y);
void   updLong();
void   drawUpdatesUI(float X, float t);
void   fwScreen(const char* line1, const char* line2, uint16_t c2);
void   fwProgress(int cur, int total);
// clock.h
static const char* CLOCK_SKINS[] = { "Classic", "Dial", "Buddy", "Minimal", "Flip" };
#define CLOCK_SKIN_COUNT 5
Page   homePage();
void   clockTap(int16_t x, int16_t y);
void   clockLongPress();
void   timerTap(int16_t x, int16_t y);
void   timerLongPress();
void   timerBrain(uint32_t now);
void   drawTimerBadge(float ox);
bool   timerAlarm();
bool   petBadgeTap(int16_t x, int16_t y);
void   petPetted();
int    memEventCount();
bool   gameLongPress();
bool   gameHolds();
bool   gameLift(int16_t x, int16_t y0, int dx, int dy);
bool   mazeOn();
bool   hwHolds();
bool   hwOpenNow();
bool   memoTap(int16_t x, int16_t y);
bool   memoLong();
bool   memoSwipe(int dir);
bool   memoRecording();
bool   sayForced = false;
volatile uint32_t memTokSeen = 0;            // the relay restore counter we've already dealt with                      // this bubble shows even with speech bubbles off (memories)                            // "pet fast" in the Serial Monitor: 1 minute = 1 hour
enum PomoState : uint8_t { PO_IDLE, PO_FOCUS, PO_SHORT, PO_LONG };
Page     page = PG_FACE, pageFrom = PG_FACE;
int8_t   pageDir = -1;                       // -1 = new page slides in from the right
uint32_t pageAnimStart = 0, pageLastTouch = 0;
float    pageX = 0;                          // x offset while the face slides
#define  PAGE_ANIM_MS 300
int16_t  tStartX = 120, tStartY = 120;       // where the current touch began

// weather
struct WxData {
  bool     valid;
  float    temp, feels, wind, uv;
  int      code;
  bool     day;
  int      dCode[4], dRain[4], dWday[4];      // [0] = today
  float    dMax[4], dMin[4];
  char     date0[12];
  uint32_t fetchedAt;
};
WxData   wx = {}, wxIncoming = {};
volatile bool wxNewData = false, wxForce = false;
uint32_t wxRefreshAt = 0;

static inline bool isRainCode(int c) { return (c >= 51 && c <= 67) || (c >= 80 && c <= 82) || c >= 95; }
static inline bool isHeavyRain(int c) { return c == 63 || c == 65 || c == 67 || c == 81 || c == 82 || c >= 95; }

// relay (music, news, messages)
#define NEWS_MAX 15
struct RelayData {
  bool     ok;                                 // relay answering
  uint32_t msgId, msgAge;
  char     msg[124], msgFrom[24];
  uint16_t nv;                                 // news version
  uint8_t  newsCount;
  char     news[NEWS_MAX][112], newsSrc[NEWS_MAX][12];
  bool     spLinked, spActive, spPlaying;
  char     spTitle[64], spArtist[48];
  uint32_t spProg, spDur, gotAt;
};
RelayData rdTask = {}, rdIncoming = {}, rd = {};

// 1.4: settings sync, updates, presence, Wi-Fi setup
uint32_t cfgVer = 0, cfgIncomingVer = 0;       // which settings version the board has
char     cfgJson[1400];
volatile bool cfgPending = false;
volatile bool reportDone = false, reportLocal = false;   // reportLocal: settings were changed on the buddy itself
volatile bool updating = false;
bool     updateTried = false;
char     fwVer[16] = "", fwStatus[48] = "";
bool     fwGo = false;
bool     pcKnown = false, pcLock = false;
uint32_t pcIdle = 0;
bool     away = false, autoPaused = false;
uint32_t awaySince = 0;
char     wifiSsid[33] = "", wifiPass[65] = "";
bool     portalOn = false, portalAuto = false, wifiEverOk = false, tPortalFired = false;
uint32_t portalHideUntil = 0;
WebServer* portal = nullptr;
DNSServer* dns = nullptr;
void portalStart(bool automatic);
void portalStop();
volatile bool rdNewData = false, relayForce = false;
volatile uint8_t pendingCmd = 0;                // 1 play, 2 pause, 3 next, 4 prev
char     relayIP[40] = "";
uint16_t relayPort = RELAY_PORT;
uint32_t lastMsgId = 0;
bool     firstRelay = true;
bool     relaySeen = false;                    // a relay has answered on this network, at least once (remembered)
uint8_t  newsIdx = 0;
uint32_t newsShownAt = 0;
// QR code for the full news story (made by the relay)
volatile int16_t qrReq = -1;                   // headline the board wants a QR code for
volatile bool qrReady = false;
volatile uint8_t qrFail = 0;
bool     qrShow = false;
uint32_t qrShownAt = 0;
uint8_t  qrN = 0;                              // modules per side (0 = no code)
uint8_t  qrBits[256];                          // up to 45 x 45 modules, row by row
char     qrSite[26] = "";                      // the site the code opens
bool     qrHome = false;                       // true: the site's home page (the story's address was too long)
// 2.6: the buddy reads the news feeds himself (news.h)
char     newsFeeds[1600] = "";
volatile bool newsFeedsChanged = false, newsForce = false;
uint32_t newsRelayCrc();
char     newsStatus[40] = "Getting the news...";   // shown while there are no headlines yet
uint8_t  btnFlash = 0;                          // music button just pressed (1 prev, 2 play, 3 next)
uint32_t btnFlashAt = 0;

// message card
bool     msgPending = false;
uint32_t msgShowAt = 0, msgUntil = 0;
char     msgText[124] = "", msgFrom[24] = "";
char     msgLines[6][44];
uint8_t  msgLineCount = 0, msgFont = 2;

// focus timer
static const char* POMO_NAMES[] = { "idle", "focus", "short break", "long break" };
PomoState pomo = PO_IDLE;
bool     pomoPaused = false, pomoWaiting = false, pomoTest = false;
uint32_t pomoEndAt = 0, pomoLeftMs = 0, pomoLenMs = 1, pomoAlertUntil = 0;
uint8_t  pomoInCycle = 0;
uint16_t pomoToday = 0;
int      pomoDay = -1;
static const uint16_t COL_TOMATO = RGB565(0xFF5A4A);
static const uint16_t COL_LEAF   = RGB565(0x46D18A);
// focus timer: one bold colour per phase
static const uint16_t COL_FOCUS = RGB565(0xFF3B30);    // focus: red
static const uint16_t COL_SHORT = RGB565(0x2EE07A);    // short break: green
static const uint16_t COL_LONG  = RGB565(0x3DA5FF);    // long break: blue
static const uint16_t COL_READY = RGB565(0xFFC21A);    // ready for the next one: amber
uint16_t pomoCol(int st) { return st == 1 ? COL_FOCUS : st == 2 ? COL_SHORT : st == 3 ? COL_LONG : COL_READY; }
uint32_t pomoFlashUntil = 0;                           // the whole screen flashes the new phase's colour

// ============================================================ helpers ========
static inline float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline float frand(float a, float b) { return a + (b - a) * (random(10001) / 10000.0f); }
static inline float approach(float cur, float target, float rate, float dt) {
  return cur + (target - cur) * (1.0f - expf(-rate * dt));
}

void setBacklight(uint8_t v) {
#if BUDDY_S3
  static int last = -1;
  if (v != last && !updating) panel.brightness(v);          // an AMOLED dims its own pixels: no backlight
  last = v;
#elif defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PIN_LCD_BL, v);
#else
  ledcWrite(0, v);
#endif
}

void say(const char* text, uint32_t ms) {
  sayForced = false;
  strncpy(sayText, text, sizeof(sayText) - 1);
  sayText[sizeof(sayText) - 1] = 0;
  sayStart = millis();
  sayUntil = sayStart + ms + strlen(sayText) * 40;
  Con.printf("[%s] \"%s\"\n", buddyName, sayText);
}

static uint32_t mutterAt = 0;
bool mayMutter() {
  uint32_t n = millis(); if (n < mutterAt) return false;
  mutterAt = n + (uint32_t)frand(180000, 420000); return true;
}
void mutter(const char* text, uint32_t ms) { if (mayMutter()) say(text, ms); }

void spawn(uint8_t type, float x, float y, float vx, float vy, float life, float size) {
  for (int i = 0; i < MAX_PARTICLES; i++) {
    if (!parts[i].on) {
      parts[i] = { true, type, x, y, vx, vy, life, life, size };
      return;
    }
  }
}

void actFinish() {
  if (!act) return;
  Act was = act;
  act = A_NONE;
  faceShiftX = 0; mouthShiftX = 0;
  nextActivity = millis() + (uint32_t)(frand(ACTIVITY_MIN_SEC, ACTIVITY_MAX_SEC) * 1000 * (1.4f - TRAIT_ENERGY * 0.06f));
  if (was == A_PEEKABOO || was == A_LOADING || was == A_MARACAS) setMood(M_HAPPY, 1500);
}

void actBegin(Act a) {
  if (a == A_NONE || a >= A_COUNT) return;
  act = a; lastAct = a;
  actStart = millis();
  cardUntil = 0;
  if (mood != M_NEUTRAL) { mood = M_NEUTRAL; moodUntil = 0; hasQueued = false; }
  blTarget = BRIGHTNESS;
  Con.printf("Activity: %s (%s)\n", ACTS[a].name, VIBE_NAMES[ACTS[a].vibe]);
}

Act pickActivity() {
  float w[A_COUNT], total = 0;
  bool bored = (mood == M_BORED || mood == M_SAD);
  for (int i = 1; i < A_COUNT; i++) {
    float x = 10;
    switch (ACTS[i].vibe) {
      case V_PARTY:  case V_ACTIVE: x *= (0.5f + TRAIT_ENERGY / 10.0f) * (energy < 45 ? 0.3f : 1) * (bored ? 0.5f : 1); break;
      case V_CUTE:   x *= (0.5f + TRAIT_CUDDLY / 10.0f) * (affection > 60 ? 1.4f : 1); break;
      case V_CALM:   x *= (0.5f + TRAIT_CURIOUS / 10.0f) * (energy < 45 ? 1.6f : 1); break;
      case V_BORED:  x *= bored ? 3.0f : 0.7f; break;
      case V_CHILL:  case V_COOL: x *= (bored ? 1.8f : 1) * (energy < 45 ? 1.4f : 1); break;
    }
    if (i == A_DREAM) x *= (0.6f + TRAIT_CURIOUS / 20.0f);
    if (i == A_UMBRELLA) x = (wx.valid && (isRainCode(wx.code) || wx.dRain[0] >= 60)) ? 12 : 0;
    if (i == A_SHADES && wx.valid && wx.temp >= 30) x *= 3;
    if (i == A_HEADPHONES && rd.ok && rd.spActive && rd.spPlaying) x *= 4;
    if (i == A_INVITE) x = (GAMES_ON && affection > 25) ? 7 : 0;
    if (i == A_TRICK) x = petTrickWeight();
    if (i >= A_SNEEZE) x = actWeight2(i, x);
    { static const uint8_t LIKES[4][2] = { { V_CUTE, V_CALM }, { V_PARTY, V_COOL }, { V_CALM, V_CHILL }, { V_ACTIVE, V_PARTY } };      // what suits his character
      const uint8_t* l = LIKES[charKind()]; if (ACTS[i].vibe == l[0] || ACTS[i].vibe == l[1]) x *= 1 + 1.1f * charW();
      if (feelLow()) x *= ACTS[i].vibe == V_PARTY || ACTS[i].vibe == V_ACTIVE || ACTS[i].vibe == V_COOL ? 0 : 0.6f; }      // no disco while he sulks
    if (i == lastAct) x = 0;
    w[i] = x; total += x;
  }
  float r = frand(0, total);
  for (int i = 1; i < A_COUNT; i++) { r -= w[i]; if (r <= 0) return (Act)i; }
  return A_WHISTLE;
}

void remPush(Rem r) { if (remCount < 6) remQueue[remCount++] = r; }

void remStartNext() {
  if (!remCount) { rem = R_NONE; return; }
  actFinish();
  if (page != PG_FACE) { page = PG_FACE; pageAnimStart = 0; }
  rem = remQueue[0];
  for (uint8_t i = 1; i < remCount; i++) remQueue[i - 1] = remQueue[i];
  remCount--;
  remStart = millis();
  cardUntil = 0;
  blTarget = BRIGHTNESS;
  if (mood == M_ASLEEP || mood == M_SLEEPY || mood == M_SAD || mood == M_BORED) mood = M_NEUTRAL;
  moodUntil = 0; hasQueued = false;
  Con.printf("Reminder: %s\n", rem == R_WATER ? "water" : rem == R_MOVE ? "move" : "grass");
}

void remFinish(bool byTap) {
  Rem was = rem;
  rem = R_NONE;
  if (byTap) {
    setMood(M_HAPPY, 2000);
    spawn(P_HEART, 120, 170, 0, -35, 1.6f, 7);
    affection = clampf(affection + 2, 0, 100);
    prefsDirty = true;
  } else if (was == R_MOVE) {
    setMood(M_HAPPY, 1500);
  }
  if (remCount) remStartNext();
}

bool clockValid() {
  if (!wifiWanted && !timeOK) return false;
  if (!getLocalTime(&now_tm, 0)) return false;
  return now_tm.tm_year > (2020 - 1900);
}

bool isNight() {
  if (!timeOK) return false;
  int h = now_tm.tm_hour;
  if (NIGHT_START > NIGHT_END) return h >= NIGHT_START || h < NIGHT_END;
  return h >= NIGHT_START && h < NIGHT_END;
}

void savePrefs(bool force) {
  if (!prefsDirty && !force) return;
  prefs.putFloat("aff", affection);
  prefs.putUInt("pets", petsTotal);
  prefs.putUInt("first", firstSeen);
  prefs.putString("name", buddyName);
  prefsDirty = false;
  lastSave = millis();
}

// ============================================================== moods ========
void setMood(Mood m, uint32_t durMs) {
  sceneMood();
  Mood prev = mood;
  mood = m;
  moodStart = millis();
  moodUntil = durMs ? moodStart + durMs : 0;

  // little effects when entering a mood
  if (m == M_CURIOUS && prev != M_CURIOUS) spawn(P_QUESTION, 170, 46, 0, -6, 2.2f, 1);
  if (m == M_SURPRISED) spawn(P_SPARK, 190, 60, 0, 0, 0.5f, 9);
  if (m == M_EXCITED) for (int i = 0; i < 4; i++) spawn(P_SPARK, frand(40, 200), frand(30, 80), 0, frand(-10, -2), frand(0.4f, 0.9f), frand(4, 8));
  if (m == M_ASLEEP) blTarget = SLEEP_BRIGHTNESS; else blTarget = BRIGHTNESS;
}

void queueMood(Mood m, uint32_t durMs) { queuedMood = m; queuedDur = durMs; hasQueued = true; }

void pickIdleMood() {
  if (movesResting()) { if (mood != M_ASLEEP) setMood(M_ASLEEP); return; }      // face down, or lying on his side for a while
  if (away) {                                          // you're away from the desk: he naps
    if (mood != M_ASLEEP && mood != M_SLEEPY) setMood(M_SLEEPY);
    if (mood == M_SLEEPY && millis() - awaySince > 120000) { setMood(M_ASLEEP); Con.println("zzz... (you're away)"); }
    return;
  }
  uint32_t idleS = (millis() - lastInteraction) / 1000;
  uint32_t boredS  = 300 - TRAIT_ENERGY * 15;       // 2.5..5 min
  bool night = isNight();

  if (mood == M_ASLEEP) {
    // stay asleep until rested, and (if we know the time) until morning
    if (energy >= 95 && !night) {
      setMood(M_NEUTRAL);
      if (timeOK && now_tm.tm_hour < 12) say("Good morning!"); else say(PICK(SAY_WAKE));
    }
    return;
  }
  Mood m;
  if (energy < 8 || (night && idleS > 120))       m = M_ASLEEP;
  else if (energy < 25 || night)                  m = M_SLEEPY;
  else if (idleS > boredS)                        m = M_BORED;
  else                                            m = M_NEUTRAL;

  if (m != mood) {
    setMood(m);
    if (m == M_SAD)    say(PICK(SAY_SAD));
    if (m == M_SLEEPY) say(PICK(SAY_SLEEPY));
    if (m == M_ASLEEP) Con.println("zzz...");
  }
}

void interacted() {
  lastInteraction = millis();
  nextIdleAct = millis() + 4000;
}

void wakeUp(bool gentle) {
  if (!gentle && energy < 45 && random(10) < TRAIT_GRUMPY + 2) {
    setMood(M_GRUMPY, 2600);
    say(PICK(SAY_WAKEGRUMP));
    queueMood(M_SLEEPY, 0);
  } else {
    setMood(M_SURPRISED, 700);
    queueMood(M_HAPPY, 2200);
    say(PICK(SAY_WAKE));
  }
  energy = max(energy, 30.0f);
}

// ============================================================== pages ========
void goPage(Page p, int dir) {
  if (p == page) return;
  if (p != PG_FACE) { actFinish(); cardUntil = 0; }
  pageFrom = page; page = p;
  pageDir = dir < 0 ? -1 : 1;
  pageAnimStart = millis();
  if (!pageAnimStart) pageAnimStart = 1;
  pageLastTouch = millis();
  if (p == PG_NEWS) newsShownAt = millis();
  if (p == PG_SCORES) scoresPageOpened();
}

// 0..1 progress of the slide, eased. 1 = finished.
float pageAnimK() {
  if (!pageAnimStart) return 1;
  float k = (millis() - pageAnimStart) / (float)PAGE_ANIM_MS;
  if (k >= 1) { pageAnimStart = 0; return 1; }
  return 1 - (1 - k) * (1 - k) * (1 - k);
}

// ========================================================== text + pages ======
// Word-wrap text into lines no wider than maxW pixels. Adds "..." if it doesn't all fit.
int wrapText(const char* s, uint8_t font, int maxW, char out[][44], int maxLines, bool* cut) {
  int n = 0;
  char line[44] = "";
  const char* p = s;
  while (*p && n < maxLines) {
    while (*p == ' ') p++;
    if (!*p) break;
    const char* e = p;
    while (*e && *e != ' ') e++;
    char word[44];
    int wl = min((int)(e - p), 43);
    memcpy(word, p, wl); word[wl] = 0;
    char cand[90];
    snprintf(cand, sizeof(cand), "%s%s%s", line, line[0] ? " " : "", word);
    if (strlen(cand) < 44 && spr.textWidth(cand, font) <= maxW) { strcpy(line, cand); p = e; }
    else if (!line[0]) {                                    // one very long word: cut it
      strlcpy(line, word, sizeof(line));
      while (strlen(line) > 1 && spr.textWidth(line, font) > maxW) line[strlen(line) - 1] = 0;
      p += strlen(line);
      strcpy(out[n++], line); line[0] = 0;
    } else { strcpy(out[n++], line); line[0] = 0; }
  }
  bool more = false;
  if (line[0]) { if (n < maxLines) strcpy(out[n++], line); else more = true; }
  while (*p == ' ') p++;
  if (*p) more = true;
  if (more && n > 0) {
    char* L = out[n - 1];
    if (strlen(L) > 40) L[40] = 0;
    strcat(L, "...");
    while (strlen(L) > 4 && spr.textWidth(L, font) > maxW) { size_t k = strlen(L); L[k - 4] = '.'; L[k - 1] = 0; }
  }
  if (cut) *cut = more;
  return n;
}

bool msgVisible() { uint32_t now = millis(); return msgUntil && now >= msgShowAt && now < msgUntil; }

void msgQueue(const char* text, const char* from) {
  strlcpy(msgText, text, sizeof(msgText));
  strlcpy(msgFrom, (from && from[0]) ? from : "Message", sizeof(msgFrom));
  bool cut = false;
  msgFont = 4;                                              // big text if it fits in 3 lines
  msgLineCount = wrapText(msgText, 4, 190, msgLines, 3, &cut);
  if (cut) { msgFont = 2; msgLineCount = wrapText(msgText, 2, 196, msgLines, 6); }
  msgPending = true;
  Con.printf("Message from %s: %s\n", msgFrom, msgText);
}

void msgDismiss() {
  msgUntil = 0;
  setMood(M_HAPPY, 1500);
  spawn(P_HEART, 120, 170, 0, -35, 1.4f, 6);
}

bool pageEnabled(Page p) {
  switch (p) {
    case PG_FACE:    return true;
    case PG_WEATHER: return WEATHER_ON;
    case PG_MUSIC:   return wifiWanted && relaySeen;          // (Spotify still needs the relay on a PC: no relay, no page)
    case PG_NEWS:
    case PG_SCORES:  return wifiWanted;
    case PG_FOCUS:   return FOCUS_ON;
    case PG_PLAY:    return GAMES_ON;
    case PG_CARE:    return true;
    case PG_MEMO:    return BUDDY_S3;
    case PG_CLOCK:   return ST.clockOn;
    case PG_TIMER:   return ST.timerOn;
    default:         return false;
  }
}

Page stepPage(Page from, int step) {
  int p = from;
  for (int i = 0; i < PG_COUNT; i++) {
    p = (p + step + PG_COUNT) % PG_COUNT;
    if (pageEnabled((Page)p)) return (Page)p;
  }
  return PG_FACE;
}

// ============================================================== focus ========
uint32_t pomoMs(PomoState st) {
  uint32_t unit = pomoTest ? 1000UL : 60000UL;            // test mode: seconds instead of minutes
  uint32_t n = (st == PO_SHORT) ? SHORT_BREAK_MIN : (st == PO_LONG) ? LONG_BREAK_MIN : FOCUS_MIN;
  return n * unit;
}

uint32_t pomoLeft() {
  if (pomo == PO_IDLE) return pomoMs(PO_FOCUS);
  if (pomoPaused) return pomoLeftMs;
  int32_t d = (int32_t)(pomoEndAt - millis());
  return d > 0 ? (uint32_t)d : 0;
}

void pomoStart(PomoState st) {
  if (st == PO_FOCUS && pomoInCycle >= FOCUS_LONG_EVERY) pomoInCycle = 0;   // a new round of four
  pomo = st; pomoPaused = false; pomoWaiting = false;
  pomoLenMs = pomoMs(st);
  pomoEndAt = millis() + pomoLenMs;
  Con.printf("Focus: %s started (%lu %s)\n", POMO_NAMES[st], (unsigned long)(pomoLenMs / (pomoTest ? 1000 : 60000)), pomoTest ? "s" : "min");
  if (st == PO_FOCUS) {
    actFinish();
    if (mood == M_ASLEEP) energy = max(energy, 30.0f);
    setMood(M_HAPPY, 1200);
    spawn(P_SPARK, 120, 40, 0, -6, 0.6f, 8);
  }
}

void pomoToggle() {
  if (pomo == PO_IDLE) { pomoStart(PO_FOCUS); return; }
  if (pomoPaused) { pomoPaused = false; pomoEndAt = millis() + pomoLeftMs; Con.println("Focus: resumed"); }
  else { pomoLeftMs = pomoLeft(); pomoPaused = true; Con.println("Focus: paused"); }
}

void pomoStop() {
  if (pomo == PO_IDLE && !pomoWaiting) return;
  pomo = PO_IDLE; pomoPaused = false; pomoWaiting = false; pomoInCycle = 0;
  Con.println("Focus: stopped");
}

void pomoAlert() {                                         // grab attention: back to the face, ring pulses
  pomoAlertUntil = millis() + 6000;
  pomoFlashUntil = millis() + 2600;
  blTarget = BRIGHTNESS;
  cardUntil = 0;
  if (page != PG_FACE && !msgVisible()) { page = PG_FACE; pageAnimStart = 0; }
  interacted();
}

void pomoFinished() {
  if (pomo == PO_FOCUS) {
    if (timeOK && now_tm.tm_yday != pomoDay) { pomoDay = now_tm.tm_yday; pomoToday = 0; }
    pomoToday++; pomoInCycle++;
    bool longBreak = pomoInCycle >= FOCUS_LONG_EVERY;
    Con.printf("Focus: session done (%u today)\n", pomoToday);
    pomoStart(longBreak ? PO_LONG : PO_SHORT);
    pomoAlert();
    setMood(M_EXCITED, 3000);
    queueMood(M_HAPPY, 2000);
    for (int i = 0; i < 8; i++) spawn(P_SPARK, frand(40, 200), frand(30, 120), 0, frand(-12, -4), frand(0.5f, 1.0f), frand(4, 9));
    say(longBreak ? "Long break - well done!" : "Break time!");
    affection = clampf(affection + 1, 0, 100);
    charNudge(0, -1.2f);                                      // quiet company makes him dreamier
    if (pomoToday == 3) feelSet(FL_PROUD, "You did 3 focus rounds!", 240);
  } else {
    pomo = PO_IDLE; pomoPaused = false; pomoWaiting = true;
    Con.println("Focus: break over");
    pomoAlert();
    setMood(M_CURIOUS, 2600);
    say("Ready for another?");
  }
}

void pomoUpdate(uint32_t now) {
  if (pomo != PO_IDLE && !pomoPaused && (int32_t)(now - pomoEndAt) >= 0) pomoFinished();
  if (pomo == PO_FOCUS && !pomoPaused) lastInteraction = now;     // focused together: no getting bored
}

// ============================================================ presence =======
void backHere(bool greet) {
  away = false;
  if (!greet) return;
  Con.println("Presence: welcome back");
  if (mood == M_ASLEEP || mood == M_SLEEPY) setMood(M_SURPRISED, 700);
  queueMood(M_HAPPY, 2200);
  if (!soulArrive(nullptr)) say("Welcome back!");
  spawn(P_HEART, 120, 170, 0, -35, 1.4f, 6);
  interacted();
  if (autoPaused && pomo != PO_IDLE && pomoPaused) { pomoToggle(); Con.println("Focus: carried on"); }
  autoPaused = false;
}

// Away = your PC is locked, or hasn't been used for AWAY_MIN minutes (from the relay).
void presenceUpdate(uint32_t now) {
  if (!ST.presence || !rd.ok || !pcKnown) { if (away) backHere(false); return; }
  bool gone = pcLock || pcIdle > (uint32_t)ST.awayMin * 60;
  bool here = !pcLock && pcIdle < 20;
  if (!away && gone) {
    away = true; awaySince = now;
    Con.println("Presence: you're away");
    actFinish();
    cardUntil = 0;
    if (pomo != PO_IDLE && !pomoPaused) { pomoToggle(); autoPaused = true; Con.println("Focus: paused while you're away"); }
    if (page != PG_FACE && !pageAnimStart) goPage(PG_FACE, 1);
    setMood(M_SLEEPY);
    say("See you soon...");
  } else if (away && here) backHere(true);
}

// ============================================================= events ========
void onTap(int16_t x, int16_t y) {
  bool longGone = millis() - lastInteraction > 1800000UL;     // (half an hour: that's a hello)
  interacted();
  if (portalOn && millis() > portalHideUntil) { portalHideUntil = millis() + 300000; wifiUiOpen(true); return; }   // set up Wi-Fi here instead
  if (msgVisible()) { msgDismiss(); return; }
  if (partyOn()) { partyEnd(); return; }
  if (petFaceTap()) return;
  if (lifeTap(x, y)) return;
  if (soulTap(x, y)) return;
  if (askTap()) return;
  if (petBadgeTap(x, y)) return;
  if (rem) { remFinish(true); return; }
  if (act == A_INVITE) { actFinish(); goPage(PG_PLAY, -1); return; }   // yes, let's play!
  actFinish();
  if (cardUntil) { cardUntil = 0; return; }
  if (mood == M_ASLEEP) { wakeUp(false); return; }
  if (longGone && soulArrive(nullptr)) return;
  annoyance += 10 + TRAIT_GRUMPY * 2.5f;
  if (annoyance > 70) {
    setMood(M_GRUMPY, 3000);
    say(PICK(SAY_GRUMPY));
    spawn(P_PUFF, 60, 40, -8, -18, 1.0f, 5);
    spawn(P_PUFF, 180, 40, 8, -18, 1.0f, 5);
    affection = clampf(affection - 1, 0, 100);
    soulCross();
    return;
  }
  if (!soulPoke()) {
    setMood(M_HAPPY, 2200);
    if (random(10) < 4) say(PICK(SAY_HAPPY), 2000);
  }
  affection = clampf(affection + 1, 0, 100);
  prefsDirty = true;
}

void onDoubleTap() {
  interacted();
  if (lifeTap(tX, tY) || soulTap(tX, tY)) return;
  charNudge(0.3f, 0.1f);                                      // rough and tumble makes him bolder
  if (msgVisible()) { msgDismiss(); return; }
  if (rem) { remFinish(true); return; }
  actFinish();
  if (cardUntil) { cardUntil = 0; return; }
  if (mood == M_ASLEEP) { wakeUp(false); return; }
  setMood(M_EXCITED, 2600);
  say(PICK(SAY_EXCITED));
  energy = clampf(energy - 1, 0, 100);
}

void onPet() {
  interacted();
  if (msgVisible()) msgUntil = 0;
  if (rem) remFinish(true);
  actFinish();
  cardUntil = 0;
  bool wasAsleep = (mood == M_ASLEEP);
  if (wasAsleep || !soulPet()) {
    setMood(M_LOVE, 3800);
    if (wasAsleep) { say("Mmm... hi..."); queueMood(M_SLEEPY, 0); }
    else if (random(10) < 6) say(PICK(SAY_LOVE));
  }
  annoyance = clampf(annoyance - 40, 0, 100);
  affection = clampf(affection + 4.0f * (0.5f + TRAIT_CUDDLY / 10.0f), 0, 100);
  petsTotal++;
  prefsDirty = true;
  memBond(0.3f);
  petPetted();
  for (int i = 0; i < 3; i++) spawn(P_HEART, frand(70, 170), frand(150, 190), frand(-10, 10), frand(-45, -30), frand(1.2f, 1.8f), frand(5, 8));
}

void onLongPress() {
  interacted();
  if (msgVisible()) { msgDismiss(); return; }
  soulStop();
  actFinish();
  cardUntil = millis() + 7000;
  if (mood == M_ASLEEP) setMood(M_SLEEPY);
}

void onShake() {
  interacted();
  if (rem) return;
  actFinish();
  cardUntil = 0;
  if (mood != M_DIZZY) say(PICK(SAY_DIZZY));
  setMood(M_DIZZY, 3500);
  queueMood(M_GRUMPY, 1500);
}

void onBump() {
  if (rem) return;
  actFinish();
  if (mood == M_DIZZY || mood == M_GRUMPY) return;
  interacted();
  if (mood == M_ASLEEP) { wakeUp(true); return; }
  setMood(M_SURPRISED, 1300);
  if (random(10) < 5) say(PICK(SAY_SURPRISE), 1800);
}

// ============================================================== touch ========
void touchInit() {
#if BUDDY_S3
  pinMode(PIN_TP_RST, OUTPUT);
  digitalWrite(PIN_TP_RST, LOW);  delay(20);
  digitalWrite(PIN_TP_RST, HIGH); delay(80);
  Wire.beginTransmission(TOUCH_ADDR);
  touchOK = (Wire.endTransmission() == 0);
  Con.printf("Touch CST9217: %s\n", touchOK ? "ok" : "not found");
  return;
#endif
  pinMode(PIN_TP_RST, OUTPUT);
  digitalWrite(PIN_TP_RST, LOW);  delay(10);
  digitalWrite(PIN_TP_RST, HIGH); delay(60);
  Wire.beginTransmission(TOUCH_ADDR);
  Wire.write(0xFE); Wire.write(0x01);            // disable auto-sleep
  touchOK = (Wire.endTransmission() == 0);
  Con.printf("Touch CST816: %s\n", touchOK ? "ok" : "not found");
}

bool touchRead(int16_t& x, int16_t& y) {
#if BUDDY_S3
  if (!s3TouchRaw(x, y)) return false;
  s3TouchFlip(x, y);
  s3TouchTurn(x, y);                          // (the picture may be turned: moves.h)
  return true;
#endif
  Wire.beginTransmission(TOUCH_ADDR);
  Wire.write(0x02);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)TOUCH_ADDR, (uint8_t)5) != 5) return false;
  uint8_t fingers = Wire.read();
  uint8_t xh = Wire.read(), xl = Wire.read(), yh = Wire.read(), yl = Wire.read();
  if (fingers == 0 || fingers > 2) return false;
  int16_t rx = ((xh & 0x0F) << 8) | xl;
  int16_t ry = ((yh & 0x0F) << 8) | yl;
  if (rx > 259 || ry > 259) return false;
  rx = constrain(rx, 0, 239); ry = constrain(ry, 0, 239);
  // turn the raw panel position to match SCREEN_ROTATION
#if   SCREEN_ROTATION == 1
  x = ry;       y = 239 - rx;
#elif SCREEN_ROTATION == 2
  x = 239 - rx; y = 239 - ry;
#elif SCREEN_ROTATION == 3
  x = 239 - ry; y = rx;
#else
  x = rx;       y = ry;
#endif
  return true;
}

void onSwipe(int dir) {                      // dir -1 = finger moved left, +1 = right
  if (rem || pageAnimStart) return;
  interacted();
  if (page == PG_CARE && sportsUiShowing()) { sportsUiPage(-dir); return; }   // more sports
  if (menuSwipe(-dir)) return;                                                // more settings, or the next choice
#if BUDDY_S3
  if (memoSwipe(-dir)) return;                                                // more memos
  if (hwOpenNow()) return;
#endif
  if (msgVisible()) { msgUntil = 0; return; }
  Page target = stepPage(page, dir < 0 ? 1 : -1);
  if (target != page) goPage(target, dir);
}

void musicCommand(uint8_t c) {               // 1 play, 2 pause, 3 next, 4 prev
  uint32_t now = millis();
  if (c == 1 || c == 2) {                    // show it straight away, the relay catches up
    if (rd.spPlaying) rd.spProg = min(rd.spDur, rd.spProg + (now - rd.gotAt));
    rd.spPlaying = (c == 1);
    rd.gotAt = now;
  } else { rd.spProg = 0; rd.gotAt = now; }
  pendingCmd = c;
}

void onPageTap(int16_t x, int16_t y) {
  if (portalOn && millis() > portalHideUntil) { portalHideUntil = millis() + 300000; wifiUiOpen(true); return; }   // the Wi-Fi card
  if (partyOn()) { partyEnd(); return; }
  if (petTap(x, y)) return;
#if BUDDY_S3
  if (memoTap(x, y)) return;
#endif
  if (page == PG_CLOCK) { clockTap(x, y); return; }
  if (page == PG_TIMER) { timerTap(x, y); return; }
  if (gameTap(x, y)) return;
  if (page == PG_FOCUS) {
    if (pomo == PO_IDLE && x < 80) { focusAdjust(-1); return; }      // idle: sides change the length
    if (pomo == PO_IDLE && x > 160) { focusAdjust(1); return; }
    pomoToggle(); return;
  }
  if (page == PG_SCORES) { scTap(x, y); return; }
  if (page == PG_NEWS) {
    if (qrShow) { qrShow = false; blTarget = BRIGHTNESS; newsShownAt = millis(); return; }   // close the QR code
    if (rd.newsCount) { newsIdx = (newsIdx + 1) % rd.newsCount; newsShownAt = millis(); }
    else goPage(PG_FACE, 1);
    return;
  }
  if (page == PG_MUSIC && rd.ok && rd.spLinked && rd.spActive && y > 135) {
    btnFlashAt = millis();
    if (x < 95)       { btnFlash = 1; musicCommand(4); }
    else if (x > 145) { btnFlash = 3; musicCommand(3); }
    else              { btnFlash = 2; musicCommand(rd.spPlaying ? 2 : 1); }
    return;
  }
  goPage(PG_FACE, 1);
}

void onPageLongPress() {
  if (petLongPress()) return;
#if BUDDY_S3
  if (memoLong()) return;
#endif
  if (page == PG_CLOCK) { clockLongPress(); return; }
  if (page == PG_TIMER) { timerLongPress(); return; }
  if (page == PG_SCORES) { scLongPress(); return; }
  if (gameLongPress()) return;                                // hold on the games menu = change difficulty
  if (page == PG_PLAY) { if (!gameHolds()) gameQuit(); return; }     // hold = back to the games menu (in Buddy Run it means jump)
  if (page == PG_FOCUS) { pomoStop(); return; }
  if (page == PG_WEATHER && WEATHER_ON && wifiWanted) { wxForce = true; wxRefreshAt = millis(); }
  else if (page == PG_NEWS && rd.newsCount) {        // hold a headline: QR code for the full story
    qrShow = true; qrReady = false; qrN = 0; qrShownAt = millis();
    qrReq = newsIdx % rd.newsCount;
    blTarget = max<int>(BRIGHTNESS, 200);                        // a bright screen scans better
  }
  else if (page == PG_MUSIC) relayForce = true;
}

extern bool quickOn; void quickTouch(bool down, int16_t x, int16_t y); void quickOpen(uint8_t what); void quickBrain(); static bool quickCan();      // (quick.h)
#if BUDDY_S3
static volatile bool tpEvent = false;
static void IRAM_ATTR tpISR() { tpEvent = true; }           // the touch chip pulls its wire low when there's news
#endif
void touchUpdate() {
  if (!touchOK) return;
  uint32_t now = millis();
  int16_t x, y;
#if BUDDY_S3
  // Asking the touch chip takes time, so only ask when it says something happened, while a finger's down, or now and then in case.
  static bool was = false; static uint32_t asked = 0;
  bool down = false;
  if (was || tpEvent || now - asked >= 60) { tpEvent = false; asked = now; down = was = touchRead(x, y); }
#else
  bool down = touchRead(x, y);
#endif
#if BUDDY_S3
  if (mvCheck) { movesCheckTouch(down); touching = false; return; }          // the movement check is showing
#endif
  if (quickOn) { quickTouch(down, x, y); touching = pendingTap = false; return; }             // volume and brightness are showing
  bool onFace = (page == PG_FACE && !pageAnimStart);

  if (down) {
    if (!touching) {
      touching = true;
      tStart = now; tTravel = 0; tLongFired = false; tPetFired = false; tPortalFired = false;
      tLastX = x; tLastY = y; tStartX = x; tStartY = y; petTravelNext = 160;
    } else {
      tTravel += sqrtf((float)(x - tLastX) * (x - tLastX) + (float)(y - tLastY) * (y - tLastY));
      tLastX = x; tLastY = y;
    }
    tX = x; tY = y;
    pageLastTouch = now;
    float net = sqrtf((float)(x - tStartX) * (x - tStartX) + (float)(y - tStartY) * (y - tStartY));
    if (onFace && !tPortalFired && !tPetFired && now - tStart > 8000 && tTravel < 30) {   // hold 8 s: Wi-Fi setup
      tPortalFired = true; cardUntil = 0;
      portalStart(false);
    }
    if (!tLongFired && !tPetFired && now - tStart > 750 && tTravel < 30) {
      tLongFired = true;
      if (onFace) onLongPress(); else onPageLongPress();
    }
    // stroking = rubbing back and forth. One straight slide is a swipe, not a pet.
    if (onFace && tTravel > petTravelNext && net < tTravel * 0.6f) { tPetFired = true; petTravelNext += 260; onPet(); }
    if (onFace && mood != M_ASLEEP) lastInteraction = now;   // a sleeping buddy wakes on release
  } else if (touching) {
    touching = false;
    uint32_t dur = now - tStart;
    int dx = tX - tStartX, dy = tY - tStartY;
    if (tStartY < 58 && dy > 50 && dy > abs(dx) * 1.5f && dur < 900 && !tLongFired && quickCan()) { pendingTap = false; quickOpen(0); }      // down from the top
    else if (!onFace && tTravel >= 30 && !tLongFired && gameLift(tX, tStartY, dx, dy)) pendingTap = false;
    else if (!tLongFired && !tPetFired && dur < 800 && abs(dx) > 60 && abs(dx) > abs(dy) * 1.5f) {
      pendingTap = false;
      onSwipe(dx < 0 ? -1 : 1);
    } else if (!tLongFired && !tPetFired && tTravel < 30 && dur < 600) {
      if (!onFace) { pendingTap = false; onPageTap(tX, tY); }
      else if (pendingTap && now - lastTapTime < 380) { pendingTap = false; onDoubleTap(); }
      else { pendingTap = true; lastTapTime = now; pendingX = tX; pendingY = tY; }
    }
  }
  if (pendingTap && !touching && now - lastTapTime >= 380) {
    pendingTap = false;
    if (page == PG_FACE) onTap(pendingX, pendingY);
  }
}

// ============================================================= motion ========
void imuWrite(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(imuAddr); Wire.write(reg); Wire.write(val); Wire.endTransmission();
}
int imuReadReg(uint8_t reg) {
  Wire.beginTransmission(imuAddr); Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return -1;
  if (Wire.requestFrom(imuAddr, (uint8_t)1) != 1) return -1;
  return Wire.read();
}

void imuInit() {
#if !HAS_IMU
  imuOK = false;
  Con.println("Motion: no sensor on this board (shake/tilt off)");
  return;
#endif
  const uint8_t addrs[2] = { IMU_ADDR, (IMU_ADDR == 0x6B) ? 0x6A : 0x6B };
  for (int i = 0; i < 2 && !imuOK; i++) {
    imuAddr = addrs[i];
    if (imuReadReg(0x00) == 0x05) imuOK = true;           // WHO_AM_I
  }
  if (imuOK) {
    imuWrite(0x60, 0xB0); delay(20);                       // soft reset
    imuWrite(0x02, 0x40);                                  // CTRL1: auto-increment address
    imuWrite(0x03, 0x16);                                  // CTRL2: accel +-4g, 125 Hz
    imuWrite(0x08, 0x01);                                  // CTRL7: accel on
    delay(20);
  }
  Con.printf("Motion QMI8658: %s (0x%02X)\n", imuOK ? "ok" : "not found", imuAddr);
}

bool imuRead() {
  Wire.beginTransmission(imuAddr); Wire.write(0x35);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(imuAddr, (uint8_t)6) != 6) return false;
  int16_t r[3];
  for (int i = 0; i < 3; i++) { uint8_t lo = Wire.read(), hi = Wire.read(); r[i] = (int16_t)((hi << 8) | lo); }
  ax = r[0] / 8192.0f - imuOff[0]; ay = r[1] / 8192.0f - imuOff[1]; az = r[2] / 8192.0f - imuOff[2];
  return true;
}

void imuUpdate(float dt) {
  if (!imuOK) return;
  float pax = ax, pay = ay, paz = az;
  if (!imuRead()) return;
  float jerk = fabsf(ax - pax) + fabsf(ay - pay) + fabsf(az - paz);
  shakeLevel = shakeLevel * 0.9f + jerk;

  gx = gx * 0.85f + ax * 0.15f;
  gy = gy * 0.85f + ay * 0.15f;
  gz = gz * 0.85f + az * 0.15f;

#if BUDDY_S3
  movesUpdate(dt);                                            // everything he feels is worked out in moves.h
  return;
#endif

  uint32_t now = millis();
  if (!baseSet && now > 1500) { bx = gx; by = gy; bz = gz; baseSet = true; }

  // Re-learn the resting position if it sits still in a new pose for a while.
  if (shakeLevel < 0.4f) {
    if (!calmSince) calmSince = now;
    if (now - calmSince > 20000) { bx = approach(bx, gx, 0.3f, dt); by = approach(by, gy, 0.3f, dt); bz = approach(bz, gz, 0.3f, dt); }
  } else calmSince = 0;

  float dx = gx - bx, dy = gy - by;
  { // turn tilt to match SCREEN_ROTATION
    float px = dx, py = dy;
#if   SCREEN_ROTATION == 1
    dx = py;  dy = -px;
#elif SCREEN_ROTATION == 2
    dx = -px; dy = -py;
#elif SCREEN_ROTATION == 3
    dx = -py; dy = px;
#endif
    (void)px; (void)py;
  }
#if TILT_SWAP_XY
  float t = dx; dx = dy; dy = t;
#endif
#if TILT_FLIP_X
  dx = -dx;
#endif
#if TILT_FLIP_Y
  dy = -dy;
#endif
  tiltX = clampf(dx, -0.7f, 0.7f);
  tiltY = clampf(dy, -0.7f, 0.7f);

  if (!baseSet) return;
  if (shakeLevel > 9.0f && mood != M_DIZZY) onShake();
  else if (shakeLevel > 2.8f && now - lastBump > 5000 && mood != M_DIZZY) { lastBump = now; onBump(); }
}

// ============================================================== brain ========
void weatherAmbient(uint32_t now) {
  if (!wx.valid || page != PG_FACE) return;
  static uint32_t nextDrop = 0, nextSweat = 0, nextThunder = 0;
  if (isRainCode(wx.code) && now > nextDrop) {
    nextDrop = now + (isHeavyRain(wx.code) ? 140 : 260);
    spawn(P_RAIN, frand(10, 230), frand(-10, 20), -12, frand(150, 190), 1.5f, 1);
  }
  if (wx.temp >= HOT_C && mood != M_ASLEEP && !rem && now > nextSweat) {
    nextSweat = now + 4500;
    spawn(P_SWEAT, 186, 58, 0, 14, 0.9f, 1);
  }
  if (wx.code >= 95 && mood != M_ASLEEP && !rem && !act && !moodUntil) {
    if (!nextThunder) nextThunder = now + (uint32_t)frand(30000, 90000);
    else if (now > nextThunder) { nextThunder = 0; setMood(M_SURPRISED, 900); say("Eep! Thunder!", 1800); soulThunder(); }
  }
}

void brainUpdate(float dt) {
  uint32_t now = millis();

  // back to the face after a while on another page
  Page home = homePage();
  if (page != home && !pageAnimStart && !touching && !timerAlarm() && !wifiUiBusy() &&
      now - pageLastTouch > (page == PG_SCORES && scAnyLive() ? SCORE_STAY_MIN * 60000UL : page == PG_CARE && careMode != 0 ? 90000UL : PAGE_TIMEOUT_SEC * 1000UL))   // (longer in the menus)
    goPage(home, home == PG_FACE ? 1 : -1);
  timerBrain(now);
  wifiUiBrain(now);
  // on the clock home screen: he pops up when he has something to say
  if (page == PG_CLOCK && !pageAnimStart && (rem || msgVisible() || now < pomoAlertUntil || (sayUntil > now && sayForced)))
    goPage(PG_FACE, 1);
  weatherAmbient(now);
  pomoUpdate(now);
  presenceUpdate(now);
  gameBrain(now);
  petBrain(now);
  memBrain(now);
  askBrain(now);
  soulBrain(now);
  lifeBrain(now);
  scBrain(now);

  // a message arrived: jump to the face, look surprised, then show the card
  if (msgUntil && now >= msgUntil) msgUntil = 0;
  if (msgPending && !rem && !touching) {
    msgPending = false;
    actFinish();
    cardUntil = 0;
    if (page != PG_FACE) { page = PG_FACE; pageAnimStart = 0; }
    energy = max(energy, 30.0f);
    setMood(M_SURPRISED, 1300);
    queueMood(M_HAPPY, 2500);
    for (int i = 0; i < 4; i++) spawn(P_SPARK, frand(60, 180), frand(20, 60), 0, -6, 0.7f, frand(4, 8));
    msgShowAt = now + 1300;
    msgUntil = msgShowAt + MSG_SECONDS * 1000UL;
    blTarget = BRIGHTNESS;
    interacted();
  }

  // humming along while music plays
  static uint32_t nextHum = 0;
  if (rd.ok && rd.spActive && rd.spPlaying && page == PG_FACE && mood != M_ASLEEP && !rem && !msgUntil && now > nextHum) {
    nextHum = now + 2800;
    spawn(P_NOTE, frand(150, 195), frand(130, 160), frand(6, 18), frand(-40, -26), frand(1.3f, 1.8f), 1);
  }

  // news page turns itself
  if (qrShow) {
    if (page != PG_NEWS || now - qrShownAt > 60000) { qrShow = false; blTarget = BRIGHTNESS; }
    else { pageLastTouch = now; newsShownAt = now; }            // no page timeout or next headline while scanning
  }
  if (page == PG_NEWS && rd.newsCount && now - newsShownAt > NEWS_SECONDS * 1000UL) {
    newsIdx = (newsIdx + 1) % rd.newsCount;
    newsShownAt = now;
  }

  // vital stats
  if (mood == M_ASLEEP) energy += dt * (100.0f / 1800.0f);               // full in ~30 min
  else energy -= dt * (100.0f / 36000.0f) * (1.2f - TRAIT_ENERGY * 0.04f); // ~10 h awake
  energy = clampf(energy, 0, 100);
  affection = clampf(affection - dt * (1.0f / 900.0f) * (0.5f + TRAIT_CUDDLY / 10.0f), 0, 100);
  annoyance = clampf(annoyance - dt * 6.0f, 0, 100);

  // healthy reminders
  if (WATER_EVERY_MIN && now >= nextWater) { nextWater += WATER_EVERY_MIN * 60000UL; if (mood != M_ASLEEP) remPush(R_WATER); }
  if (MOVE_EVERY_MIN  && now >= nextMove)  { nextMove  += MOVE_EVERY_MIN  * 60000UL; if (mood != M_ASLEEP) remPush(R_MOVE); }
  if (GRASS_EVERY_MIN && now >= nextGrass) { nextGrass += GRASS_EVERY_MIN * 60000UL; if (mood != M_ASLEEP) remPush(R_GRASS); }
  if (!rem && remCount && !touching && pomo != PO_FOCUS && !away) remStartNext();   // reminders wait for the break
  if (rem) {
    if (now - remStart > REMINDER_SECONDS * 1000UL) remFinish(false);
    return;                                   // nothing else while a reminder plays
  }
  if (act) {
    if (now - actStart > ACTS[act].ms) actFinish();
    return;                                   // busy with an activity
  }
  if (ACTIVITIES && !nextActivity) nextActivity = now + 25000;
  if (ACTIVITIES && page == PG_FACE && !msgUntil && pomo != PO_FOCUS && !away && !petHidesFace() && !petIll() && !petThinking() && now > nextActivity && !moodUntil && !touching && !cardUntil &&
      (mood == M_NEUTRAL || mood == M_BORED || mood == M_SAD) && energy > 15 && !isNight()) {
    actBegin(pickActivity());
    return;
  }

  // timed mood finished?
  if (moodUntil && now >= moodUntil) {
    moodUntil = 0;
    if (hasQueued) { hasQueued = false; setMood(queuedMood, queuedDur); }
    else { mood = M_NEUTRAL; pickIdleMood(); if (mood == M_NEUTRAL) setMood(M_NEUTRAL); }
  }
  if (!moodUntil && now - lastIdleEval > 5000) { lastIdleEval = now; pickIdleMood(); }

  // little things it does on its own
  if (!moodUntil && now > nextIdleAct && mood != M_ASLEEP && !touching) {
    nextIdleAct = now + (uint32_t)frand(7000, 18000) * (1.4f - TRAIT_ENERGY * 0.07f);
    int r = random(100);
    if (lifeIdle()) {                                          // (life.h: his projects, opinions and jokes)
    } else if (mood == M_SLEEPY || energy < 45) {
      if (soulSleepy()) {}
      else if (r < 50) { yawnUntil = now + 1800; if (random(3) == 0) mutter("*yawn*", 1500); }
    } else if (mood == M_BORED || mood == M_SAD) {
      if (r < 35) mutter(mood == M_BORED ? PICK(SAY_BORED) : PICK(SAY_SAD));
      else if (r < 55) { setMood(M_CURIOUS, 2200); }
    } else if (soulIdle()) {                                   // (soul.h: something in character)
    } else {
      if (r < TRAIT_CURIOUS * 4) { setMood(M_CURIOUS, 2600); if (random(3) == 0) mutter(PICK(SAY_CURIOUS), 1800); }
      else if (r < TRAIT_CURIOUS * 4 + 20) {      // hums a little tune
        setMood(M_HAPPY, 2000);
        for (int i = 0; i < 3; i++) spawn(P_NOTE, frand(150, 190), frand(140, 160), frand(5, 20), frand(-40, -25), frand(1.2f, 1.8f), 1);
      } else if (r < TRAIT_CURIOUS * 4 + 30 && affection > 70) {
        spawn(P_HEART, 120, 175, 0, -30, 1.6f, 6);
      }
    }
  }

  // hourly chime
  if (timeOK && now_tm.tm_min == 0 && now_tm.tm_hour != lastChimeHour) {
    lastChimeHour = now_tm.tm_hour;
    if (mood != M_ASLEEP) {
      char buf[32]; snprintf(buf, sizeof(buf), "It's %d:00!", now_tm.tm_hour);
      say(buf);
      setMood(M_EXCITED, 1600);
    }
  }

  // ambient particles per mood
  static uint32_t nextEmit = 0;
  if (now > nextEmit) {
    switch (mood) {
      case M_LOVE:   spawn(P_HEART, frand(60, 180), frand(160, 190), frand(-8, 8), frand(-45, -30), frand(1.2f, 1.8f), frand(4, 8)); nextEmit = now + 380; break;
      case M_ASLEEP: spawn(P_Z, 160, 72, 9, -12, 2.6f, 1); nextEmit = now + 1500; break;
      case M_DIZZY:  spawn(P_SWEAT, 186, 58, 0, 14, 0.9f, 1); nextEmit = now + 900; break;
      case M_GRUMPY: spawn(P_PUFF, frand(50, 190), 44, frand(-10, 10), -20, 0.9f, frand(3, 6)); nextEmit = now + 500; break;
      case M_EXCITED:spawn(P_SPARK, frand(30, 210), frand(30, 90), 0, -6, 0.6f, frand(4, 8)); nextEmit = now + 250; break;
      default: nextEmit = now + 300; break;
    }
  }
}

// ============================================================ animate ========
#include "eyes.h"
#include "moves.h"
static void tearPaint(float x, float y, float t, bool lots);
#include "express.h"

void animate(float dt) {
  uint32_t now = millis();
  movesFrame(dt);                                            // (moves.h)
  xpFrame(dt);
  FaceP tgt = PRESETS[mood];

  // yawn override
  if (now < yawnUntil && mood != M_ASLEEP) { tgt.mOpen = 0.9f; tgt.mW = 18; tgt.lidT = max(tgt.lidT, 0.65f); tgt.lidA = -2; }
  // reacting to a finger: eyes open a touch wider
  if (touching && mood != M_ASLEEP && mood != M_GRUMPY) { tgt.eh += 4; tgt.ew += 2; }

  float remE = rem ? (now - remStart) / 1000.0f : 0;
  if (rem == R_WATER) {
    tgt = PRESETS[M_HAPPY];
    if (remE > 1.0f && remE < 9.0f) { tgt.lidB = 0.55f; tgt.mOpen = 0.25f; tgt.mW = 14; tgt.blush = 0.4f; }   // sipping
    else { tgt.mOpen = 0; }
  } else if (rem == R_MOVE) {
    tgt = PRESETS[M_EXCITED]; tgt.mOpen = 0; tgt.lidT = 0.08f; tgt.lidA = 4;    // determined
  } else if (rem == R_GRASS) {
    tgt = PRESETS[M_LOVE]; tgt.lidB = 0.2f; tgt.blush = 0.5f;                  // dreamy
  }

  float actE = act ? (now - actStart) / 1000.0f : 0;
  float actLX = 0, actLY = 0; bool actLook = false;
  faceShiftX = 0; mouthShiftX = 0;
  if (act) {
    actLook = true;
    switch (act) {
      case A_MARACAS:  tgt = PRESETS[M_HAPPY]; tgt.blush = 0.6f; actLX = sinf(actE * 3) * 10; break;
      case A_WHISTLE:  tgt = PRESETS[M_NEUTRAL]; tgt.lidT = 0.3f; tgt.mOpen = 0.22f; tgt.mW = 12; mouthShiftX = 12;
                       actLX = -8 + sinf(actE * 0.8f) * 6; actLY = -9; break;
      case A_SHADES:   tgt = PRESETS[M_NEUTRAL]; tgt.ew = 44; tgt.eh = 28; tgt.er = 10;     // eyes tucked behind the shades
                       tgt.mCurve = 0.75f; tgt.mW = 22; mouthShiftX = 7; actLook = false; break;
      case A_GUM:
        tgt = PRESETS[M_NEUTRAL]; tgt.lidT = 0.22f; tgt.mW = 10; actLY = 13;
        if (actE > 4.5f && actE < 5.4f) { tgt = PRESETS[M_SURPRISED]; tgt.mOpen = 0; tgt.mW = 12; actLY = 0; }
        break;
      case A_JUGGLE: {
        tgt = PRESETS[M_EXCITED]; tgt.mOpen = 0; tgt.mCurve = 0.6f; tgt.mW = 18;
        float ph = actE * 2.6f;
        actLX = cosf(ph) * 16; actLY = -12 + sinf(ph) * 3; break;
      }
      case A_READ:     tgt = PRESETS[M_NEUTRAL]; tgt.lidT = 0.18f; tgt.mW = 12; tgt.mCurve = 0.2f;
                       actLX = -12 + fmodf(actE, 1.3f) / 1.3f * 24; actLY = 14;
                       if (actE > 4.4f && actE < 5.0f) actLX = 0; break;
      case A_DREAM:    tgt = PRESETS[M_HAPPY]; tgt.lidB = 0.22f; tgt.blush = 0.85f; tgt.mW = 18; actLX = 13; actLY = -12; break;
      case A_LOADING:
        tgt = PRESETS[M_BORED]; actLY = 13; actLX = -6 + sinf(actE * 0.7f) * 4;
        if (actE > 8.3f) { tgt = PRESETS[M_HAPPY]; actLY = 0; }
        break;
      case A_HEADPHONES: tgt = PRESETS[M_HAPPY]; tgt.lidB = 0.55f; tgt.blush = 0.3f; actLX = 0; actLY = 0; break;
      case A_UMBRELLA: tgt = PRESETS[M_HAPPY]; tgt.blush = 0.3f; actLX = sinf(actE * 1.2f) * 8; actLY = -10; break;
      case A_INVITE:   tgt = PRESETS[M_HAPPY]; tgt.blush = 0.4f; actLX = 12; actLY = 6; break;
      case A_PEEKABOO: {
        tgt = PRESETS[M_NEUTRAL]; actLX = 0;
        float e = actE, sx = 0;
        if (e < 0.8f)      { float k = e / 0.8f; sx = -200 * k * k; }
        else if (e < 2.2f) sx = -200;
        else if (e < 3.0f) { float k = (e - 2.2f) / 0.8f; sx = 200 - 80 * (1 - (1 - k) * (1 - k)); actLX = -16; tgt = PRESETS[M_CURIOUS]; }
        else if (e < 4.0f) { sx = 120; actLX = -16; tgt = PRESETS[M_CURIOUS]; }
        else if (e < 4.4f) { float k = (e - 4.0f) / 0.4f; sx = 120 + 80 * k; }
        else if (e < 5.0f) sx = 200;
        else if (e < 5.6f) { sx = 0; tgt = PRESETS[M_SURPRISED]; }
        else               { sx = 0; tgt = PRESETS[M_HAPPY]; }
        faceShiftX = sx;
        static bool popped = false;
        if (e >= 5.0f && !popped) { popped = true; for (int i = 0; i < 6; i++) spawn(P_SPARK, frand(50, 190), frand(40, 170), 0, -6, 0.7f, frand(5, 9)); }
        if (e < 1.0f) popped = false;
        break;
      }
      default: actFace2(tgt, actLX, actLY, actLook); break;
    }
  }

  // focusing: a calm, determined look
  if (pomo == PO_FOCUS && !pomoPaused && !act && !rem && (mood == M_NEUTRAL || mood == M_BORED || mood == M_SAD || mood == M_CURIOUS)) {
    tgt = PRESETS[M_NEUTRAL];
    tgt.lidT = 0.2f; tgt.lidA = 3; tgt.mCurve = 0.1f; tgt.mW = 14;
  }

  gameFaceOverride(tgt);
  petFaceOverride(tgt);
  petTrickFace(tgt);
  xpFace(tgt);                                               // (express.h)
  if (ST.look != LK_ORIGINAL && mood == M_HAPPY && !act && !rem && tgt.mOpen < 0.05f && tgt.mCurve > 0.9f) tgt.mOpen = 0.55f;   // a proper grin
  if (ST.look != LK_ORIGINAL && mood == M_DIZZY && !act && !rem) { tgt.mOpen = 0; tgt.mW = 28; tgt.mCurve = 0; }             // a wobbly line
  movesFace(tgt);

  // where to look
  if (now > nextSaccade) {
    static const float PACE_[4] = { 1.0f, 0.75f, 1.8f, 0.85f };                 // a dreamer looks about slowly
    float lively = (1.5f - TRAIT_ENERGY * 0.1f) * (1 + (PACE_[charKind()] - 1) * charW());
    nextSaccade = now + (uint32_t)(frand(900, 3400) * lively * (ST.motion ? 0.8f : 1.0f));
    float oldX = sacX;
    float rx = 16, ry = 10;
    if (mood == M_SLEEPY || mood == M_BORED) { rx = 8; ry = 4; nextSaccade += 1500; }
    if (random(10) < 3) { sacX = 0; sacY = 0; }
    else { sacX = frand(-rx, rx); sacY = frand(-ry, ry); }
    if (mood == M_SAD) sacY = frand(4, 10);
    if (mood == M_CURIOUS) { sacX = (random(2) ? 1 : -1) * frand(12, 18); sacY = -6; }
    // lively: a big glance often comes with a blink, like EMO
    if (ST.motion && fabsf(sacX - oldX) > 14 && !blinkStart && random(10) < 4) nextBlink = now;
  }
  float lx = sacX + tiltX * 45.0f, ly = sacY + tiltY * 35.0f;
  if (touching) { lx = (tX - 120) * 0.2f; ly = (tY - 110) * 0.15f; }
  if (mood == M_ASLEEP || mood == M_DIZZY) { lx = 0; ly = 0; }
  if (rem == R_WATER) { lx = 10; ly = 6; }
  if (rem == R_MOVE)  { lx = 0;  ly = -4; }
  if (rem == R_GRASS) { lx = sinf(now / 900.0f) * 12; ly = 12; }
  if (act && actLook && !touching) { lx = actLX; ly = actLY; }
  if (act == A_SHADES) { lx = 0; ly = 0; }
  petLook(lx, ly);
  xpLook(lx, ly);
  movesLook(lx, ly);
  lx = clampf(lx, -24, 24); ly = clampf(ly, -16, 16);
  if (ST.motion) {
    // head tilt: when he's curious, when he looks to the side, and now and then for no reason at all
    if (now > nextTilt) {
      nextTilt = now + (uint32_t)frand(6000, 15000);
      if (random(3) == 0 && mood != M_ASLEEP) { tiltTarget = (random(2) ? 1 : -1) * frand(4, 8); tiltUntil = now + (uint32_t)frand(1200, 2800); }
    }
    float tt = (now < tiltUntil) ? tiltTarget : 0;
    if (mood == M_CURIOUS || mood == M_LOVE) tt = (mood == M_LOVE ? -6 : 7);
    if (mood == M_ASLEEP) tt = 3;
    if (xpTilt()) tt = xpTilt();
    tt += mxLean.p;                                                           // leaning to stay level (moves.h)
    eyesMove(tgt, lx, ly, touching || (act && actLook), tt, dt);              // (eyes.h)
  } else {                                                                    // calm: everything just eases across
    const float* t = (const float*)&tgt;
    float rate = (mood == M_ASLEEP) ? 3.0f : 11.0f;
    for (int i = 0; i < FACE_N; i++) faceS[i] = { approach(((float*)&face)[i], t[i], rate, dt), 0 };
    for (int i = 0; i < FACE_N; i++) ((float*)&face)[i] = faceS[i].p;
    faceReady = true;
    lookX = approach(lookX, lx, touching ? 18.0f : 14.0f, dt);
    lookY = approach(lookY, ly, touching ? 18.0f : 14.0f, dt);
    for (int i = 0; i < 2; i++) { eyeX[i] = { lookX, 0 }; eyeY[i] = { lookY, 0 }; eyeSq[i] = { 0, 0 }; }
    headX = { lookX, 0 }; headY = { lookY, 0 }; headTilt = { 0, 0 }; tilt = 0;
  }

  { // eyebrows ease in and out with the mood
    Brow b = BROWS[mood]; if (act || rem) b.on = 0;
    xpBrow(b);
    movesBrow(b);
    brow.on = approach(brow.on, b.on, 12, dt);
    if (b.on > 0) { brow.y = approach(brow.y, b.y, 14, dt); brow.a = approach(brow.a, b.a, 14, dt); }
    else if (brow.on < 0.1f || ST.look == LK_STORY) { brow.y = approach(brow.y, 0, 10, dt); brow.a = approach(brow.a, 0, 10, dt); }
  }

  // blinking
  bool canBlink = !(rem == R_WATER) && !(mood == M_ASLEEP || mood == M_DIZZY || (mood == M_LOVE && face.blush > 0.7f));
  if (canBlink && now > nextBlink && !blinkStart) { blinkStart = now; }
  if (blinkStart) {
    if (!eyesBlink(blinkStart)) {
      blinkStart = 0;
      if (!doubleBlink && random(6) == 0) { doubleBlink = true; nextBlink = now + 120; }
      else { doubleBlink = false; nextBlink = now + (uint32_t)frand(1800, 5500); }
    }
  }

  // particles
  for (int i = 0; i < MAX_PARTICLES; i++) {
    Particle& p = parts[i];
    if (!p.on) continue;
    p.life -= dt;
    if (p.life <= 0) { p.on = false; continue; }
    p.x += p.vx * dt; p.y += p.vy * dt;
    if (p.type == P_HEART || p.type == P_NOTE) p.x += sinf((p.maxLife - p.life) * 6.0f) * 0.6f;
  }

  // backlight fade
  const uint8_t blWant = movesDark() ? 0 : blTarget;          // (face down: lights out)
  if (blNow != blWant) {
    int step = max(1, abs((int)blWant - (int)blNow) / 8);
    blNow = (blNow < blWant) ? min<int>(blWant, blNow + step) : max<int>(blWant, blNow - step);
    if (!crtOn()) setBacklight(blNow);
  }
  crtFlicker(now);
}

// ============================================================== draw =========
void drawHeart(float x, float y, float r, uint16_t col) {
  spr.fillCircle(x - r * 0.95f, y, r, col);
  spr.fillCircle(x + r * 0.95f, y, r, col);
  spr.fillTriangle(x - r * 1.9f, y + r * 0.35f, x + r * 1.9f, y + r * 0.35f, x, y + r * 2.3f, col);
}

void drawSpiral(float cx, float cy, float rot, uint16_t col) {
  float px = cx, py = cy;
  for (int i = 1; i < 46; i++) {
    float a = i * 0.42f + rot, rad = i * 0.62f;
    float x = cx + cosf(a) * rad, y = cy + sinf(a) * rad;
#if BUDDY_S3
    if (ST.look != LK_ORIGINAL) { spr.drawWideLine(px, py, x, y, 3.6f, col); px = x; py = y; continue; }
#endif
    spr.drawLine(px, py, x, y, col);
    spr.drawLine(px + 1, py, x + 1, y, col);
    spr.drawLine(px, py + 1, x, y + 1, col);
    px = x; py = y;
  }
}

void drawFace(float t) {
  uint32_t now = millis();
  float bob = sinf(t * 1.6f) * 1.5f;                         // breathing
  float wob = 0;
  if (mood == M_EXCITED) bob += -fabsf(sinf(t * 11.0f)) * 7.0f;
  if (mood == M_ASLEEP)  bob = sinf(t * 1.1f) * 3.0f;
  if (mood == M_DIZZY)   wob = sinf(t * 5.0f) * 6.0f;
  if (mood == M_HAPPY && now - moodStart < 500) bob -= sinf((now - moodStart) / 500.0f * PI) * 8.0f;
  if (rem == R_MOVE) bob = -fabsf(sinf(t * 5.5f)) * 24.0f + 6;
  if (act == A_MARACAS)    { wob = sinf(t * 6.0f) * 12; bob = -fabsf(sinf(t * 12.0f)) * 4; }
  if (act == A_WHISTLE)    wob = sinf(t * 2.0f) * 4;
  if (act == A_SHADES)     bob = sinf(t * 3.5f) * 3;
  if (act == A_JUGGLE)     bob = sinf(t * 5.2f) * 2 + 4;
  if (act == A_DREAM)      wob = sinf(t * 1.5f) * 3;
  if (act == A_HEADPHONES) bob = -fabsf(sinf(t * PI * 2.2f)) * 6 + 2;
  petBob(bob, wob, t);
  act2Bob(bob, wob, t);
  xpBob(bob, wob, t);
  if (page == PG_FACE) movesBob(bob, wob);                   // (moves.h: sliding, bouncing, falling)
  wob += faceShiftX + pageX;
  if (wx.valid && wx.temp <= COLD_C && mood != M_ASLEEP && !act && !rem) wob += sinf(t * 45.0f) * 1.2f;   // brrr

  const float R0 = (ST.look == LK_ORIGINAL ? 46 : 47.4f) * petSepScale();                        // a baby buddy has smaller, closer eyes
  float lcx = 120 - R0 + eyeX[0].p * 1.25f + wob, rcx = 120 + R0 + eyeX[1].p * 1.25f + wob;
  float ey = LOOK_EYE_Y + lookY + bob;
  float tl = ST.motion ? -tilt : 0, tr = ST.motion ? tilt : 0;  // head tilt: one eye a little higher
  faceEyeY = ey; faceLX = lcx; faceRX = rcx;
  epBegin();
  const bool old = ST.look == LK_ORIGINAL;
  const uint16_t eyeCol = old ? COL_EYE : RGB565(eyeHex());

  // cheeks first: whatever his eyes do, they stay behind them
  float lean = page == PG_FACE && ST.motion ? mxLean.p : 0;
  cheeksPaint(120 + lookX * 0.6f + faceShiftX + pageX + (page == PG_FACE ? mxX.p : 0) - lean * 1.1f, bob, lean * 1.5f);

  if (mood == M_DIZZY && !rem && !act && !movesHoldsEyes()) {
    drawSpiral(lcx, ey, t * 7.0f, eyeCol);
    drawSpiral(rcx, ey, t * 7.0f + PI, eyeCol);
  } else if (!old && mood == M_ASLEEP && face.eh < 20 && !movesHoldsEyes()) {
    shutPaint(lcx, ey); shutPaint(rcx, ey);
  } else if (mood == M_LOVE && face.blush > 0.6f && !rem && !act) {
    float beat = max(0.0f, sinf(t * 6.5f));
    float s = max(4.0f, 15 * (ST.motion ? heartS.p : 1.0f) * (1 + 0.09f * beat * beat * beat));
    if (old) { drawHeart(lcx, ey - 10 + tl, s, COL_HEART); drawHeart(rcx, ey - 10 + tr, s, COL_HEART); }
    else { heartPaint(lcx, ey - 9 + tl, s * 1.12f); heartPaint(rcx, ey - 9 + tr, s * 1.12f); }
  } else {
    if (!(xpKind(0) && xpKind(1))) eyesDraw(wob, bob);        // (eyes.h)
    for (int i = 0; i < 2; i++) { uint8_t k = xpKind(i); float x = i ? rcx : lcx, y = ey + (i ? tr : tl); if (k == 1) archPaint(x, y); else if (k == 2) shutPaint(x, y); }
  }

  if (!old && mood == M_SAD && !act && !rem) tearPaint(rcx + 8, ey + 44, t - moodStart / 1000.0f, movesTears());

  // mouth
  float my = (old ? 152 : 160) + bob + lookY * 0.3f, mx = 120 + lookX * 0.6f + wob + mouthShiftX;
  if (ST.motion) mx += lookX * 0.4f;
  mx -= lean * 1.2f;
  faceMX = mx; faceMY = my;
  if (!xpMouth(mx, my, t)) drawMouth(mx, my, t, (tr - tl) * 0.5f);
  xpExtras(lcx, rcx, ey, mx, my, t);
}

// His mouth, in the chosen style (or none at all). slope: follows the head tilt.
void drawMouth(float mx, float my, float t, float slope) {
  uint8_t st = ST.mouthStyle;
  if (!st || face.mW <= 3) return;
  float wS = (st == 2) ? 0.6f : 1.0f;                         // small
  if (face.mOpen > 0.12f) {
    float rx = max(st == 2 ? 4.0f : 6.0f, face.mW * 0.32f * wS), ry = (3 + face.mOpen * 10) * (st == 2 ? 0.7f : 1.0f);
    if (st != 4 && ST.look != LK_ORIGINAL) { mouthOpenPaint(mx, my, wS); return; }
    if (st == 4) { float g = 4; spr.fillRect(roundf((mx - rx) / g) * g, roundf((my - ry * 0.4f) / g) * g, max(g, roundf(rx * 2 / g) * g), max(g, roundf(ry * 1.6f / g) * g), COL_EYE); }
    else epEllipse(mx, my + ry * 0.3f, rx, ry, COL_EYE);
    return;
  }
  float half = face.mW / 2 * wS;
  if (st != 4) {                                               // a smooth curve with round ends
    float cv = face.mCurve * (ST.look == LK_ORIGINAL ? 1 : 1.25f), dz = mood == M_DIZZY || redness > 0.4f ? 2 : 0;
    epCurve(mx - half - 2, mx + half + 2, st == 2 ? 1.7f : 2.2f, RGB565(eyeHex()), [=](float x) {
      float u = clampf((x - mx) / half, -1.1f, 1.1f), y;
      if (st == 3) { float s = cv >= -0.15f ? 1 : -1; y = my + s * 4.5f * fabsf(sinf(u * PI)) - s * 1.5f; }    // cat: a little "w"
      else y = my + cv * 7.0f * (1.0f - u * u) - cv * 2.0f;
      return y + slope * u * 0.6f + (dz ? (ST.look == LK_ORIGINAL ? sinf(u * 9 + t * 8) * dz : sinf(u * 6.283f + t * 6) * 2.6f) : 0);
    });
    return;
  }
  float lastPX = -999, lastPY = -999;
  for (float u = -1; u <= 1.001f; u += 0.06f) {                // pixel: chunky blocks
    float y = my + face.mCurve * 7.0f * (1.0f - u * u) - face.mCurve * 2.0f + slope * u * 0.6f;
    if (mood == M_DIZZY) y += sinf(u * 9 + t * 8) * 2;
    float px = roundf((mx + u * half) / 4) * 4, py = roundf(y / 4) * 4;
    if (px != lastPX || py != lastPY) spr.fillRect(px - 2, py - 2, 4, 4, COL_EYE);
    lastPX = px; lastPY = py;
  }
}

void drawParticles(float ox) {
  for (int i = 0; i < MAX_PARTICLES; i++) {
    Particle p = parts[i];                  // copy, so the slide offset doesn't move the real one
    if (!p.on) continue;
    p.x += ox;
    float k = clampf(p.life / p.maxLife, 0, 1);
    uint8_t alpha = (uint8_t)(255 * min(1.0f, k * 2.5f));
    switch (p.type) {
      case P_HEART: drawHeart(p.x, p.y, p.size * (0.6f + 0.4f * k), tft.alphaBlend(alpha, COL_HEART, COL_BG)); break;
      case P_Z: {
        spr.setTextDatum(MC_DATUM);
        spr.setTextColor(tft.alphaBlend(alpha, COL_EYE, COL_BG));
        spr.drawString((p.maxLife - p.life) > 1.0f ? "Z" : "z", p.x, p.y, (p.maxLife - p.life) > 1.0f ? 4 : 2);
        break;
      }
      case P_NOTE: {
        uint16_t c = tft.alphaBlend(alpha, COL_GOLD, COL_BG);
        spr.fillEllipse(p.x, p.y, 4, 3, c);
        spr.drawFastVLine(p.x + 3, p.y - 12, 12, c);
        spr.drawLine(p.x + 3, p.y - 12, p.x + 8, p.y - 8, c);
        break;
      }
      case P_SPARK: {
        uint16_t c = tft.alphaBlend(alpha, COL_GOLD, COL_BG);
        int s = p.size;
        spr.drawFastHLine(p.x - s, p.y, 2 * s + 1, c);
        spr.drawFastVLine(p.x, p.y - s, 2 * s + 1, c);
        spr.drawLine(p.x - s / 2, p.y - s / 2, p.x + s / 2, p.y + s / 2, c);
        spr.drawLine(p.x - s / 2, p.y + s / 2, p.x + s / 2, p.y - s / 2, c);
        break;
      }
      case P_QUESTION:
        spr.setTextDatum(MC_DATUM);
        spr.setTextColor(tft.alphaBlend(alpha, COL_GOLD, COL_BG));
        spr.drawString("?", p.x, p.y, 4);
        break;
      case P_SWEAT: {
        uint16_t c = tft.alphaBlend(alpha, COL_SWEAT, COL_BG);
        spr.fillCircle(p.x, p.y, 5, c);
        spr.fillTriangle(p.x - 5, p.y - 1, p.x + 5, p.y - 1, p.x, p.y - 11, c);
        break;
      }
      case P_PUFF:
        spr.fillCircle(p.x, p.y, p.size * (1.6f - k * 0.6f), tft.alphaBlend((uint8_t)(alpha * 0.7f), COL_PUFF, COL_BG));
        break;
      case P_RAIN: {
        uint16_t c = tft.alphaBlend((uint8_t)(alpha * 0.8f), COL_SWEAT, COL_BG);
        spr.drawLine(p.x, p.y, p.x - 2, p.y + 7, c);
        break;
      }
    }
  }
}

void drawBubble() {
  if (!SHOW_SPEECH && !sayForced) return;
  uint32_t now = millis();
  if (now >= sayUntil || !sayText[0]) return;
  size_t shown = min(strlen(sayText), (size_t)((now - sayStart) / 35 + 1));   // typewriter
  char buf[48]; memcpy(buf, sayText, shown); buf[shown] = 0;

  uint8_t font = 2;
  int full = spr.textWidth(sayText, 2);
  if (full > 156) { font = 1; full = spr.textWidth(sayText, 1); }
  int w = min(full + 22, 176), h = 26, x = 120 - w / 2, y = lifeBig() ? 113 : 176;      // (higher up while he's making something)
  spr.fillSmoothRoundRect(x, y, w, h, 12, COL_BUBBLE, COL_BG);
  spr.fillTriangle(112, y + 1, 128, y + 1, 120, y - 7, COL_BUBBLE);
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(COL_TEXT);
  spr.drawString(buf, 120 - full / 2, y + h / 2 + 1, font);
}

void drawCard() {
  spr.fillSprite(COL_BG);
  spr.drawSmoothCircle(120, 120, 117, tft.alphaBlend(90, COL_EYE, COL_BG), COL_BG);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(COL_EYE);
  spr.drawString(buddyName, 120, 40, 4);

  bool clk = timeOK;
  if (clk) {
    char tbuf[8]; snprintf(tbuf, sizeof(tbuf), "%02d:%02d", now_tm.tm_hour, now_tm.tm_min);
    spr.setTextColor(COL_TEXT);
    spr.drawString(tbuf, 120, 92, 7);
    static const char* DAYS[] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
    static const char* MONTHS[] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
    char dbuf[24]; snprintf(dbuf, sizeof(dbuf), "%s %d %s", DAYS[now_tm.tm_wday], now_tm.tm_mday, MONTHS[now_tm.tm_mon]);
    spr.setTextColor(COL_DIM);
    spr.drawString(dbuf, 120, 128, 2);
  } else {
    spr.setTextColor(COL_DIM);
    spr.drawString("No clock yet", 120, 84, 2);
    spr.drawString("(add Wi-Fi in the code)", 120, 102, 2);
  }

  char mbuf[32]; snprintf(mbuf, sizeof(mbuf), "Feeling %s", MOOD_NAMES[mood]);
  spr.setTextColor(COL_TEXT);
  spr.drawString(mbuf, 120, clk ? 152 : 132, 2);

  // affection hearts
  int filled = (int)roundf(affection / 20.0f);
  for (int i = 0; i < 5; i++) {
    float x = 120 + (i - 2) * 24, y = clk ? 172 : 156;
    if (i < filled) drawHeart(x, y, 5, COL_HEART);
    else drawHeart(x, y, 5, tft.alphaBlend(60, COL_HEART, COL_BG));
  }

  char sbuf[40];
  if (clk && firstSeen) {
    time_t nowE = time(nullptr);
    uint32_t days = (nowE > (time_t)firstSeen) ? (nowE - firstSeen) / 86400 + 1 : 1;
    snprintf(sbuf, sizeof(sbuf), "Day %lu together - %lu pets", (unsigned long)days, (unsigned long)petsTotal);
  } else {
    snprintf(sbuf, sizeof(sbuf), "%lu pets so far", (unsigned long)petsTotal);
  }
  spr.setTextColor(COL_DIM);
  spr.drawString(sbuf, 120, clk ? 198 : 184, 1);
  if (gamesPlayed) {
    char gb[28]; snprintf(gb, sizeof(gb), "%lu games played", (unsigned long)gamesPlayed);
    spr.drawString(gb, 120, clk ? 211 : 197, 1);
  }
}

// ---------------------------------------------------------------- activities --
void drawMaraca(float x, float y, float ang, uint16_t c) {
  uint16_t wood = RGB565(0xB07A45);
  float hx = x + sinf(ang) * 20, hy = y + cosf(ang) * 20;
  spr.drawLine(x, y, hx, hy, wood); spr.drawLine(x + 1, y, hx + 1, hy, wood); spr.drawLine(x - 1, y, hx - 1, hy, wood);
  spr.fillEllipse(x, y, 10, 12, c);
  spr.drawFastHLine(x - 9, y - 2, 18, COL_GOLD);
  spr.drawFastHLine(x - 8, y + 3, 16, COL_TEXT);
  spr.fillCircle(x - 3, y - 6, 2, COL_TEXT);
}

void drawActivity(float t) {
  if (!act) return;
  uint32_t now = millis();
  float e = (now - actStart) / 1000.0f;
  static uint32_t nextFx = 0;
  bool fx = now > nextFx;

  switch (act) {
    case A_MARACAS: {
      float sh = sinf(t * 14.0f);
      float sway = sinf(t * 6.0f) * 6;
      drawMaraca(38 + sway, 126 + sh * 7, 0.45f + sh * 0.35f, RGB565(0xFF8A3D));
      drawMaraca(202 + sway, 126 - sh * 7, -0.45f - sh * 0.35f, RGB565(0x46D18A));
      if (fx) { nextFx = now + 420; bool l = random(2);
        spawn(P_NOTE, l ? 50 : 180, 100, l ? -12 : 12, -38, 1.3f, 1);
        if (random(3) == 0) spawn(P_SPARK, frand(40, 200), frand(30, 70), 0, -5, 0.5f, frand(3, 6)); }
      break;
    }
    case A_WHISTLE:
      if (fx && e > 0.6f) { nextFx = now + 650; spawn(P_NOTE, faceMX + 10, faceMY - 4, frand(18, 30), frand(-34, -24), 1.8f, 1); }
      break;
    case A_SHADES: {
      // pixel "deal with it" shades: '#' = black, '*' = white shine, '.' = see-through
      static const char* SHADES[7] = {
        "########################################..",
        "###*##############*##########...........#.",
        "####*########..####*########.............#",
        ".##*#*######....##*#*######..............#",
        "..##*#*####......##*#*####................",
        "...##*#*##........##*#*##.................",
        "....#####..........#####..................",
      };
      const int S = 6;                                     // screen pixels per shades pixel
      float k;                                             // 0 = above the screen, 1 = on his face
      if (e < 1.6f) k = e / 1.6f;                          // slow, dramatic descent
      else if (e > 7.3f) k = 1 - (e - 7.3f) / 0.7f;
      else k = 1;
      int ox = (int)(faceLX - 6.5f * S);
      int oy = (int)(faceEyeY - 3.5f * S - (1 - k) * 140);
      for (int pass = 0; pass < 3; pass++) {
        for (int r = 0; r < 7; r++) for (int c = 0; SHADES[r][c]; c++) {
          char ch = SHADES[r][c];
          if (ch == '.') continue;
          int x = ox + c * S, y = oy + r * S;
          if (pass == 0)      spr.fillRect(x - 2, y - 2, S + 4, S + 4, COL_EYE);      // outline
          else if (pass == 1) spr.fillRect(x, y, S, S, TFT_BLACK);
          else if (ch == '*') spr.fillRect(x, y, S, S, TFT_WHITE);
        }
      }
      static bool ting = false;
      if (e < 1) ting = false;
      if (e > 1.7f && !ting) { ting = true; spawn(P_SPARK, ox + 21 * S, oy - 4, 0, 0, 0.7f, 10); }
      break;
    }
    case A_GUM: {
      static bool popped = false;
      if (e < 1) popped = false;
      if (e < 4.5f) {
        float g = e / 4.5f;
        float r = 4 + powf(g, 1.3f) * 30 + sinf(t * 8) * 1.2f;
        float cx = faceMX, cy = faceMY + 4 + r * 0.72f;
        spr.fillCircle(cx, cy, r, RGB565(0xFF7EC8));
        spr.fillCircle(cx - r * 0.38f, cy - r * 0.38f, max(2.0f, r * 0.17f), RGB565(0xFFD1EC));
      } else if (!popped) {
        popped = true;
        for (int i = 0; i < 7; i++) { float a = i * 0.9f; spawn(P_PUFF, faceMX + cosf(a) * 20, faceMY + 30 + sinf(a) * 20, cosf(a) * 40, sinf(a) * 40, 0.6f, 5); }
        spawn(P_SPARK, faceMX, faceMY + 30, 0, 0, 0.4f, 12);
      }
      break;
    }
    case A_JUGGLE: {
      const uint16_t cols[3] = { RGB565(0xFF5252), RGB565(0xFFD34D), RGB565(0x4DA6FF) };
      for (int i = 0; i < 3; i++) {
        float ph = t * 2.6f + i * 2.094f;
        float x = 120 + cosf(ph) * 64, y = 46 - sinf(ph) * 22;
        spr.fillCircle(x, y, 8, cols[i]);
        spr.fillCircle(x - 3, y - 3, 2, COL_TEXT);
      }
      break;
    }
    case A_READ: {
      uint16_t cover = RGB565(0x8B5A2B), page = RGB565(0xF5E9D0), ink = RGB565(0xB8A98C);
      float by = 180;
      spr.fillTriangle(74, by - 2, 166, by - 2, 74, by + 34, cover);
      spr.fillTriangle(166, by - 2, 166, by + 34, 74, by + 34, cover);
      spr.fillTriangle(78, by, 119, by + 5, 78, by + 30, page);
      spr.fillTriangle(119, by + 5, 119, by + 34, 78, by + 30, page);
      spr.fillTriangle(121, by + 5, 162, by, 162, by + 30, page);
      spr.fillTriangle(121, by + 5, 162, by + 30, 121, by + 34, page);
      for (int l = 0; l < 4; l++) {
        spr.drawLine(83, by + 7 + l * 6, 114, by + 11 + l * 6, ink);
        spr.drawLine(126, by + 11 + l * 6, 157, by + 7 + l * 6, ink);
      }
      if (e > 4.4f && e < 5.0f) {                                                     // page flip
        float k = (e - 4.4f) / 0.6f;
        float px = 120 + cosf(k * PI) * 41, py = by - 4 - sinf(k * PI) * 8;
        spr.fillTriangle(120, by + 5, px, py, px, by + 26, page);
        spr.fillTriangle(120, by + 5, 120, by + 34, px, by + 26, page);
        spr.drawLine(120, by + 5, px, py, ink);
      }
      spr.drawFastVLine(120, by + 4, 31, cover);
      break;
    }
    case A_DREAM: {
      float k = clampf(e / 0.6f, 0, 1);
      if (e > 7.4f) k = clampf((8.0f - e) / 0.6f, 0, 1);
      uint16_t cloud = RGB565(0xDCE8EE);
      spr.fillCircle(176, 74, 3 * k, cloud);
      spr.fillCircle(166, 60, 5 * k, cloud);
      spr.fillCircle(132, 32, 13 * k, cloud);
      spr.fillCircle(150, 24, 16 * k, cloud);
      spr.fillCircle(168, 32, 13 * k, cloud);
      spr.fillCircle(150, 40, 13 * k, cloud);
      if (k > 0.9f) {
        if (e < 4.0f) drawHeart(150, 28, 6 + sinf(t * 6) * 0.8f, COL_HEART);
        else {
          float s = 7 + sinf(t * 8) * 1.5f;
          spr.fillTriangle(150, 22 - s, 150 - s * 0.6f, 32, 150 + s * 0.6f, 32, COL_GOLD);
          spr.fillTriangle(150 - s, 26, 150 + s, 26, 150, 34, COL_GOLD);
        }
      }
      break;
    }
    case A_LOADING: {
      float p;
      if (e < 2.0f) p = e / 2.0f * 0.6f;
      else if (e < 4.0f) p = 0.6f;
      else if (e < 7.0f) p = 0.6f + (e - 4.0f) / 3.0f * 0.39f;
      else if (e < 8.3f) p = 0.99f;
      else p = 1.0f;
      int x = 64, y = 184, w = 112, h = 14;
      spr.fillSmoothRoundRect(x, y, w, h, 7, RGB565(0x2A3640), COL_BG);
      int fw = max(8, (int)((w - 4) * p));
      spr.fillSmoothRoundRect(x + 2, y + 2, fw, h - 4, 5, (p >= 1) ? RGB565(0x46D18A) : COL_EYE, RGB565(0x2A3640));
      static bool sighed = false, done = false;
      if (e < 1) { sighed = false; done = false; }
      if (e > 5.0f && !sighed) { sighed = true; spawn(P_PUFF, faceMX + 18, faceMY, 20, -8, 1.0f, 5); }
      if (e > 8.3f && !done) { done = true; for (int i = 0; i < 4; i++) spawn(P_SPARK, frand(60, 180), frand(160, 200), 0, -10, 0.6f, frand(4, 8)); }
      break;
    }
    case A_INVITE: {                                     // he holds up a ball: "wanna play?"
      static bool asked = false;
      if (e < 0.3f) asked = false;
      if (!asked && e > 0.6f) { asked = true; say("Wanna play?"); spawn(P_QUESTION, 170, 46, 0, -6, 2.2f, 1); }
      float by = 176 - fabsf(sinf(t * 4.0f)) * 34;
      spr.fillCircle(186, by, 10, COL_TOMATO);
      spr.fillRect(176, by - 2, 21, 4, COL_TEXT);
      break;
    }
    case A_UMBRELLA: {
      float k = (e < 0.8f) ? e / 0.8f : (e > 6.2f ? clampf((7.0f - e) / 0.8f, 0, 1) : 1.0f);   // opens, closes
      float cx = 120 + faceShiftX, cy = 44, R = 72 * (0.35f + 0.65f * k);
      uint16_t c1 = RGB565(0x4DA6FF), c2 = RGB565(0xDCE8EE), pole = RGB565(0x5B5F73);
      const int N = 24;
      for (int i = 0; i < N; i++) {                                   // striped canopy (top half-disc)
        float a0 = PI + PI * i / N, a1 = PI + PI * (i + 1) / N;
        spr.fillTriangle(cx, cy, cx + cosf(a0) * R, cy + sinf(a0) * R, cx + cosf(a1) * R, cy + sinf(a1) * R, ((i / 4) & 1) ? c2 : c1);
      }
      for (float y = cy; y < 122; y += 2) spr.fillCircle(cx, y, 2, pole);                       // shaft
      for (int i = 0; i <= 8; i++) { float a = i * PI / 8; spr.fillCircle(cx - 7 + cosf(a) * 7, 122 + sinf(a) * 7, 2, pole); }  // hook
      if (fx) { nextFx = now + 160; float sx = random(2) ? frand(8, 40) : frand(200, 232); spawn(P_RAIN, sx, frand(20, 60), 0, 170, 1.2f, 1); }
      break;
    }
    case A_HEADPHONES: {
      uint16_t band = RGB565(0x5B5F73), cup = RGB565(0x9B5CFF);
      spr.drawSmoothArc(120, 122, 117, 109, 100, 260, band, COL_BG, true);
      spr.fillSmoothRoundRect(2, 92, 24, 50, 10, cup, COL_BG);
      spr.fillSmoothRoundRect(214, 92, 24, 50, 10, cup, COL_BG);
      if (fx) { nextFx = now + 600; bool l = random(2); spawn(P_NOTE, l ? 34 : 196, 96, l ? 10 : -10, -36, 1.4f, 1); }
      break;
    }
    default: drawAct2(t, fx, nextFx); break;
  }
}

void drawReminderText(const char* txt) {
  int w = spr.textWidth(txt, 2) + 24;
  spr.fillSmoothRoundRect(120 - w / 2, 22, w, 24, 12, COL_BUBBLE, COL_BG);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(COL_TEXT);
  spr.drawString(txt, 120, 35, 2);
}

void drawReminder(float t) {
  if (!rem) return;
  float e = (millis() - remStart) / 1000.0f;

  if (rem == R_WATER) {
    // glass slides in, water goes down while he sips through the straw
    float slide = clampf(1.0f - e, 0, 1) * 80;
    float gx = 160 + slide, gy = 134, gw = 30, gh = 48;
    float level = (e < 1.0f) ? 1.0f : (e < 9.0f ? 1.0f - (e - 1.0f) / 8.0f * 0.92f : 0.08f);
    uint16_t glass = RGB565(0xBFE9FF), water = RGB565(0x2E9BFF);
    float wh = (gh - 4) * level;
    spr.fillRect(gx + 2, gy + gh - 2 - wh, gw - 4, wh, water);
    for (int i = 0; i < 3 && e > 1.0f && e < 9.0f; i++) {        // bubbles
      float by = gy + gh - 6 - fmodf(t * 30 + i * 13, max(4.0f, wh - 4));
      spr.drawCircle(gx + 8 + i * 7, by, 2, glass);
    }
    spr.drawRect(gx, gy, gw, gh, glass);
    spr.drawRect(gx + 1, gy, gw - 2, gh - 1, glass);
    if (slide < 1) {                                              // straw to his mouth
      uint16_t straw = RGB565(0xFF6B6B);
      float mx = 120 + lookX * 0.6f + 6, my = 152 + lookY * 0.3f;
      spr.drawLine(mx, my, gx + 10, gy - 14, straw); spr.drawLine(mx, my + 1, gx + 10, gy - 13, straw);
      spr.drawLine(gx + 10, gy - 14, gx + 14, gy + gh - 8, straw); spr.drawLine(gx + 11, gy - 14, gx + 15, gy + gh - 8, straw);
    }
    if (e > 9.0f && e < 9.1f) for (int i = 0; i < 4; i++) spawn(P_SPARK, frand(50, 190), frand(50, 90), 0, -8, 0.8f, frand(4, 8));
    drawReminderText("Drink some water!");
  }
  else if (rem == R_MOVE) {
    // motion lines + sweat while he jumps
    float up = fabsf(sinf(t * 5.5f));
    uint16_t c = tft.alphaBlend(160, COL_EYE, COL_BG);
    for (int i = 0; i < 3; i++) {
      float y = 70 + i * 22 + (1 - up) * 10;
      spr.drawFastHLine(18 + i * 4, y, 16, c);
      spr.drawFastHLine(206 - i * 4, y, 16, c);
    }
    static uint32_t nextDrop = 0;
    if (millis() > nextDrop) { nextDrop = millis() + 1400; spawn(P_SWEAT, 186, 62, 6, 18, 0.9f, 1); }
    drawReminderText("Time to move!");
  }
  else if (rem == R_GRASS) {
    // a little meadow growing along the bottom
    float grow = clampf(e / 1.5f, 0, 1);
    uint16_t g1 = RGB565(0x3FBF4A), g2 = RGB565(0x2E8F38);
    for (int i = 0; i < 34; i++) {
      float x = 22 + i * 6 + ((i * 37) % 5);
      float h = (16 + ((i * 53) % 17)) * grow;
      float sway = sinf(t * 2.2f + i * 0.6f) * 4 * grow;
      uint16_t c = (i & 1) ? g1 : g2;
      spr.drawLine(x, 232, x + sway, 232 - h - 14, c);
      spr.drawLine(x + 1, 232, x + 1 + sway, 232 - h - 14, c);
    }
    if (grow >= 1) {
      float fs[3][2] = { { 70, 196 }, { 128, 192 }, { 176, 199 } };
      uint16_t pc[3] = { RGB565(0xFFFFFF), RGB565(0xFFD34D), RGB565(0xFF8FB8) };
      for (int i = 0; i < 3; i++) {
        float fx = fs[i][0] + sinf(t * 2.2f + i) * 3, fy = fs[i][1];
        for (int k = 0; k < 5; k++) { float a = k * 1.2566f + t * 0.5f; spr.fillCircle(fx + cosf(a) * 4, fy + sinf(a) * 4, 3, pc[i]); }
        spr.fillCircle(fx, fy, 2, COL_GOLD);
      }
    }
    drawReminderText("Go touch grass!");
  }
}

// ============================================================ weather page ===
const char* wxText(int c) {
  if (c == 0) return "Clear";
  if (c == 1) return "Mostly clear";
  if (c == 2) return "Partly cloudy";
  if (c == 3) return "Cloudy";
  if (c == 45 || c == 48) return "Fog";
  if (c >= 51 && c <= 57) return "Drizzle";
  if (c == 61 || c == 66) return "Light rain";
  if (c == 63) return "Rain";
  if (c == 65 || c == 67) return "Heavy rain";
  if (c >= 71 && c <= 77) return "Snow";
  if (c >= 80 && c <= 82) return "Showers";
  if (c == 85 || c == 86) return "Snow showers";
  if (c >= 95) return "Thunderstorm";
  return "--";
}

void drawSun(float cx, float cy, float s) {
  spr.fillCircle(cx, cy, 11 * s, COL_GOLD);
  for (int i = 0; i < 8; i++) {
    float a = i * PI / 4, c = cosf(a), si = sinf(a);
    spr.drawLine(cx + c * 15 * s, cy + si * 15 * s, cx + c * 20 * s, cy + si * 20 * s, COL_GOLD);
    spr.drawLine(cx + c * 15 * s + 1, cy + si * 15 * s, cx + c * 20 * s + 1, cy + si * 20 * s, COL_GOLD);
  }
}

void drawMoon(float cx, float cy, float s) {
  spr.fillCircle(cx, cy, 11 * s, RGB565(0xE8E4C9));
  spr.fillCircle(cx + 6 * s, cy - 4 * s, 9 * s, COL_BG);
}

void drawCloud(float cx, float cy, float s, uint16_t col) {
  spr.fillCircle(cx - 12 * s, cy + 3 * s, 9 * s, col);
  spr.fillCircle(cx + 1 * s, cy - 4 * s, 13 * s, col);
  spr.fillCircle(cx + 13 * s, cy + 4 * s, 8 * s, col);
  spr.fillRect(cx - 12 * s, cy + 2 * s, 25 * s, 10 * s, col);
}

void drawWxIcon(int c, bool day, float cx, float cy, float s) {
  uint16_t light = RGB565(0xDCE8EE), grey = RGB565(0x9AA7B0), dark = RGB565(0x6B7780), blue = RGB565(0x2E9BFF);
  if (c <= 1) { if (day) drawSun(cx, cy, s); else drawMoon(cx, cy, s); return; }
  if (c == 2) {
    if (day) drawSun(cx - 8 * s, cy - 8 * s, s * 0.8f); else drawMoon(cx - 8 * s, cy - 8 * s, s * 0.8f);
    drawCloud(cx + 4 * s, cy + 4 * s, s * 0.85f, light);
    return;
  }
  if (c == 3) { drawCloud(cx, cy, s, grey); return; }
  if (c == 45 || c == 48) {
    for (int i = 0; i < 4; i++) {
      float x = cx - 16 * s + (i & 1) * 4 * s, y = cy - 9 * s + i * 6 * s;
      spr.drawFastHLine(x, y, 28 * s, grey); spr.drawFastHLine(x, y + 1, 28 * s, grey);
    }
    return;
  }
  bool storm = c >= 95, snow = (c >= 71 && c <= 77) || c == 85 || c == 86;
  drawCloud(cx, cy - 4 * s, s, storm ? dark : grey);
  if (storm) {
    spr.fillTriangle(cx + 3 * s, cy + 6 * s, cx - 6 * s, cy + 18 * s, cx + 1 * s, cy + 18 * s, COL_GOLD);
    spr.fillTriangle(cx - 1 * s, cy + 15 * s, cx + 6 * s, cy + 15 * s, cx - 4 * s, cy + 28 * s, COL_GOLD);
  } else if (snow) {
    for (int i = 0; i < 3; i++) spr.fillCircle(cx - 10 * s + i * 10 * s, cy + 14 * s + (i & 1) * 5 * s, max(1.0f, 2.2f * s), COL_TEXT);
  } else {
    for (int i = 0; i < 3; i++) {
      float x = cx - 10 * s + i * 10 * s;
      spr.drawLine(x, cy + 11 * s, x - 4 * s, cy + 21 * s, blue);
      spr.drawLine(x + 1, cy + 11 * s, x - 3 * s + 1, cy + 21 * s, blue);
    }
  }
}

void drawPageDots(float ox, Page active) {
  int n = 0, idx = 0;
  for (int p = 0; p < PG_COUNT; p++) if (pageEnabled((Page)p)) { if (p == active) idx = n; n++; }
  float x0 = 120 - (n - 1) * 6 + ox;
  for (int i = 0; i < n; i++) {
    float x = x0 + i * 12;
    if (i == idx) spr.fillCircle(x, 230, 3, COL_EYE);
    else spr.fillCircle(x, 230, 2, COL_DIM);
  }
}

void drawWeatherPage(float ox, float t) {
  float X = 120 + ox;
  spr.setTextDatum(MC_DATUM);

  if (!WEATHER_ON || !wifiWanted) {
    spr.setTextColor(COL_TEXT); spr.drawString("Weather needs Wi-Fi", X, 108, 2);
    spr.setTextColor(COL_DIM);  spr.drawString("(add it in the code)", X, 128, 2);
    drawPageDots(ox, PG_WEATHER);
    return;
  }
  if (!wx.valid) {
    drawWxIcon(2, true, X, 92, 1.2f);
    char b[32]; int n = ((int)(t * 3)) % 4;
    snprintf(b, sizeof(b), "Checking the sky%.*s", n, "...");
    spr.setTextColor(COL_DIM); spr.drawString(b, X, 140, 2);
    drawPageDots(ox, PG_WEATHER);
    return;
  }

  // place (and whether the data is old or being refreshed)
  char head[40];
  bool refreshing = wxRefreshAt && millis() - wxRefreshAt < 10000;
  bool stale = millis() - wx.fetchedAt > WEATHER_EVERY_MIN * 60000UL * 3 + 60000UL;
  if (refreshing) snprintf(head, sizeof(head), "Updating...");
  else snprintf(head, sizeof(head), stale ? "%s (old)" : "%s", WEATHER_PLACE);
  spr.setTextColor(COL_DIM);
  spr.drawString(head, X, 32, 2);

  // now: big icon + temperature
  drawWxIcon(wx.code, wx.day, 76 + ox, 82, 1.35f);
  char tb[8]; snprintf(tb, sizeof(tb), "%d", (int)lroundf(wx.temp));
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(COL_TEXT);
  int tw = spr.drawString(tb, 124 + ox, 84, 7);
  spr.drawCircle(124 + ox + tw + 7, 64, 4, COL_TEXT);
  spr.drawCircle(124 + ox + tw + 7, 64, 3, COL_TEXT);

  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(COL_EYE);
  spr.drawString(wxText(wx.code), X, 128, 2);

  char l2[40];
  snprintf(l2, sizeof(l2), "H %d  L %d   Rain %d%%", (int)lroundf(wx.dMax[0]), (int)lroundf(wx.dMin[0]), wx.dRain[0]);
  spr.setTextColor(COL_TEXT);
  spr.drawString(l2, X, 147, 2);

  char l3[48];
  snprintf(l3, sizeof(l3), "Feels %d  UV %d  Wind %d km/h", (int)lroundf(wx.feels), (int)lroundf(wx.uv), (int)lroundf(wx.wind));
  spr.setTextColor(COL_DIM);
  spr.drawString(l3, X, 164, 1);

  // next three days
  static const char* DAYS[] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
  for (int i = 1; i <= 3; i++) {
    float cx = X + (i - 2) * 40;
    spr.setTextColor(COL_DIM);
    spr.drawString(DAYS[wx.dWday[i] % 7], cx, 182, 1);
    drawWxIcon(wx.dCode[i], true, cx, 199, 0.5f);
    char b[12]; snprintf(b, sizeof(b), "%d/%d", (int)lroundf(wx.dMax[i]), (int)lroundf(wx.dMin[i]));
    spr.setTextColor(COL_TEXT);
    spr.drawString(b, cx, 217, 1);
  }
  drawPageDots(ox, PG_WEATHER);
}

// ====================================================== music / news / msg ====
void drawEnvelope(float cx, float cy, float s) {
  float w = 40 * s, h = 26 * s, x0 = cx - w / 2, y0 = cy - h / 2;
  spr.fillRect(x0, y0, w, h, COL_GOLD);
  spr.drawLine(x0, y0, cx, cy + 3 * s, COL_BG);      spr.drawLine(x0 + w - 1, y0, cx, cy + 3 * s, COL_BG);
  spr.drawLine(x0, y0 + 1, cx, cy + 4 * s, COL_BG);  spr.drawLine(x0 + w - 1, y0 + 1, cx, cy + 4 * s, COL_BG);
}

void drawNoteIcon(float cx, float cy, uint16_t c) {
  spr.fillEllipse(cx - 12, cy + 14, 8, 6, c);
  spr.fillEllipse(cx + 12, cy + 8, 8, 6, c);
  spr.fillRect(cx - 6, cy - 16, 3, 30, c);
  spr.fillRect(cx + 18, cy - 22, 3, 30, c);
  spr.fillTriangle(cx - 6, cy - 16, cx + 21, cy - 22, cx + 21, cy - 14, c);
  spr.fillTriangle(cx - 6, cy - 16, cx - 6, cy - 9, cx + 21, cy - 14, c);
}

// "can't find the relay" message, shared by the music and news pages
void drawRelayStatus(float X) {
  spr.setTextDatum(MC_DATUM);
  if (!relayIP[0]) {
    spr.setTextColor(COL_TEXT); spr.drawString("Looking for your PC...", X, 108, 2);
    spr.setTextColor(COL_DIM);  spr.drawString("Is the relay running?", X, 128, 2);
  } else {
    char b[48]; snprintf(b, sizeof(b), "%s:%u", relayIP, relayPort);
    spr.setTextColor(COL_TEXT); spr.drawString("Can't reach the relay", X, 108, 2);
    spr.setTextColor(COL_DIM);  spr.drawString(b, X, 128, 2);
  }
}

void drawRing(float X, float f, uint16_t col, int r, int ir) {   // clockwise from 12 o'clock
  uint32_t end = 180 + (uint32_t)(360 * clampf(f, 0, 1));
  if (end < 182) return;
  if (end <= 360) spr.drawSmoothArc(X, 120, r, ir, 180, end, col, COL_BG, true);
  else {
    spr.drawSmoothArc(X, 120, r, ir, 180, 360, col, COL_BG, false);
    if (end - 360 >= 1) spr.drawSmoothArc(X, 120, r, ir, 0, end - 360, col, COL_BG, true);
  }
}

void drawArcProgress(float X, float f, uint16_t col) { drawRing(X, f, col, 118, 113); }

void drawMusicPage(float ox, float t) {
  float X = 120 + ox;
  spr.setTextDatum(MC_DATUM);
  if (!rd.ok) { drawRelayStatus(X); drawPageDots(ox, PG_MUSIC); return; }
  if (!rd.spLinked) {
    drawNoteIcon(X, 70, COL_DIM);
    spr.setTextColor(COL_TEXT); spr.drawString("Spotify isn't linked", X, 124, 2);
    spr.setTextColor(COL_DIM);  spr.drawString("Link it on the relay page", X, 144, 2);
    spr.drawString("on your PC", X, 160, 2);
    drawPageDots(ox, PG_MUSIC);
    return;
  }
  spr.drawSmoothArc(X, 120, 118, 113, 0, 360, RGB565(0x1E2A33), COL_BG, false);   // ring track
  if (!rd.spActive) {
    drawNoteIcon(X, 74, COL_DIM);
    spr.setTextColor(COL_TEXT); spr.drawString("Nothing playing", X, 126, 2);
    spr.setTextColor(COL_DIM);  spr.drawString("Start Spotify on any device", X, 146, 1);
    drawPageDots(ox, PG_MUSIC);
    return;
  }

  uint32_t prog = rd.spProg;
  if (rd.spPlaying) prog += millis() - rd.gotAt;
  if (rd.spDur && prog > rd.spDur) prog = rd.spDur;
  if (rd.spDur) drawArcProgress(X, prog / (float)rd.spDur, COL_EYE);

  // title (2 lines) and artist (1 line); wrapped once per song
  static char lastKey[112] = "";
  static char tl[2][44], al[1][44];
  static int tn = 0;
  char key[112]; snprintf(key, sizeof(key), "%s|%s", rd.spTitle, rd.spArtist);
  if (strcmp(key, lastKey) != 0) {
    strlcpy(lastKey, key, sizeof(lastKey));
    tn = wrapText(rd.spTitle, 2, 168, tl, 2);
    if (!wrapText(rd.spArtist, 2, 168, al, 1)) al[0][0] = 0;
  }
  spr.setTextColor(COL_TEXT);
  if (tn <= 1) spr.drawString(tn ? tl[0] : "", X, 76, 2);
  else { spr.drawString(tl[0], X, 66, 2); spr.drawString(tl[1], X, 85, 2); }
  spr.setTextColor(COL_EYE);
  spr.drawString(al[0], X, 107, 2);
  char tb[24];
  snprintf(tb, sizeof(tb), "%u:%02u / %u:%02u", (unsigned)(prog / 60000), (unsigned)(prog / 1000 % 60),
           (unsigned)(rd.spDur / 60000), (unsigned)(rd.spDur / 1000 % 60));
  spr.setTextColor(COL_DIM);
  spr.drawString(tb, X, 127, 1);

  // buttons: back, play/pause, skip
  const float by = 170;
  bool flash = millis() - btnFlashAt < 180;
  if (flash) spr.fillCircle(X + (btnFlash - 2) * 52, by, btnFlash == 2 ? 30 : 20, RGB565(0x1E2A33));
  spr.fillCircle(X, by, 24, COL_EYE);
  if (rd.spPlaying) { spr.fillRect(X - 8, by - 10, 6, 20, COL_BG); spr.fillRect(X + 2, by - 10, 6, 20, COL_BG); }
  else spr.fillTriangle(X - 6, by - 12, X - 6, by + 12, X + 11, by, COL_BG);
  float px = X - 52, nx = X + 52;
  spr.fillTriangle(px + 7, by - 10, px + 7, by + 10, px - 6, by, COL_TEXT);
  spr.fillRect(px - 10, by - 10, 3, 20, COL_TEXT);
  spr.fillTriangle(nx - 7, by - 10, nx - 7, by + 10, nx + 6, by, COL_TEXT);
  spr.fillRect(nx + 8, by - 10, 3, 20, COL_TEXT);
  drawPageDots(ox, PG_MUSIC);
}

void drawQrCard(float ox, float t) {
  float X = 120 + ox;
  spr.setTextDatum(MC_DATUM);
  if (!qrReady) {
    char b[24]; int n = ((int)(t * 3)) % 4;
    snprintf(b, sizeof(b), "Making the link%.*s", n, "...");
    spr.setTextColor(COL_DIM); spr.drawString(b, X, 116, 2);
    return;
  }
  if (!qrN) {
    spr.setTextColor(COL_TEXT); spr.drawString("No link for this one", X, 104, 2);
    spr.setTextColor(COL_DIM);
    spr.drawString("the news feed didn't give one", X, 124, 1);
    spr.drawString("tap to go back", X, 144, 1);
    return;
  }
  int px = 165 / (qrN + 4);                                    // module size; 2-module quiet zone each side
  int side = px * (qrN + 4);
  int x0 = (int)X - side / 2, y0 = 112 - side / 2;
  spr.fillRect(x0, y0, side, side, TFT_WHITE);
  for (int r = 0; r < qrN; r++)
    for (int c = 0; c < qrN; c++) {
      int k = r * qrN + c;
      if (qrBits[k >> 3] & (0x80 >> (k & 7))) spr.fillRect(x0 + (c + 2) * px, y0 + (r + 2) * px, px, px, TFT_BLACK);
    }
  char b[44];
  if (qrSite[0]) snprintf(b, sizeof(b), qrHome ? "%s (home page)" : "Scan: story on %s", qrSite);
  else strlcpy(b, "Scan with your camera", sizeof(b));
  spr.setTextColor(COL_TEXT); spr.drawString(b, X, y0 + side + 10, 1);
  spr.setTextColor(COL_DIM);  spr.drawString("tap to close", X, y0 + side + 22, 1);
}

void drawNewsPage(float ox, float t) {
  float X = 120 + ox;
  spr.setTextDatum(MC_DATUM);
  if (qrShow) { drawQrCard(ox, t); return; }
  if (!rd.newsCount) {
    spr.setTextColor(COL_DIM); spr.drawString(WiFi.status() == WL_CONNECTED ? newsStatus : "Waiting for Wi-Fi...", X, 118, 2);
    if (WiFi.status() == WL_CONNECTED && !strncmp(newsStatus, "Can't", 5)) spr.drawString(netWhy, X, 138, 1);   // why
    drawPageDots(ox, PG_NEWS);
    return;
  }
  int i = newsIdx % rd.newsCount;
  static int lastI = -1;
  static uint16_t lastNv = 0;
  static char nl[6][44];
  static int nn = 0;
  if (i != lastI || rd.nv != lastNv) { lastI = i; lastNv = rd.nv; nn = wrapText(rd.news[i], 2, 192, nl, 6); }

  spr.setTextColor(COL_GOLD);
  spr.drawString(rd.newsSrc[i], X, 44, 2);
  spr.setTextColor(COL_TEXT);
  float y0 = 120 - (nn - 1) * 19 / 2.0f;
  for (int k = 0; k < nn; k++) spr.drawString(nl[k], X, y0 + k * 19, 2);
  char c[32]; snprintf(c, sizeof(c), "%d/%d - hold for story", i + 1, rd.newsCount);
  spr.setTextColor(COL_DIM);
  spr.drawString(c, X, 198, 1);
  // a thin bar that fills until the next headline
  float f = clampf((millis() - newsShownAt) / (NEWS_SECONDS * 1000.0f), 0, 1);
  spr.drawFastHLine(X - 30, 210, 60, RGB565(0x1E2A33));
  spr.drawFastHLine(X - 30, 210, (int)(60 * f), COL_DIM);
  drawPageDots(ox, PG_NEWS);
}

void drawTomato(float x, float y, bool on) {
  spr.fillCircle(x, y, 6, on ? COL_TOMATO : RGB565(0x3A2A2A));
  spr.fillTriangle(x - 4, y - 5, x + 4, y - 5, x, y - 10, on ? COL_LEAF : RGB565(0x2A3A2E));
}

void drawFocusPage(float ox, float t) {
  float X = 120 + ox;
  int st = (pomo == PO_IDLE) ? 0 : (int)pomo;
  uint16_t col = pomoCol(st);
  bool lastMin = pomo == PO_FOCUS && !pomoPaused && pomoLeft() < 60000;
  // a wash of the phase colour, and a thick ring that fills up
  spr.fillCircle(X, 120, 100, tft.alphaBlend(st ? 38 : 18, col, COL_BG));
  spr.drawSmoothArc(X, 120, 119, 104, 0, 360, tft.alphaBlend(60, col, COL_BG), COL_BG, false);
  if (pomo != PO_IDLE) {
    uint16_t rc = pomoPaused ? (fmodf(t, 1.0f) < 0.5f ? COL_DIM : col) : (lastMin && fmodf(t, 0.8f) < 0.4f ? COL_TEXT : col);
    drawRing(X, 1.0f - pomoLeft() / (float)pomoLenMs, rc, 119, 104);
  }

  spr.setTextDatum(MC_DATUM);
  const char* label = (pomo == PO_FOCUS) ? "FOCUS" : (pomo == PO_SHORT) ? "SHORT BREAK" :
                      (pomo == PO_LONG) ? "LONG BREAK" : (pomoWaiting ? "READY?" : "FOCUS TIMER");
  int lw = spr.textWidth(label, 2) + 24;
  spr.fillSmoothRoundRect(X - lw / 2, 36, lw, 24, 12, col, tft.alphaBlend(st ? 38 : 18, col, COL_BG));
  spr.setTextColor(COL_BG);
  spr.drawString(label, X, 48, 2);

  uint32_t left = pomoLeft();
  uint32_t secs = (left + 999) / 1000;
  char tb[8]; snprintf(tb, sizeof(tb), "%02u:%02u", (unsigned)(secs / 60), (unsigned)(secs % 60));
  bool blinkOff = pomoPaused && fmodf(t, 1.0f) < 0.5f;
  spr.setTextColor(blinkOff ? COL_DIM : COL_TEXT);
  spr.drawString(tb, X, 100, 7);

  spr.setTextColor(COL_TEXT);
  if (pomo == PO_IDLE) {                                        // set the length right here
    char b[32];
    snprintf(b, sizeof(b), "%u min focus, %u min break", FOCUS_MIN, SHORT_BREAK_MIN);
    spr.drawString(b, X, 140, 1);
    spr.fillTriangle(X - 96, 92, X - 96, 112, X - 106, 102, col);
    spr.fillTriangle(X + 96, 92, X + 96, 112, X + 106, 102, col);
    spr.setTextColor(COL_DIM);
    spr.drawString("sides: shorter/longer  middle: start", X, 156, 1);
  } else {
    spr.drawString(pomoPaused ? "paused - tap to resume" : "tap to pause", X, 144, 2);
    spr.setTextColor(COL_DIM);
    spr.drawString("hold to stop", X, 162, 1);
  }

  for (int i = 0; i < FOCUS_LONG_EVERY; i++) {
    float x = X - (FOCUS_LONG_EVERY - 1) * 9 + i * 18;
    drawTomato(x, 184, i < pomoInCycle);
  }
  if (pomoToday) {
    char b[24]; snprintf(b, sizeof(b), "%u done today", pomoToday);
    spr.setTextColor(COL_DIM);
    spr.drawString(b, X, 204, 1);
  }
  drawPageDots(ox, PG_FOCUS);
}

// Idle focus page: left/right change the focus length.
static const uint8_t FOCUS_STEPS[] = { 10, 15, 20, 25, 30, 35, 40, 45, 50, 60, 75, 90 };
void focusAdjust(int dir) {
  int i = 0, n = sizeof(FOCUS_STEPS);
  while (i < n - 1 && FOCUS_STEPS[i] < ST.focusMin) i++;
  if (FOCUS_STEPS[i] != ST.focusMin && dir < 0) i = max(0, i - 1);
  else i = constrain(i + dir, 0, n - 1);
  ST.focusMin = FOCUS_STEPS[i];
  settingsSave(); reportLocal = true; reportDone = false;
  Con.printf("Focus length: %u min\n", ST.focusMin);
}

// countdown ring around the face, a pulse when time's up, and a full-screen flash of the new phase's colour
void drawFocusRing(float ox, float t) {
  float X = 120 + ox;
  bool alert = millis() < pomoAlertUntil;
  int st = (pomo == PO_IDLE) ? 0 : (int)pomo;
  uint16_t col = pomoCol(st);
  if (alert) {
    uint8_t a = (uint8_t)(140 + 110 * sinf(t * 9.0f));
    spr.drawSmoothArc(X, 120, 119, 106, 0, 360, tft.alphaBlend(a, col, COL_BG), COL_BG, false);
  } else if (pomo != PO_IDLE) {
    bool lastMin = pomo == PO_FOCUS && !pomoPaused && pomoLeft() < 60000;
    spr.drawSmoothArc(X, 120, 119, 110, 0, 360, tft.alphaBlend(45, col, COL_BG), COL_BG, false);
    uint16_t rc = pomoPaused ? tft.alphaBlend(90, col, COL_BG) : (lastMin && fmodf(t, 0.8f) < 0.4f ? COL_TEXT : col);
    drawRing(X, pomoLeft() / (float)pomoLenMs, rc, 119, 110);
  }
}

// The moment a phase changes: the whole screen in its colour, for a couple of seconds.
bool drawFocusFlash() {
  uint32_t now = millis();
  if (now >= pomoFlashUntil) return false;
  int st = (pomo == PO_IDLE) ? 0 : (int)pomo;
  uint16_t col = pomoCol(st);
  float k = (pomoFlashUntil - now) / 2600.0f;
  bool on = ((now / 300) % 2) == 0 || k < 0.35f;
  spr.fillSprite(on ? col : COL_BG);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(on ? COL_BG : col);
  const char* big = st == 2 ? "BREAK!" : st == 3 ? "LONG BREAK!" : "READY?";
  spr.drawString(big, 120, 104, 4);
  spr.drawString(st == 2 || st == 3 ? "Stand up and stretch" : "Time to focus again?", 120, 138, 2);
  return true;
}

void drawMessageCard() {
  spr.fillSprite(COL_BG);
  spr.drawSmoothCircle(120, 120, 117, tft.alphaBlend(110, COL_GOLD, COL_BG), COL_BG);
  drawEnvelope(120, 44, 1.0f);
  int lh = (msgFont == 4) ? 28 : 19;
  float y0 = 122 - (msgLineCount - 1) * lh / 2.0f;
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(COL_TEXT);
  for (int i = 0; i < msgLineCount; i++) spr.drawString(msgLines[i], 120, y0 + i * lh, msgFont);
  spr.setTextColor(COL_GOLD);
  spr.drawString(msgFrom, 120, 196, 2);
  spr.setTextColor(COL_DIM);
  spr.drawString("tap to close", 120, 214, 1);
}

#include "art.h"
#include "games.h"
#include "pet.h"
#include "memory.h"
#include "asks.h"
#include "soul.h"
#include "life.h"
#include "clock.h"
#include "acts2.h"
#include "wifiui.h"
#include "netroom.h"
#include "news.h"
#include "scores.h"
#include "updates.h"
#include "eyelab.h"
#include "menu.h"
#include "sound.h"                                             // (these three do nothing on the C3)
#include "memos.h"
#include "hwcheck.h"
#include "quick.h"                                             // volume and brightness
// Safety check: an update on GitHub is public, so it must not carry your Wi-Fi password.
constexpr bool sameText(const char* a, const char* b) { return *a == *b && (*a == 0 || sameText(a + 1, b + 1)); }
static_assert(sameText(UPDATE_BASE, "") || sameText(WIFI_PASSWORD, "YOUR_WIFI_PASSWORD"),
              "GitHub updates are public: put WIFI_PASSWORD back to \"YOUR_WIFI_PASSWORD\" (set Wi-Fi on Buddy's screen instead)");

// =============================================================== render ======
void drawPage(Page p, float ox, float t) {
  if (ox <= -240 || ox >= 240) return;
  if (p == PG_FACE && petHidesFace()) {                       // the egg, or he's away at a friend's
    pageX = ox; drawPetScene(ox, t); drawParticles(ox); if (ox == 0) drawBubble(); pageX = 0;
    return;
  }
  if (p == PG_FACE) {
    pageX = ox;
    petBefore(ox, t);
    if (!rem && ox == 0) drawActBack2(t);
    drawFace(t);
    drawAccessory(t);
    drawParticles(ox);
    if (!rem) drawActivity(t);
    petFaceExtras(ox, t);                                    // (care.h: he's moved to where he belongs, then what's around him)
    drawAskHint(ox, t);
    drawSoul(ox, t);
    drawTimerBadge(ox);
    drawFaceTicker(ox, t);
    if (rem) drawReminder(t);
    else if (ox == 0) drawBubble();
    if (msgUntil && millis() < msgShowAt) {                 // envelope drops in
      float k = 1.0f - (msgShowAt - millis()) / 1300.0f;
      drawEnvelope(120 + ox, -20 + clampf(k, 0, 1) * 62, 1.0f);
    }
    drawFocusRing(ox, t);
    pageX = 0;
  } else if (p == PG_CARE) {
    drawCarePage(ox, t);
  } else if (p == PG_PLAY) {
    drawPlayPage(ox, t);
  } else if (p == PG_WEATHER) {
    drawWeatherPage(ox, t);
  } else if (p == PG_MUSIC) {
    drawMusicPage(ox, t);
  } else if (p == PG_NEWS) {
    drawNewsPage(ox, t);
  } else if (p == PG_SCORES) {
    drawScoresPage(ox, t);
  } else if (p == PG_CLOCK) {
    drawClockPage(ox, t);
  } else if (p == PG_TIMER) {
    drawTimerPage(ox, t);
  } else if (p == PG_FOCUS) {
    drawFocusPage(ox, t);
#if BUDDY_S3
  } else if (p == PG_MEMO) {
    drawMemoPage(ox, t);
#endif
  }
}

void drawSetupCard() {
  spr.fillSprite(COL_BG);
  spr.drawSmoothCircle(120, 120, 117, tft.alphaBlend(110, COL_EYE, COL_BG), COL_BG);
  for (int k = 0; k < 3; k++) {                            // Wi-Fi symbol
    int r = 10 + k * 9;
    spr.drawSmoothArc(120, 66, r, r - 4, 140, 220, COL_EYE, COL_BG, true);
  }
  spr.fillCircle(120, 64, 3, COL_EYE);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(COL_TEXT); spr.drawString("Set up my Wi-Fi", 120, 92, 2);
  spr.setTextColor(COL_GOLD); spr.drawString("Tap me to do it here", 120, 116, 2);
  spr.setTextColor(COL_DIM);  spr.drawString("or on your phone, join", 120, 142, 1);
  spr.setTextColor(COL_GOLD); spr.drawString("DeskBuddy-Setup", 120, 160, 2);
  spr.setTextColor(COL_DIM);  spr.drawString("then open 192.168.4.1", 120, 180, 1);
}

// ---- old-school CRT effect: scanlines, a slow rolling band, flicker, the odd glitch
bool crtOn() { return crtHold ? crtHold == 2 && ST.crt : ST.crt && !qrShow && !(portalOn && millis() > portalHideUntil); }

void crtFlicker(uint32_t now) {
  static bool was = false;
  if (!crtOn()) { if (was) { setBacklight(blNow); was = false; } return; }
  was = true;
  float t = now / 1000.0f;
  float f;                                                   // a mix of fast "mains hum" and slow wander
  if (ST.crt == 1) f = 0.95f + 0.03f * sinf(t * 47.0f) + 0.02f * sinf(t * 3.1f);
  else {
    f = 0.86f + 0.07f * sinf(t * 47.0f) + 0.04f * sinf(t * 2.3f) + frand(0, 0.03f);
    static uint32_t dipUntil = 0, nextDip = 0;
    if (now > nextDip) { nextDip = now + random(3000, 9000); dipUntil = now + random(40, 120); }
    if (now < dipUntil) f *= 0.65f;                          // a quick brown-out
  }
  setBacklight((uint8_t)clampf(blNow * f, 0, 255));
}

static inline uint16_t crtDim(uint16_t v, uint8_t lvl) {     // sprite pixels are byte-swapped RGB565
  uint16_t c = (v >> 8) | (v << 8);
  c = (lvl == 2) ? ((c >> 1) & 0x7BEF) : (c - ((c >> 2) & 0x39E7));   // 2 = half, 1 = three quarters
  return (c >> 8) | (c << 8);
}

void crtApply() {
  if (!crtOn()) return;
  uint32_t now = millis();
  if (spr.getColorDepth() != 16) {                           // 8-bit fallback: plain dark lines
    for (int y = 0; y < 240; y += 3) spr.drawFastHLine(0, y, 240, 0);
    return;
  }
  uint16_t* px = (uint16_t*)spr.getPointer();
  if (!px) return;
  bool strong = ST.crt == 2;
  // the odd horizontal glitch (strong only)
  static uint32_t glitchUntil = 0, nextGlitch = 0;
  static int gy = 0;
  const int W = CANVAS_PX, LINE = W > 240 ? 2 : 1;             // scanline thickness in real pixels
  int ax = 0, ay = 0, bx = W, by = W;                          // where there's something to darken
#if BUDDY_S3
  if (!spr.usedBox(ax, ay, bx, by)) return;
  if (COL_BG) { ax = ay = 0; bx = by = W; }
  bx = min(W, bx + W / 60);
  spr.mark(ax, ay, bx, by);
#endif
  if (strong && now > nextGlitch) { nextGlitch = now + random(4000, 12000); glitchUntil = now + 90; gy = random(W / 12, W * 5 / 6); }
  if (strong && now < glitchUntil) {
    for (int y = gy; y < gy + W / 20 && y < W; y++) { uint16_t* row = px + y * W; memmove(row + W / 60, row, (W - W / 60) * 2); }
  }
  int band = ((int)((now / (strong ? 12 : 20)) % 300) - 30) * W / 240;   // rolling band, top to bottom
  for (int y = ay; y < by; y++) {
    uint8_t lvl = 0;
    if (y & LINE) lvl = strong ? 2 : 1;                           // scanlines
    else if (y >= band && y < band + W / 10) lvl = 1;              // the darker band rolling down
    if (!lvl) continue;
    uint16_t* row = px + y * W;
    for (int x = ax; x < bx; x++) if (row[x]) row[x] = crtDim(row[x], lvl);
  }
}

void render() {
  float t = millis() / 1000.0f;
#if BUDDY_S3
  epBegin();                                                 // (there are two canvases, taking turns)
  if (mvCheck) { drawMovesCheck(t); spr.pushSprite(0, 0); return; }
  if (movesDark() && !blNow) return;                         // face down: nothing to see, so don't draw it
#endif
  if (portalOn && millis() > portalHideUntil) { drawSetupCard(); spr.pushSprite(0, 0); return; }
  if (quickOn) { drawQuick(t); crtApply(); spr.pushSprite(0, 0); return; }
  float k = pageAnimK();
  if (cardUntil && millis() >= cardUntil) cardUntil = 0;
  if (k >= 1 && page == PG_FACE && msgVisible()) {
    drawMessageCard();
  } else if (k >= 1 && page == PG_FACE && cardUntil) {
    drawCard();
  } else if (k >= 1 && partyOn()) {
    drawParty();                                             // (boards.h: your team scored)
  } else if (k >= 1 && page == PG_FACE && drawFocusFlash()) {
    // (the phase-change flash)
  } else {
    if (k >= 1 && page == PG_CARE) menuPreview(t);         // (draws with the whole canvas, so it goes first)
    spr.fillSprite(COL_BG);
    if (k < 1) {
      drawPage(pageFrom, pageDir * 240 * k, t);          // old page slides out
      drawPage(page, -pageDir * 240 * (1 - k), t);       // new page slides in
    } else {
      drawPage(page, 0, t);
    }
  }
  crtApply();
  spr.pushSprite(0, 0);
}

// How fast is he running? Type "speed" in the serial monitor.
#if BUDDY_S3
#define FRAME_MS 25                                          // up to 40 pictures a second
#else
#define FRAME_MS 30                                          // ~33
#endif
uint32_t spIO = 0, spRest = 0;                               // sensors, and everything else between pictures
uint32_t spFrames = 0, spSince = 0, spDraw = 0, spWait = 0, spSend = 0, spPx = 0, spWorst = 0;
float    spFps = 0;
char     spParts[72] = "";                                 // where each picture's time goes, in milliseconds
char     spText[160] = "Speed: still counting";
void speedNote(uint32_t us) {
  spFrames++; spDraw += us; if (us > spWorst) spWorst = us;
#if BUDDY_S3
  spWait += spr.waitUs; spSend += panel.sendUs; spPx += spr.sentPx;
#endif
  uint32_t now = millis();
  if (now - spSince < 5000) return;
  spFps = spFrames * 1000.0f / (now - spSince);
  float n = spFrames * 1000.0f;
  snprintf(spText, sizeof(spText), "Speed: %.0f pictures/s, %.0f ms each (worst %lu, waiting %.0f), sending %.0f ms, %lu%% of the screen, sensors %.1f, other %.1f", spFps, spDraw / n, (unsigned long)(spWorst / 1000), spWait / n, spSend / n,
           (unsigned long)((uint64_t)spPx * 100 / spFrames / ((uint32_t)CANVAS_PX * CANVAS_PX)), spIO / n, spRest / n);
  snprintf(spParts, sizeof(spParts), "draw %.0f, send %.0f, wait %.0f, sense %.0f, rest %.0f", (spDraw - spWait) / n, spSend / n, spWait / n, spIO / n, spRest / n);
  spFrames = spDraw = spWait = spSend = spPx = spWorst = spIO = spRest = 0; spSince = now;
}

// ========================================================= weather fetch =====
int wdayFromDate(const char* s) {                          // "YYYY-MM-DD" -> 0 = Sunday
  int y, m, d;
  if (!s || sscanf(s, "%d-%d-%d", &y, &m, &d) != 3 || m < 1 || m > 12) return 0;
  static const int T[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
  if (m < 3) y -= 1;
  return (y + y / 4 - y / 100 + y / 400 + T[m - 1] + d) % 7;
}

bool weatherFetch(WxData& w) {
  char url[360];
  snprintf(url, sizeof(url),
    "http://api.open-meteo.com/v1/forecast?latitude=%s&longitude=%s"
    "&current=temperature_2m,apparent_temperature,is_day,weather_code,wind_speed_10m"
    "&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max,uv_index_max"
    "&timezone=auto&forecast_days=4", WEATHER_LAT, WEATHER_LON);

  WiFiClient client;
  HTTPClient http;
  http.setTimeout(8000);
  http.useHTTP10(true);                                    // plain reply, no chunks: easy to stream
  if (!http.begin(client, url)) return false;
  int code = http.GET();
  if (code != HTTP_CODE_OK) { Con.printf("Weather: HTTP %d\n", code); http.end(); return false; }

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, http.getStream());
  http.end();
  if (err) { Con.printf("Weather: bad reply (%s)\n", err.c_str()); return false; }

  JsonObject cur = doc["current"];
  JsonObject day = doc["daily"];
  if (cur.isNull() || day.isNull()) { Con.println("Weather: reply missing data"); return false; }

  w.temp  = cur["temperature_2m"] | 0.0f;
  w.feels = cur["apparent_temperature"] | w.temp;
  w.wind  = cur["wind_speed_10m"] | 0.0f;
  w.code  = cur["weather_code"] | 0;
  w.day   = (cur["is_day"] | 1) != 0;
  for (int i = 0; i < 4; i++) {
    w.dCode[i] = day["weather_code"][i] | 0;
    w.dMax[i]  = day["temperature_2m_max"][i] | 0.0f;
    w.dMin[i]  = day["temperature_2m_min"][i] | 0.0f;
    w.dRain[i] = day["precipitation_probability_max"][i] | 0;
    w.dWday[i] = wdayFromDate(day["time"][i] | "");
  }
  w.uv = day["uv_index_max"][0] | 0.0f;
  strncpy(w.date0, day["time"][0] | "", sizeof(w.date0) - 1);
  w.date0[sizeof(w.date0) - 1] = 0;
  w.fetchedAt = millis();
  w.valid = true;
  return true;
}

// ---- relay
bool relayFetch() {
  char url[200];
  snprintf(url, sizeof(url), "http://%s:%u/buddy?nv=%u&nn=1&fh=%08lx&music=%d&cv=%lu&v=%s", relayIP, relayPort, rdTask.nv,
           (unsigned long)newsRelayCrc(), page == PG_MUSIC ? 1 : 0, (unsigned long)cfgVer, DESK_BUDDY_VERSION);
  WiFiClient client;
  HTTPClient http;
  http.setTimeout(4000);
  http.useHTTP10(true);
  if (!http.begin(client, url)) return false;
  int code = http.GET();
  if (code != HTTP_CODE_OK) { http.end(); return false; }
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, http.getStream());
  http.end();
  if (err) { Con.printf("Relay: bad reply (%s)\n", err.c_str()); return false; }

  JsonObject m = doc["m"];
  if (m.isNull()) rdTask.msgId = 0;
  else {
    rdTask.msgId  = m["id"] | 0;
    rdTask.msgAge = m["age"] | 0;
    strlcpy(rdTask.msg, m["t"] | "", sizeof(rdTask.msg));
    strlcpy(rdTask.msgFrom, m["f"] | "", sizeof(rdTask.msgFrom));
  }
  // (2.6: the buddy gets the news himself; the relay only sends its list of news sources when it changes)
  const char* fd = doc["feeds"] | (const char*)nullptr;
  if (fd) newsSetFeeds(fd);
  JsonObject sp = doc["sp"];
  rdTask.spLinked  = (sp["link"] | 0) != 0;
  rdTask.spActive  = (sp["on"] | 0) != 0;
  rdTask.spPlaying = (sp["play"] | 0) != 0;
  rdTask.spProg    = (uint32_t)(sp["p"] | 0);
  rdTask.spDur     = (uint32_t)(sp["d"] | 0);
  strlcpy(rdTask.spTitle, sp["t"] | "", sizeof(rdTask.spTitle));
  strlcpy(rdTask.spArtist, sp["a"] | "", sizeof(rdTask.spArtist));
  rdTask.gotAt = millis();

  cfgIncomingVer = doc["cv"] | 0;
  memRestoreTok = doc["rs"] | 0;
  JsonObject fw = doc["fw"];
  fwGo = !fw.isNull() && (fw["go"] | 0) != 0;
  strlcpy(fwVer, fw.isNull() ? "" : (fw["v"] | ""), sizeof(fwVer));
  JsonObject pc = doc["pc"];
  pcKnown = !pc.isNull();
  pcIdle  = pcKnown ? (uint32_t)(pc["idle"] | 0) : 0;
  pcLock  = pcKnown && (pc["lock"] | 0) != 0;
  return true;
}

// Every setting, as JSON. The relay's page and the phone page both start from this.
void settingsInto(JsonObject d) {
  d["v"] = DESK_BUDDY_VERSION; d["name"] = buddyName;
  d["bright"] = ST.brightness; d["sleepBright"] = ST.sleepBrightness; d["nightStart"] = ST.nightStart; d["nightEnd"] = ST.nightEnd;
  d["water"] = ST.waterMin; d["move"] = ST.moveMin; d["grass"] = ST.grassMin;
  d["focus"] = ST.focusMin; d["short"] = ST.shortMin; d["long"] = ST.longMin; d["longEvery"] = ST.longEvery;
  d["hot"] = ST.hotC; d["cold"] = ST.coldC; d["newsSec"] = ST.newsSec; d["msgSec"] = ST.msgSec;
  d["speech"] = ST.speech ? 1 : 0; d["activities"] = ST.activities ? 1 : 0; d["presence"] = ST.presence ? 1 : 0; d["awayMin"] = ST.awayMin;
  char eye[8]; snprintf(eye, sizeof(eye), "#%06lX", (unsigned long)(ST.eyeColor & 0xFFFFFF)); d["eye"] = eye;
  d["lat"] = ST.lat; d["lon"] = ST.lon; d["place"] = ST.place; d["tz"] = ST.tz;
  d["eyeStyle"] = ST.eyeStyle; d["bgTint"] = ST.bgTint; d["accessory"] = ST.accessory;
  d["pupils"] = ST.pupils; d["crt"] = ST.crt;
  char pcol[8]; snprintf(pcol, sizeof(pcol), "#%06lX", (unsigned long)(ST.pupilColor & 0xFFFFFF)); d["pupilColor"] = pcol;
  d["petOn"] = ST.petOn ? 1 : 0; d["petDifficulty"] = ST.petDifficulty; d["petPace"] = ST.petPace; d["petGrowth"] = ST.petGrowth;
  d["careFeed"] = (ST.careFlags & 1) ? 1 : 0; d["careClean"] = (ST.careFlags & 2) ? 1 : 0;
  d["careSleep"] = (ST.careFlags & 4) ? 1 : 0; d["careTrain"] = (ST.careFlags & 8) ? 1 : 0;
  d["quickHatch"] = ST.quickHatch ? 1 : 0;
  d["gameLevel"] = ST.gameLevel; d["memChat"] = ST.memChat ? 1 : 0; d["asks"] = ST.asks;
  d["clockOn"] = ST.clockOn ? 1 : 0; d["clockHome"] = ST.clockHome ? 1 : 0; d["clockSkin"] = ST.clockSkin;
  d["clockWeather"] = ST.clockWeather ? 1 : 0; d["clock24"] = ST.clock24 ? 1 : 0; d["timerOn"] = ST.timerOn ? 1 : 0;
  d["mouthStyle"] = ST.mouthStyle; d["motion"] = ST.motion;
  d["look"] = ST.look; d["moves"] = ST.moves; d["turn"] = ST.turn; d["scoreLook"] = ST.scoreLook; d["character"] = ST.character;
  char blc[8]; snprintf(blc, sizeof(blc), "#%06lX", (unsigned long)(ST.blushColor & 0xFFFFFF)); d["blush"] = blc;
}

// Tell the relay what settings the board has now, so its settings page starts from them.
void relayReport() {
  JsonDocument d;
  settingsInto(d.to<JsonObject>());
  d["local"] = reportLocal ? 1 : 0;                       // changed on the buddy: the relay keeps these
  String body;
  serializeJson(d, body);
  char url[96];
  snprintf(url, sizeof(url), "http://%s:%u/report", relayIP, relayPort);
  WiFiClient client;
  HTTPClient http;
  http.setTimeout(4000);
  if (!http.begin(client, url)) return;
  http.addHeader("Content-Type", "application/json");
  int code = http.POST(body);
  http.end();
  if (code == 200) { reportDone = true; reportLocal = false; }
}

// His memories: back them up to the relay, or get them back from it.
void relayPostMemory() {
  char url[96];
  snprintf(url, sizeof(url), "http://%s:%u/memory", relayIP, relayPort);
  WiFiClient client;
  HTTPClient http;
  http.setTimeout(5000);
  if (!http.begin(client, url)) return;
  http.addHeader("Content-Type", "application/json");
  int code = http.POST((uint8_t*)memOut, strlen(memOut));
  http.end();
  if (code == 200) Con.println("Memory: backed up to the relay");
  free(memOut); memOut = nullptr;
  memOutReady = false;
}

void relayGetMemory() {
  char url[96];
  snprintf(url, sizeof(url), "http://%s:%u/memory", relayIP, relayPort);
  WiFiClient client;
  HTTPClient http;
  http.setTimeout(6000);
  if (!http.begin(client, url)) return;
  int code = http.GET();
  if (code == 200) {
    String b = http.getString();
    if (b.length() > 10 && b.length() < 16000 && !memIn) {
      memIn = (char*)malloc(b.length() + 1);
      if (memIn) { memcpy(memIn, b.c_str(), b.length() + 1); memInReady = true; }
    }
  } else if (code == 404) {
    memWantRestore = false;                                 // no backup on this PC yet: he starts fresh
    memTokSeen = memRestoreTok;
    Con.println("Memory: no backup on the relay yet");
  }
  http.end();
}

// Fetch new settings from the relay. They're applied in the main loop (applyConfig).
void relayGetConfig() {
  char url[96];
  snprintf(url, sizeof(url), "http://%s:%u/config", relayIP, relayPort);
  WiFiClient client;
  HTTPClient http;
  http.setTimeout(4000);
  if (!http.begin(client, url)) return;
  int code = http.GET();
  if (code == 200) {
    String b = http.getString();
    if (b.length() < sizeof(cfgJson)) { strlcpy(cfgJson, b.c_str(), sizeof(cfgJson)); cfgPending = true; }
  }
  http.end();
}

// ---- update over Wi-Fi
void fwProgress(int cur, int total) {
  if (total <= 0) return;
  static int lastPct = -1;
  int pct = (int)((int64_t)cur * 100 / total);
  if (pct == lastPct || (pct % 2 && pct != 100)) return;      // draw only every 2%: drawing slows the download
  lastPct = pct;
  float f = pct / 100.0f;
  uint32_t end = 180 + (uint32_t)(360 * f);
  if (end > 182 && end <= 360) tft.drawSmoothArc(120, 120, 110, 100, 180, end, COL_EYE, COL_BG, false);
  else if (end > 360) { tft.drawSmoothArc(120, 120, 110, 100, 180, 360, COL_EYE, COL_BG, false); if (end - 360 >= 1) tft.drawSmoothArc(120, 120, 110, 100, 0, end - 360, COL_EYE, COL_BG, false); }
  char b[8]; snprintf(b, sizeof(b), " %d%% ", pct);
  tft.setTextDatum(MC_DATUM); tft.setTextColor(COL_TEXT, COL_BG);
  tft.drawString(b, 120, 182, 2);
}

void fwScreen(const char* line1, const char* line2, uint16_t c2) {
  tft.fillScreen(COL_BG);
  tft.drawSmoothArc(120, 120, 110, 100, 0, 360, RGB565(0x1E2A33), COL_BG, false);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(COL_TEXT, COL_BG);
  tft.drawString(line1, 120, 104, 4);
  tft.setTextColor(c2, COL_BG);
  tft.drawString(line2, 120, 134, 2);
  tft.setTextColor(COL_DIM, COL_BG);
  tft.drawString("don't unplug me", 120, 158, 2);
}

// Download the new firmware from the relay and install it. While this runs, the buddy does nothing else:
// no animations, no touch, no other network jobs. If the download is interrupted it tries again (3 tries).
void doUpdate() {                                           // from the relay's Install button
  char url[96];
  snprintf(url, sizeof(url), "http://%s:%u/firmware.bin", relayIP, relayPort);
  installFrom(url, fwVer, true);
}

// 2.7: install from any address (the relay, or GitHub over https). Restarts him if it works.
void installFrom(const char* url, const char* ver, bool viaRelay) {
  updateTried = true;
  updating = true;                                          // the main loop stops everything
  vTaskDelay(pdMS_TO_TICKS(400));                           // let it finish the frame it was drawing
  Con.printf("Update: %s -> %s from %s\n", DESK_BUDDY_VERSION, ver, url);
  setBacklight(BRIGHTNESS);
#if !BUDDY_S3
  spr.deleteSprite();                                       // the C3 needs the frame buffer's memory for the download
#endif
  WiFi.setSleep(false);                                     // full speed Wi-Fi for the download
  bool tls = !strncmp(url, "https://", 8);
  static HTTPUpdate upd(30000);                             // wait up to 30 s for slow bits
  upd.onProgress(fwProgress);
  upd.rebootOnUpdate(true);
  int err = 0;
  for (int attempt = 1; attempt <= 3; attempt++) {
    char l2[32]; snprintf(l2, sizeof(l2), attempt == 1 ? "%s" : "%s (try %d of 3)", ver, attempt);
    fwScreen("Updating...", l2, COL_DIM);
    if (tls) {
      WiFiClientSecure client;
      client.setInsecure();                                 // (buddy.json already said this file is for this board)
      client.setTimeout(30);
      upd.update(client, url);                              // a good update restarts the board here
    } else {
      WiFiClient client;
      client.setTimeout(30);
      upd.update(client, url);
    }
    err = upd.getLastError();
    snprintf(fwStatus, sizeof(fwStatus), "failed: %d %s", err, upd.getLastErrorString().c_str());
    Con.printf("Update try %d %s\n", attempt, fwStatus);
    if (err == HTTP_UE_TOO_LESS_SPACE || err == HTTP_UE_BIN_VERIFY_HEADER_FAILED || err == HTTP_UE_BIN_FOR_WRONG_FLASH ||
        err == HTTP_UE_NO_PARTITION || err == HTTP_UE_SERVER_FILE_NOT_FOUND) break;      // trying again won't help
    vTaskDelay(pdMS_TO_TICKS(3000));
  }
  snprintf(fwStatus, sizeof(fwStatus), "error %d", err);
  char e2[32]; snprintf(e2, sizeof(e2), viaRelay ? "error %d - see the PC" : "error %d", err);
  fwScreen("Update failed", e2, COL_TOMATO);
  if (viaRelay) {
    char rurl[200];
    snprintf(rurl, sizeof(rurl), "http://%s:%u/fwresult?ok=0&e=%d", relayIP, relayPort, err);
    HTTPClient http;
    WiFiClient c2;
    if (http.begin(c2, rurl)) { http.GET(); http.end(); }
  }
  vTaskDelay(pdMS_TO_TICKS(6000));
  WiFi.setSleep(true);
#if !BUDDY_S3
  canvasCreate(false);
#endif
  updating = false;
}

void relayCmd(uint8_t c) {
  static const char* NAMES[] = { "", "play", "pause", "next", "prev" };
  if (c > 4) return;
  char url[96];
  snprintf(url, sizeof(url), "http://%s:%u/cmd?sp=%s", relayIP, relayPort, NAMES[c]);
  WiFiClient client;
  HTTPClient http;
  http.setTimeout(6000);
  if (http.begin(client, url)) { int code = http.GET(); http.end(); Con.printf("Spotify %s -> %d\n", NAMES[c], code); }
}

// Runs on its own, so the face keeps moving while things download.
void netTask(void*) {
  uint32_t nextWx = 0, nextRelay = 0;
  uint8_t fails = 0;
  WiFiUDP udp;
  bool listening = false;
  for (;;) {
    if (WiFi.status() == WL_CONNECTED) {
      // 2.7: updates from GitHub, and the upload page for phones
      if (updPhoneBrain()) { vTaskDelay(pdMS_TO_TICKS(10)); continue; }   // page open: answer it quickly, skip slow jobs
      updBrain();
#if WEATHER_ON
      if (wxForce || (int32_t)(millis() - nextWx) >= 0) {
        wxForce = false;
        WxData w = {};
        if (weatherFetch(w)) {
          wxIncoming = w;
          __sync_synchronize();
          wxNewData = true;
          nextWx = millis() + WEATHER_EVERY_MIN * 60000UL;
        } else {
          nextWx = millis() + 120000UL;                     // try again in 2 minutes
        }
      }
#endif
      // 2.6: news, straight from the internet
      {
        static uint32_t nextNews = 0;
        static bool newsOnce = false;
        int16_t qi = qrReq;
        if (qi >= 0) { qrReq = -1; newsQr(qi); }
        if (!updating && (newsForce || !newsOnce || (int32_t)(millis() - nextNews) >= 0)) {
          newsForce = false; newsOnce = true;
          bool got = newsRefresh();
          nextNews = millis() + (got ? NEWS_EVERY_MIN * 60000UL : 120000UL);   // after a failure: try again in 2 minutes
          rdIncoming = rdTask;
          __sync_synchronize();
          rdNewData = true;
        }
      }
      scNet();                                                // 2.8: live scores
#if RELAY_ON
      if (!relayIP[0]) {
        if (strlen(RELAY_HOST)) { strlcpy(relayIP, RELAY_HOST, sizeof(relayIP)); relayPort = RELAY_PORT; }
        else {                                              // listen for the relay's "I'm here"
          if (!listening) listening = udp.begin(BEACON_PORT);
          int len = listening ? udp.parsePacket() : 0;
          if (len > 0) {
            char b[32];
            int n = udp.read((uint8_t*)b, sizeof(b) - 1);
            b[n > 0 ? n : 0] = 0;
            if (strncmp(b, "DESKBUDDY ", 10) == 0) {
              strlcpy(relayIP, udp.remoteIP().toString().c_str(), sizeof(relayIP));
              int pt = atoi(b + 10);
              relayPort = pt > 0 ? pt : RELAY_PORT;
              Con.printf("Relay found at %s:%u\n", relayIP, relayPort);
              udp.stop(); listening = false;
              nextRelay = 0;
            }
          }
        }
      }
      if (relayIP[0]) {
        uint8_t c = pendingCmd;
        if (c) { pendingCmd = 0; relayCmd(c); nextRelay = millis() + 500; }
        if (relayForce || (int32_t)(millis() - nextRelay) >= 0) {
          relayForce = false;
          if (relayFetch()) {
            fails = 0; rdTask.ok = true;
            if (!reportDone) relayReport();
            if (cfgIncomingVer && cfgIncomingVer != cfgVer && !cfgPending) relayGetConfig();
            if (memOutReady) relayPostMemory();
            if (!memInReady && (memWantRestore || (memRestoreTok > memTokSeen && memRestoreTok > MEM.restoreTok))) relayGetMemory();
            static bool lastGo = false;
            if (fwGo && !lastGo) updateTried = false;     // Install pressed (again) on the relay: have another go
            lastGo = fwGo;
            if (fwGo && fwVer[0] && strcmp(fwVer, DESK_BUDDY_VERSION) != 0 && !updateTried) {
              updating = true;                              // everything else stops from here
              memBackupReq = true;                          // back up his memories before updating, just in case
              for (int i = 0; i < 30 && !memOutReady; i++) vTaskDelay(pdMS_TO_TICKS(100));
              if (memOutReady) relayPostMemory();
              doUpdate();
            }
            nextRelay = millis() + (page == PG_MUSIC ? 2500 : 8000);
          } else {
            if (++fails >= 3) rdTask.ok = false;
            nextRelay = millis() + 10000;
            if (fails >= 6 && !strlen(RELAY_HOST)) { Con.println("Relay lost - listening for it again"); relayIP[0] = 0; fails = 0; }
          }
          rdIncoming = rdTask;
          __sync_synchronize();
          rdNewData = true;
        }
      }
#endif
    } else if (listening) { udp.stop(); listening = false; }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

// New relay data arrived: show a new message once (not an old one after a restart).
void onRelayUpdate() {
  if (rd.newsCount && newsIdx >= rd.newsCount) newsIdx = 0;
  if (!rd.ok) return;
  if (rd.msgId && rd.msgId != lastMsgId) {
    if (!firstRelay || rd.msgAge < 120) msgQueue(rd.msg, rd.msgFrom);
    lastMsgId = rd.msgId;
  }
  if (firstRelay) Con.printf("Relay: connected (%d headlines, Spotify %s)\n", rd.newsCount, rd.spLinked ? "linked" : "not linked");
  firstRelay = false;
  if (!relaySeen) { relaySeen = true; prefs.putBool("relay", true); }
  if (rd.newsCount && newsIdx >= rd.newsCount) newsIdx = 0;
}

// A fresh forecast arrived: he may react to it (once per day for each kind).
void onWeatherUpdate() {
  wxRefreshAt = 0;
  Con.printf("Weather: %d C %s | today %d/%d, rain %d%%, UV %d\n", (int)lroundf(wx.temp), wxText(wx.code),
             (int)lroundf(wx.dMax[0]), (int)lroundf(wx.dMin[0]), wx.dRain[0], (int)lroundf(wx.uv));
  if (page != PG_FACE || rem || mood == M_ASLEEP || isNight()) return;
  static char hotDay[12] = "", rainDay[12] = "";
  if (wx.dMax[0] >= HOT_C && strcmp(hotDay, wx.date0) != 0) {
    strcpy(hotDay, wx.date0);
    char b[40]; snprintf(b, sizeof(b), "%d today? Phew!", (int)lroundf(wx.dMax[0]));
    actFinish(); actBegin(A_SHADES); say(b);
  } else if (!isRainCode(wx.code) && wx.dRain[0] >= 60 && strcmp(rainDay, wx.date0) != 0) {
    strcpy(rainDay, wx.date0);
    actFinish(); actBegin(A_UMBRELLA); say("Rain later - umbrella!");
  }
}

// ============================================================ settings =======
void applyLooks() {
  COL_PUPIL = RGB565(ST.pupilColor);
  COL_EYE   = RGB565(ST.eyeColor);
  COL_BG    = RGB565(BG_TINTS[ST.bgTint % 5]);
  COL_BLUSH = RGB565(ST.blushColor);
}

void settingsSave() {
  prefs.putBytes("cfg", &ST, sizeof(ST));
  prefs.putUChar("cfgl", SETTINGS_LAYOUT);
  prefs.putUInt("cv", cfgVer);
}

void settingsLoad() {
  cfgVer = prefs.getUInt("cv", 0);
  uint8_t layout = prefs.getUChar("cfgl", 0);
  if (layout == SETTINGS_LAYOUT) {
    Settings tmp;
    if (prefs.getBytes("cfg", &tmp, sizeof(tmp)) == sizeof(tmp)) { ST = tmp; Con.println("[boot] settings: from the relay"); }
  } else if (layout >= 3 && layout < SETTINGS_LAYOUT) {  // 1.7 to 1.9 settings: same, minus the newer ones on the end
    Settings tmp = ST;
    size_t n = prefs.getBytesLength("cfg");
    if (n && n <= sizeof(tmp) && prefs.getBytes("cfg", &tmp, n) == n) {
      if (layout < 4) { tmp.pupils = PUPILS; tmp.pupilColor = PUPIL_COLOR; tmp.crt = CRT_EFFECT; }
      if (layout < 5) tmp.quickHatch = QUICK_HATCH != 0;
      if (layout < 6) { tmp.gameLevel = GAME_LEVEL; tmp.memChat = MEMORY_CHAT != 0; }
      if (layout < 7) tmp.asks = ASKS;
      if (layout < 12) { tmp.character = CHARACTER; tmp.speech = true; reportLocal = true; }      // (he has a lot more to say now: Settings > Focus > Speech bubbles)
      if (layout < 11) tmp.scoreLook = SCORE_LOOK;
      if (layout < 10) { tmp.look = FACE_LOOK; tmp.moves = FEEL_MOVES; tmp.turn = TURN_SCREEN; }
      if (layout < 9) { tmp.mouthStyle = MOUTH_STYLE; tmp.motion = MOTION_STYLE; }
      if (layout < 8) { tmp.clockOn = CLOCK_ON != 0; tmp.clockHome = CLOCK_HOME != 0; tmp.clockSkin = CLOCK_SKIN;
                        tmp.clockWeather = CLOCK_WEATHER != 0; tmp.clock24 = CLOCK_24H != 0; tmp.timerOn = TIMER_ON != 0; }
      ST = tmp;
      settingsSave();
      Con.printf("[boot] settings: kept from the last version (layout %u)\n", layout);
    }
  } else if (cfgVer) {
    cfgVer = 0;                                         // saved settings are from an older version: ask the relay again
    Con.println("[boot] settings: will fetch them from the relay");
  }
  applyLooks();
}

static int cfgInt(JsonObject c, const char* key, int cur, int lo, int hi) {
  int v = c[key] | cur;
  return v < lo ? lo : (v > hi ? hi : v);
}
static void cfgStr(JsonObject c, const char* key, char* dst, size_t n) {
  const char* v = c[key] | "";
  if (v[0]) strlcpy(dst, v, n);
}

// New settings, from the relay or from the phone page. Anything that isn't in c stays as it is.
void cfgApply(JsonObject c, bool fromPhone) {
  char oldLat[12], oldLon[12], oldTz[48];
  strlcpy(oldLat, ST.lat, sizeof(oldLat)); strlcpy(oldLon, ST.lon, sizeof(oldLon)); strlcpy(oldTz, ST.tz, sizeof(oldTz));
  uint16_t oldW = ST.waterMin, oldM = ST.moveMin, oldG = ST.grassMin;
  ST.brightness      = cfgInt(c, "bright", ST.brightness, 10, 255);
  ST.sleepBrightness = cfgInt(c, "sleepBright", ST.sleepBrightness, 0, 255);
  ST.nightStart      = cfgInt(c, "nightStart", ST.nightStart, 0, 23);
  ST.nightEnd        = cfgInt(c, "nightEnd", ST.nightEnd, 0, 23);
  ST.waterMin        = cfgInt(c, "water", ST.waterMin, 0, 600);
  ST.moveMin         = cfgInt(c, "move", ST.moveMin, 0, 600);
  ST.grassMin        = cfgInt(c, "grass", ST.grassMin, 0, 1440);
  ST.focusMin        = cfgInt(c, "focus", ST.focusMin, 1, 120);
  ST.shortMin        = cfgInt(c, "short", ST.shortMin, 1, 60);
  ST.longMin         = cfgInt(c, "long", ST.longMin, 1, 90);
  ST.longEvery       = cfgInt(c, "longEvery", ST.longEvery, 1, 12);
  ST.hotC            = cfgInt(c, "hot", ST.hotC, 20, 50);
  ST.coldC           = cfgInt(c, "cold", ST.coldC, -10, 25);
  ST.newsSec         = cfgInt(c, "newsSec", ST.newsSec, 4, 120);
  ST.msgSec          = cfgInt(c, "msgSec", ST.msgSec, 5, 300);
  ST.awayMin         = cfgInt(c, "awayMin", ST.awayMin, 1, 120);
  ST.speech          = cfgInt(c, "speech", ST.speech, 0, 1) != 0;
  ST.activities      = cfgInt(c, "activities", ST.activities, 0, 1) != 0;
  ST.presence        = cfgInt(c, "presence", ST.presence, 0, 1) != 0;
  const char* eye = c["eye"] | "";
  if (eye[0] == '#' && strlen(eye) == 7) ST.eyeColor = strtoul(eye + 1, nullptr, 16);
  cfgStr(c, "lat", ST.lat, sizeof(ST.lat));
  cfgStr(c, "lon", ST.lon, sizeof(ST.lon));
  cfgStr(c, "place", ST.place, sizeof(ST.place));
  cfgStr(c, "tz", ST.tz, sizeof(ST.tz));
  ST.eyeStyle  = cfgInt(c, "eyeStyle", ST.eyeStyle, 0, 8);
  ST.pupils    = cfgInt(c, "pupils", ST.pupils, 0, 4);
  ST.crt       = cfgInt(c, "crt", ST.crt, 0, 2);
  const char* pcs = c["pupilColor"] | "";
  if (pcs[0] == '#' && strlen(pcs) == 7) ST.pupilColor = strtoul(pcs + 1, nullptr, 16);
  ST.bgTint    = cfgInt(c, "bgTint", ST.bgTint, 0, 4);
  ST.accessory = cfgInt(c, "accessory", ST.accessory, 0, 5);
  ST.petOn         = cfgInt(c, "petOn", ST.petOn, 0, 1) != 0;
  ST.petDifficulty = cfgInt(c, "petDifficulty", ST.petDifficulty, 0, 2);
  ST.petPace       = cfgInt(c, "petPace", ST.petPace, 0, 2);
  ST.petGrowth     = cfgInt(c, "petGrowth", ST.petGrowth, 0, 2);
  ST.quickHatch    = cfgInt(c, "quickHatch", ST.quickHatch, 0, 1) != 0;
  ST.gameLevel     = cfgInt(c, "gameLevel", ST.gameLevel, 0, 3);
  ST.memChat       = cfgInt(c, "memChat", ST.memChat, 0, 1) != 0;
  ST.asks          = cfgInt(c, "asks", ST.asks, 0, 2);
  ST.clockOn       = cfgInt(c, "clockOn", ST.clockOn, 0, 1) != 0;
  ST.clockHome     = cfgInt(c, "clockHome", ST.clockHome, 0, 1) != 0;
  ST.clockSkin     = cfgInt(c, "clockSkin", ST.clockSkin, 0, 4);
  ST.clockWeather  = cfgInt(c, "clockWeather", ST.clockWeather, 0, 1) != 0;
  ST.clock24       = cfgInt(c, "clock24", ST.clock24, 0, 1) != 0;
  ST.timerOn       = cfgInt(c, "timerOn", ST.timerOn, 0, 1) != 0;
  ST.mouthStyle    = cfgInt(c, "mouthStyle", ST.mouthStyle, 0, 4);
  ST.motion        = cfgInt(c, "motion", ST.motion, 0, 1);
  ST.look          = cfgInt(c, "look", ST.look, 0, 3);
  ST.moves         = cfgInt(c, "moves", ST.moves, 0, 1);
  ST.turn          = cfgInt(c, "turn", ST.turn, 0, 1);
  ST.scoreLook     = cfgInt(c, "scoreLook", ST.scoreLook, 0, 7);
  ST.character     = cfgInt(c, "character", ST.character, 0, 4);
  ST.careFlags     = (cfgInt(c, "careFeed", (ST.careFlags & 1) != 0, 0, 1) ? 1 : 0) | (cfgInt(c, "careClean", (ST.careFlags & 2) != 0, 0, 1) ? 2 : 0) |
                     (cfgInt(c, "careSleep", (ST.careFlags & 4) != 0, 0, 1) ? 4 : 0) | (cfgInt(c, "careTrain", (ST.careFlags & 8) != 0, 0, 1) ? 8 : 0);
  const char* bl = c["blush"] | "";
  if (bl[0] == '#' && strlen(bl) == 7) ST.blushColor = strtoul(bl + 1, nullptr, 16);
  const char* nm = c["name"] | "";
  bool renamed = false;
  if (ST.clockHome) ST.clockOn = true;
  if (nm[0] && strcmp(nm, buddyName) != 0) { strlcpy(buddyName, nm, sizeof(buddyName)); savePrefs(true); renamed = true; memEvent(EV_NAME, 0, 0); }

  applyLooks();
  if (mood != M_ASLEEP) blTarget = BRIGHTNESS;
  if (strcmp(oldTz, ST.tz) != 0) { setenv("TZ", ST.tz, 1); tzset(); }
  if (strcmp(oldLat, ST.lat) != 0 || strcmp(oldLon, ST.lon) != 0) wxForce = true;
  uint32_t now = millis();
  if (ST.waterMin != oldW) nextWater = now + ST.waterMin * 60000UL;
  if (ST.moveMin != oldM)  nextMove  = now + ST.moveMin * 60000UL;
  if (ST.grassMin != oldG) nextGrass = now + ST.grassMin * 60000UL;
  if (fromPhone) { settingsSave(); reportLocal = true; reportDone = false; Con.println("Settings: changed from a phone"); }   // (the relay keeps these)
  else {
    cfgVer = cfgIncomingVer;
    settingsSave();
    Con.printf("Settings: updated from the relay (version %lu)\n", (unsigned long)cfgVer);
  }
  if (renamed) {                                        // a new name! he's delighted
    char b[40]; snprintf(b, sizeof(b), "Call me %s!", buddyName);
    say(b);
    setMood(M_EXCITED, 2500);
    for (int i = 0; i < 6; i++) spawn(P_SPARK, frand(40, 200), frand(30, 110), 0, frand(-12, -4), frand(0.5f, 1.0f), frand(4, 9));
  } else if (!fromPhone) {
    setMood(M_HAPPY, 1500);
    spawn(P_SPARK, 120, 40, 0, -6, 0.6f, 8);
  }
}

void applyConfig() {
  JsonDocument doc;
  if (deserializeJson(doc, cfgJson)) { Con.println("Settings: couldn't read them"); return; }
  cfgApply(doc.as<JsonObject>(), false);
}

// ======================================================== Wi-Fi setup ========
static const char PORTAL_HEAD[] PROGMEM =
  "<!doctype html><meta name=viewport content='width=device-width,initial-scale=1'><title>Desk Buddy</title>"
  "<style>body{font-family:system-ui,sans-serif;background:#0d1114;color:#e8eef2;padding:20px;max-width:420px;margin:auto}"
  "select,input{width:100%;box-sizing:border-box;background:#1e2a33;color:#fff;border:1px solid #2e3d48;border-radius:10px;"
  "padding:12px;font-size:16px;margin:6px 0 14px}button{background:#00b8d4;color:#001318;border:0;border-radius:10px;"
  "padding:12px 18px;font-size:16px;font-weight:600;width:100%}.d{color:#7a8a94;font-size:14px}</style>"
  "<h2>Desk Buddy Wi-Fi</h2>";

void portalPage() {
  int n = WiFi.scanNetworks();
  String h = FPSTR(PORTAL_HEAD);
  h += "<form method=post action=/save><div class=d>Your Wi-Fi network (2.4 GHz)</div><select name=ssid>";
  for (int i = 0; i < n && i < 20; i++) {
    String name = WiFi.SSID(i);
    if (!name.length()) continue;
    name.replace("&", "&amp;"); name.replace("<", "&lt;"); name.replace("'", "&#39;");
    h += "<option value='" + name + "'>" + name + "</option>";
  }
  h += "<option value=''>Other (type it below)</option></select>"
       "<input name=other placeholder='Network name, if not listed'>"
       "<div class=d>Password</div><input name=pass type=password>"
       "<button>Save and connect</button></form>"
       "<p class=d>He'll restart and join your Wi-Fi. If he can't connect, this network comes back after about 2 minutes.</p>";
  portal->send(200, "text/html", h);
  WiFi.scanDelete();
}

void portalSave() {
  String ssid = portal->arg("other");
  if (!ssid.length()) ssid = portal->arg("ssid");
  String pass = portal->arg("pass");
  if (!ssid.length()) { portal->sendHeader("Location", "/", true); portal->send(302, "text/plain", ""); return; }
  prefs.putString("ssid", ssid);
  prefs.putString("pass", pass);
  String h = FPSTR(PORTAL_HEAD);
  h += "<p>Saved. He's restarting and joining <b>" + ssid + "</b>.</p><p class=d>You can rejoin your normal Wi-Fi now.</p>";
  portal->send(200, "text/html", h);
  Con.printf("Wi-Fi: saved %s - restarting\n", ssid.c_str());
  delay(1200);
  ESP.restart();
}

void portalStart(bool automatic) {
  if (portalOn) { portalHideUntil = 0; return; }
  labStop();                                               // (one web page at a time)
  Con.println("Wi-Fi: setup network DeskBuddy-Setup is on (open 192.168.4.1)");
  WiFi.mode(wifiSsid[0] ? WIFI_AP_STA : WIFI_AP);
  WiFi.softAP("DeskBuddy-Setup");
  delay(100);
  dns = new DNSServer();
  dns->start(53, "*", WiFi.softAPIP());
  portal = new WebServer(80);
  portal->on("/", HTTP_GET, portalPage);
  portal->on("/save", HTTP_POST, portalSave);
  portal->onNotFound([]() { portal->sendHeader("Location", "http://192.168.4.1/", true); portal->send(302, "text/plain", ""); });
  portal->begin();
  portalOn = true; portalAuto = automatic; portalHideUntil = 0;
  if (wifiSsid[0]) WiFi.begin(wifiSsid, wifiPass);         // keep trying the saved network too
}

void portalStop() {
  if (!portalOn) return;
  portal->stop(); dns->stop();
  delete portal; delete dns; portal = nullptr; dns = nullptr;
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  portalOn = false;
  Con.println("Wi-Fi: setup network off");
}

// ============================================================== wifi =========
void wifiStart() {
  // The saved network wins. The code's WIFI_SSID is only used to fill it in the first time.
  String ss = prefs.getString("ssid", ""), pw = prefs.getString("pass", "");
  if (!ss.length() && strcmp(WIFI_SSID, "YOUR_WIFI_NAME") != 0 && strlen(WIFI_SSID) > 0) {
    ss = WIFI_SSID; pw = WIFI_PASSWORD;
    prefs.putString("ssid", ss); prefs.putString("pass", pw);
  }
  strlcpy(wifiSsid, ss.c_str(), sizeof(wifiSsid));
  strlcpy(wifiPass, pw.c_str(), sizeof(wifiPass));
  wifiWanted = wifiSsid[0] != 0;
  configTzTime(TIMEZONE, "pool.ntp.org", "time.google.com", "time.cloudflare.com");
  if (!wifiWanted) { Con.println("Wi-Fi: not set up yet"); portalStart(true); return; }
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(wifiSsid, wifiPass);
  wifiStartMs = millis();
  Con.printf("Wi-Fi: connecting to %s...\n", wifiSsid);
}

void wifiUpdate() {
  if (portalOn) { dns->processNextRequest(); portal->handleClient(); }
  if (!wifiWanted) return;
  uint32_t now = millis();
  if (WiFi.status() == WL_CONNECTED) {
    if (!wifiEverOk) { wifiEverOk = true; Con.printf("Wi-Fi: connected (%s)\n", WiFi.localIP().toString().c_str()); }
    if (portalOn && portalAuto) portalStop();             // it found the network by itself
  } else if (!wifiEverOk && !portalOn && !wifiTesting && !wifiUiBusy() && now > 120000) {
    Con.println("Wi-Fi: can't join the saved network - starting the setup network");
    portalStart(true);
  }
  bool ok = clockValid();
  if (ok && !timeOK) {
    timeOK = true;
    Con.printf("Clock synced: %02d:%02d\n", now_tm.tm_hour, now_tm.tm_min);
    lastChimeHour = now_tm.tm_hour;
    if (!firstSeen) { firstSeen = (uint32_t)time(nullptr); prefsDirty = true; }
  }
  if (!portalOn && !wifiTesting && WiFi.status() != WL_CONNECTED && WiFi.getMode() != WIFI_OFF && now - wifiStartMs > 30000 && wifiEverOk) {
    Con.println("Wi-Fi: no luck, trying again in 10 minutes");
    WiFi.disconnect(true); WiFi.mode(WIFI_OFF);
    wifiRetryAt = now + 600000;
  }
  if (WiFi.getMode() == WIFI_OFF && wifiRetryAt && now > wifiRetryAt) {
    wifiRetryAt = 0;
    WiFi.mode(WIFI_STA); WiFi.begin(wifiSsid, wifiPass);
    wifiStartMs = now;
  }
}

// ============================================================ serial =========
void printStatus() {
  Con.printf("Name: %s | mood: %s | energy: %.0f | affection: %.0f | annoyance: %.0f | pets: %lu\n",
                buddyName, MOOD_NAMES[mood], energy, affection, annoyance, (unsigned long)petsTotal);
  Con.printf("Touch: %s | Motion: %s | Wi-Fi: %s | Clock: %s\n",
                touchOK ? "ok" : "missing", imuOK ? "ok" : "missing",
                !wifiWanted ? "off" : (WiFi.status() == WL_CONNECTED ? "connected" : "not connected"),
                timeOK ? "ok" : "none");
}

void handleCommand(String cmd) {
  cmd.trim();
  if (!cmd.length()) return;
  String lower = cmd; lower.toLowerCase();
  if (lower == "help") {
    Con.println("Commands: status | mood <name> | act <name>|random | remind water|move|grass | say <text> | name <new name> | weather | news | scores | updates | relay | msg <text> | focus [stop|test] | page face|weather|music|news|focus | wifi [setup|forget] | settings reset | away | games | pet [fast|grow|sick|reset] | pupils 0-4 | eyes 0-8 | crt 0-2 | settings | memory [backup|restore] | level 0-3 | reset");
    Con.print("Moods: "); for (int i = 0; i < M_COUNT; i++) { Con.print(MOOD_NAMES[i]); Con.print(' '); } Con.println();
  } else if (lower == "status") {
    printStatus();
    Con.println(spText);
  } else if (lower == "speed") {
    Con.println(spText);
  } else if (soulSerial(lower) || lifeSerial(lower)) {
  } else if (lower.startsWith("mood ")) {
    String m = lower.substring(5); m.trim();
    for (int i = 0; i < M_COUNT; i++) if (m == MOOD_NAMES[i]) { setMood((Mood)i, i == M_ASLEEP ? 0 : 6000); Con.printf("Mood -> %s\n", MOOD_NAMES[i]); return; }
    Con.println("Unknown mood. Type help.");
  } else if (lower.startsWith("say ")) {
    say(cmd.substring(4).c_str(), 4000);
  } else if (lower.startsWith("name ")) {
    String n = cmd.substring(5); n.trim();
    if (n.length()) { strncpy(buddyName, n.c_str(), sizeof(buddyName) - 1); buddyName[sizeof(buddyName) - 1] = 0; savePrefs(true);
      char buf[48]; snprintf(buf, sizeof(buf), "Call me %s!", buddyName); say(buf); setMood(M_EXCITED, 2000); }
  } else if (lower == "act" || lower.startsWith("act ")) {
    String a = lower.length() > 3 ? lower.substring(4) : ""; a.trim();
    if (a == "random") { actFinish(); actBegin(pickActivity()); return; }
    for (int i = 1; i < A_COUNT; i++) if (a == ACTS[i].name) { actFinish(); actBegin((Act)i); return; }
    Con.print("Activities: ");
    for (int i = 1; i < A_COUNT; i++) Con.printf("%s (%s)  ", ACTS[i].name, VIBE_NAMES[ACTS[i].vibe]);
    Con.println("\nUse: act <name>  or  act random");
  } else if (lower.startsWith("remind")) {
    String r = lower.substring(6); r.trim();
    if (r == "water") remPush(R_WATER); else if (r == "move") remPush(R_MOVE); else if (r == "grass") remPush(R_GRASS);
    else { Con.println("Use: remind water | remind move | remind grass"); return; }
    Con.printf("Playing the %s reminder\n", r.c_str());
    if (rem) remFinish(false);
  } else if (lower == "imu") {
    Con.printf("accel x=%.2f y=%.2f z=%.2f | tilt x=%.2f y=%.2f | shake=%.2f\n", gx, gy, gz, tiltX, tiltY, shakeLevel);
    Con.println("Tilt the top away from you: tilt y should go negative and the eyes look up.");
  } else if (lower.startsWith("updates")) {
    String arg = cmd.length() > 7 ? cmd.substring(8) : String("");
    arg.trim();
    if (arg.startsWith("url")) { String u = arg.substring(3); u.trim(); updSetBase(u.c_str()); Con.printf("Updates: address now \"%s\"\n", updBase); }
    else if (arg == "check") { updCheckReq = true; Con.println("Updates: checking GitHub..."); }
    else if (arg == "auto on" || arg == "auto off") { updAuto = arg == "auto on"; prefs.putUChar("uauto", updAuto); Con.printf("Updates: auto %s\n", updAuto ? "on" : "off"); }
    else if (arg == "upload") { updOpenPhone(); Con.printf("Updates: open http://%s/ on your phone\n", WiFi.localIP().toString().c_str()); }
    else Con.printf("Updates: version %s | %s | auto %s | from \"%s\"\nUse: updates check | updates auto on|off | updates upload | updates url <address>\n",
                    DESK_BUDDY_VERSION, updStatus, updAuto ? "on" : "off", updBase);
  } else if (lower == "scores") {
    Con.printf("Scores: %d games from %d sports (%s)\n", scN, sportsPicked(), scStatus);
    for (int i = 0; i < scN; i++) Con.printf("  %s: %s %s v %s %s  %s\n", LEAGUES[SC[i].league].label, SC[i].abbr[0], SC[i].score[0], SC[i].score[1], SC[i].abbr[1], SC[i].note);
    if (scPicked) { scForce = true; Con.println("Getting fresh scores..."); }
#if BUDDY_S3
  } else if (lower == "touch") {
    s3Turn = 0; s3Quarter = 0; touchCheckRun();
  } else if (lower == "motion check") {
    movesCheckStart();
  } else if (lower == "motion") {
    movesPrint();
#endif
  } else if (lower == "news") {
    Con.printf("News: %d headlines. Sources:\n%s", rd.newsCount, newsFeeds);
    if (wifiWanted) { newsForce = true; Con.println("Getting fresh headlines..."); }
  } else if (lower == "weather") {
    if (wx.valid) Con.printf("Weather: %d C (feels %d) %s | today %d/%d, rain %d%%, UV %d | updated %lu s ago\n",
                             (int)lroundf(wx.temp), (int)lroundf(wx.feels), wxText(wx.code), (int)lroundf(wx.dMax[0]),
                             (int)lroundf(wx.dMin[0]), wx.dRain[0], (int)lroundf(wx.uv), (unsigned long)((millis() - wx.fetchedAt) / 1000));
    else Con.println("Weather: no data yet");
    if (WEATHER_ON && wifiWanted) { wxForce = true; wxRefreshAt = millis(); Con.println("Refreshing..."); }
    else Con.println("Weather needs Wi-Fi (type: wifi setup)");
  } else if (lower == "page" || lower.startsWith("page ")) {
    String pg = lower.length() > 4 ? lower.substring(5) : ""; pg.trim();
    if (pg == "weather") goPage(PG_WEATHER, -1);
    else if (pg == "music") goPage(PG_MUSIC, -1);
    else if (pg == "news") goPage(PG_NEWS, -1);
    else if (pg == "scores") goPage(PG_SCORES, -1);
    else if (pg == "focus") goPage(PG_FOCUS, 1);
    else if (pg == "play") goPage(PG_PLAY, -1);
    else if (pg == "clock") goPage(PG_CLOCK, -1);
    else if (pg == "timer") goPage(PG_TIMER, -1);
    else if (pg == "care") goPage(PG_CARE, -1);
    else if (pg == "face") goPage(PG_FACE, 1);
    else Con.println("Use: page face | clock | care | play | timer | weather | music | news | focus");
  } else if (lower == "relay") {
    if (!RELAY_ON) Con.println("Relay: off (RELAY_ON 0)");
    else if (!relayIP[0]) Con.println("Relay: not found yet (is it running on the PC, same Wi-Fi?)");
    else Con.printf("Relay: %s:%u %s | %d headlines | Spotify %s%s\n", relayIP, relayPort, rd.ok ? "ok" : "NOT ANSWERING",
                    rd.newsCount, rd.spLinked ? "linked" : "not linked", rd.spActive ? (rd.spPlaying ? ", playing" : ", paused") : "");
  } else if (lower == "focus") {
    pomoToggle();
  } else if (lower == "focus stop") {
    pomoStop();
  } else if (lower == "focus test") {
    pomoTest = !pomoTest;
    Con.printf("Focus test mode %s: times are in %s now (takes effect on the next start)\n", pomoTest ? "ON" : "OFF", pomoTest ? "SECONDS" : "minutes");
  } else if (lower.startsWith("msg ")) {
    msgQueue(cmd.substring(4).c_str(), "Serial");
  } else if (lower == "wifi") {
    Con.printf("Wi-Fi: %s | saved network: %s | setup network: %s\n", WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString().c_str() : "not connected",
               wifiSsid[0] ? wifiSsid : "(none)", portalOn ? "ON (DeskBuddy-Setup)" : "off");
  } else if (lower == "wifi setup") {
    portalStart(false);
  } else if (lower == "wifi forget") {
    prefs.remove("ssid"); prefs.remove("pass");
    Con.println("Wi-Fi forgotten - restarting into setup");
    delay(300); ESP.restart();
  } else if (lower == "settings reset") {
    prefs.remove("cfg"); prefs.remove("cfgl"); prefs.remove("cv");
    Con.println("Settings back to the values in the code - restarting");
    delay(300); ESP.restart();
  } else if (lower.startsWith("pupils ") || lower.startsWith("eyes ") || lower.startsWith("crt ")) {
    int v = lower.substring(lower.indexOf(' ') + 1).toInt();
    if (lower.startsWith("pupils")) ST.pupils = constrain(v, 0, 4);
    else if (lower.startsWith("eyes")) ST.eyeStyle = constrain(v, 0, 8);
    else ST.crt = constrain(v, 0, 2);
    settingsSave(); reportLocal = true; reportDone = false;
    Con.printf("Eyes %u | pupils %u | CRT %u\n", ST.eyeStyle, ST.pupils, ST.crt);
  } else if (lower == "wifi") {
    wifiUiOpen(false);
    Con.println("Opened the Wi-Fi screen on the buddy");
  } else if (lower == "settings") {
    menuOpen(); goPage(PG_CARE, -1);
    Con.println("Opened the settings on the buddy (Care page)");
  } else if (lower == "memory") {
    memPrint();
  } else if (lower == "memory backup") {
    memBackupReq = true; memBackupAt = 0; Con.println("Memory: backing up to the relay...");
  } else if (lower == "memory restore") {
    memWantRestore = true; Con.println("Memory: asking the relay for the backup...");
  } else if (lower.startsWith("level ")) {
    ST.gameLevel = constrain((int)lower.substring(6).toInt(), 0, 3);
    settingsSave(); reportLocal = true; reportDone = false;
    Con.printf("Games: %s\n", GLEVEL_NAMES[ST.gameLevel]);
  } else if (lower == "pet") {
    Con.printf("Pet %s | %s %s | age %.1f active h | hunger %.0f fun %.0f clean %.0f energy %.0f health %.0f | poops %u%s | mistakes %u | tricks %d | %s, %s, %s\n",
               ST.petOn ? "on" : "off", STAGE_NAMES[P.stage], P.stage == ST_ADULT ? FORM_NAMES[P.form] : "", P.ageH, P.hunger, P.fun, P.clean, energy,
               P.health, P.poops, P.sick ? " | SICK" : "", P.mistakes, learnedTricks(), DIFF_NAMES[ST.petDifficulty % 3],
               PACE_NAMES[ST.petPace % 3], GROWTH_NAMES[ST.petGrowth % 3]);
    if (P.calling) Con.printf("He's calling (the \"!\") for: %s\n", petNeedText(petNeed()));
  } else if (lower == "pet fast") {
    petSpeed = (petSpeed > 1) ? 1 : 60;
    Con.printf("Pet time: %s\n", petSpeed > 1 ? "FAST (1 minute = 1 hour)" : "normal");
  } else if (lower == "pet grow") {
    if (P.stage < ST_ADULT) { P.stageH = 999; Con.println("Growing up now..."); }
  } else if (lower == "pet sick") {
    P.sick = true; say("I feel all wobbly.");
  } else if (lower == "pet reset") {
    petFresh(true); petSave(); Con.println("A new egg!");
  } else if (lower == "games") {
    Con.printf("Games played: %lu | best snacks: %u | best hide streak: %u | rock-paper-scissors: you %u, me %u | affection %.0f\n",
               (unsigned long)gamesPlayed, bestSnack, bestHide, rpsWins, rpsLosses, affection);
  } else if (lower == "away") {
    Con.printf("Presence: %s | PC known: %s, idle %lus, locked: %s | presence %s\n", away ? "away" : "here", pcKnown ? "yes" : "no",
               (unsigned long)pcIdle, pcLock ? "yes" : "no", ST.presence ? "on" : "off");
  } else if (lower == "reset") {
    prefs.clear();
    affection = 50; petsTotal = 0; firstSeen = 0;
    strncpy(buddyName, BUDDY_NAME, sizeof(buddyName) - 1);
    Con.println("Memory wiped. Hello again, stranger.");
    say("Who are you? Hi!"); setMood(M_SURPRISED, 1500);
  } else {
    Con.println("Unknown command. Type help.");
  }
}

void serialUpdate() {
  // Works with any line-ending setting: a command runs on Enter, or after a short pause.
  static uint32_t lastChar = 0;
  while (Con.available()) {
    char c = Con.read();
    lastChar = millis();
    if (c == '\n' || c == '\r') {
      serialLine.trim();
      if (serialLine.length()) { Con.printf("> %s\n", serialLine.c_str()); handleCommand(serialLine); }
      serialLine = "";
    } else if (serialLine.length() < 80) serialLine += c;
  }
  if (serialLine.length() && millis() - lastChar > 600) {
    serialLine.trim();
    Con.printf("> %s\n", serialLine.c_str());
    handleCommand(serialLine);
    serialLine = "";
  }
}

// ============================================================== setup ========
// Start-up progress, so a freeze shows up in the serial monitor.
// ---- small jobs that need to know about everything else
bool sportsUiShowing() { return careMode == CM_SPORTS; }
int sportsPicked() { int n = 0; for (int i = 0; i < LEAGUE_COUNT; i++) n += scPicked >> i & 1; return n; }
void scoresPageOpened() {
  scShownAt = millis();
  for (int i = 0; i < LEAGUE_COUNT; i++)                    // live games: refresh within half a minute of looking
    if (scRun[i].nextAt && (int32_t)(scRun[i].nextAt - millis()) > 30000)
      for (int k = 0; k < scN; k++) if (SC[k].league == i && SC[k].state == GS_LIVE) scRun[i].nextAt = millis() + 1000;
}
const char* batteryText(char* buf, size_t n) {
#if BUDDY_S3
  if (batPct < 0) return "Not fitted";
  snprintf(buf, n, !batUsb ? "%d%%" : !batGentle ? "%d%% no charge" : batTemp > 0 ? "%d%% too warm" : batTemp < 0 ? "%d%% too cold" : "%d%% (USB)", batPct);
  return buf;
#else
  (void)buf; (void)n;
  return "USB only";
#endif
}

#if BUDDY_S3
void batteryBrain(uint32_t now) {
  static uint32_t nextMoan = 0;
  batteryUpdate(now);
  if (batPct >= 0 && batPct <= 15 && !batUsb && now > nextMoan) {
    nextMoan = now + 10 * 60000UL;
    setMood(M_SLEEPY, 4000);
    char b[40]; snprintf(b, sizeof(b), "Battery's at %d%%...", batPct);
    say(b, 5000); sayForced = true;
  }
}

// First start on the S3: "tap the dot". One tap shows which way round the touch panel is, and it's saved.
void touchCheckRun() {
  if (!touchOK) return;
  setBacklight(200);
  uint32_t until = millis() + 60000;
  int16_t x, y;
  while (s3TouchRaw(x, y) && millis() < until) delay(20);
  bool got = false;
  while (!got && millis() < until) {
    float t = millis() / 1000.0f;
    spr.fillSprite(COL_BG);
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(COL_TEXT); spr.drawString("Tap the dot", 90, 120, 4);
    spr.setTextColor(COL_DIM);  spr.drawString("so I know which way is up", 110, 150, 2);
    spr.fillSmoothCircle(200, 95, 13 + 3 * sinf(t * 5), COL_GOLD, COL_BG);
    spr.pushSprite(0, 0);
    got = s3TouchRaw(x, y);
    delay(15);
  }
  if (!got) { Con.println("Touch check: no tap, asking again next start"); return; }
  touchFlip = s3FlipFromTap(x, y);
  prefs.putUChar("tflip", touchFlip);
  Con.printf("Touch check: tapped at raw %d,%d -> setting %u\n", x, y, touchFlip);
  while (s3TouchRaw(x, y)) delay(20);
}
void touchCheckLoad() {
  if (prefs.isKey("tflip")) touchFlip = prefs.getUChar("tflip", 0);
  else touchCheckRun();
}
#endif

void bootStep(const char* what) { Con.printf("[boot] %s\n", what); delay(60); }

void setup() {
  Con.begin(115200);
#if BUDDY_S3
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, 400000);
  chargeGentle();                                         // the battery before anything else: see board_s3.h
#endif
  delay(1200);                       // give the serial monitor time to catch up
  bootStep("serial ok");
  randomSeed(esp_random());
  Con.printf("\n=== Desk Buddy %s ===\n", DESK_BUDDY_VERSION);
#if BUDDY_S3
  Con.printf("Board: Waveshare AMOLED %s\n", s3Is175C() ? "1.75C" : "1.75");
#endif

  bootStep("starting screen");
#if !BUDDY_S3
  pinMode(PIN_LCD_BL, OUTPUT); digitalWrite(PIN_LCD_BL, HIGH);
#endif
  tft.init();
  bootStep("screen ok");
  tft.setRotation(SCREEN_ROTATION);
  tft.fillScreen(COL_BG);

#if BUDDY_S3
  // (no backlight on an AMOLED)
#elif defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_LCD_BL, 5000, 8);
#else
  ledcSetup(0, 5000, 8);
  ledcAttachPin(PIN_LCD_BL, 0);
#endif
  setBacklight(0);
  bootStep("backlight ok");

#if !BUDDY_S3
  canvasCreate(false);                 // the full-screen frame buffer (the S3's is made with its screen)
  if (canvasSlim) Con.println("Low memory: using 8-bit colour");
#endif
  Con.printf("Board: %s\n", BOARD_NAME);

  Con.printf("[boot] frame buffer %s (%d-bit), free RAM %u, PSRAM %u\n",
                spr.created() ? "ok" : "FAILED", spr.getColorDepth(), (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getPsramSize());
  delay(60);
  bootStep("starting touch + motion");
#if !BUDDY_S3
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, 400000);           // (the S3 did this first thing)
#endif
  touchInit();
#if BUDDY_S3
  pinMode(PIN_TP_INT, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(PIN_TP_INT), tpISR, FALLING);
#endif
  imuInit();

  bootStep("loading memory");
  prefs.begin("buddy", false);
  relaySeen = prefs.getBool("relay", false);
  newsLoadFeeds();
  updLoad();
  scLoad();
  eyesLoad();
#if BUDDY_S3
  touchCheckLoad();
  if (prefs.getBytesLength("imuoff") == sizeof(imuOff)) prefs.getBytes("imuoff", imuOff, sizeof(imuOff));
  movesLoad();
#endif
  affection = prefs.getFloat("aff", 50);
  petsTotal = prefs.getUInt("pets", 0);
  firstSeen = prefs.getUInt("first", 0);
  bool firstBoot = !prefs.isKey("name");
  String n = prefs.getString("name", BUDDY_NAME);
  strncpy(buddyName, n.c_str(), sizeof(buddyName) - 1);
  if (firstBoot) savePrefs(true);

  settingsLoad();
  if (homePage() != PG_FACE) { page = pageFrom = homePage(); }   // start on the clock if it's the home screen
  gamesLoad();
  petLoad();
  memLoad();
  soulLoad();
  lifeLoad();
  memTokSeen = MEM.restoreTok;
  memWantRestore = memFresh && firstBoot;                   // a brand-new or wiped board: ask the relay for his memories
  bootStep(FW_MARK);
  bootStep("wifi");
  wifiStart();
#if BUDDY_S3
  if (wifiWanted) xTaskCreatePinnedToCore(netTask, "net", 12288, nullptr, 1, nullptr, 0);      // on the other core, so fetching news never makes him stutter
#else
  if (wifiWanted) xTaskCreate(netTask, "net", 12288, nullptr, 1, nullptr);   // (bigger: reading https news feeds)
#endif

  face = PRESETS[M_ASLEEP];
  lastInteraction = millis();
  nextBlink = millis() + 2500;
  nextIdleAct = millis() + 8000;

  // wake-up greeting
  setMood(M_SURPRISED, 900);
  queueMood(M_HAPPY, 2500);
  if (firstBoot) { char buf[48]; snprintf(buf, sizeof(buf), "Hi! I'm %s!", buddyName); say(buf, 3500); }
  else say(PICK(SAY_GREET));

  bootStep("ready - Desk Buddy is running");
  printStatus();
  Con.println("Type help for commands.");
  lastFrame = lastSense = millis();
  nextWater = millis() + WATER_EVERY_MIN * 60000UL;
  nextMove  = millis() + MOVE_EVERY_MIN  * 60000UL;
  nextGrass = millis() + GRASS_EVERY_MIN * 60000UL;
}

// =============================================================== loop ========
void loop() {
  if (updating) {                                  // an update is coming: nothing else happens, hands off the screen
    if (memBackupReq && !memOutReady) { memBackupReq = false; memBuildBackup(); }   // (except saving his memories first)
    delay(50);
    return;
  }
  uint32_t now = millis();
  updIdleOk = pomo == PO_IDLE && game == G_NONE && !wifiUiBusy() && !timerAlarm() &&
              (page == PG_FACE || page == PG_CLOCK) && now - lastInteraction > 120000;   // fine to install an update now

  if (now - lastSense >= 20) {               // sensors at 50 Hz
    float sdt = (now - lastSense) / 1000.0f;
    lastSense = now;
    const uint32_t t = micros();
    touchUpdate();
    imuUpdate(sdt);
    spIO += micros() - t;
  }

  if (now - lastFrame >= FRAME_MS) {
    const uint32_t drawT = micros();
    float dt = min(0.1f, (now - lastFrame) / 1000.0f);
    lastFrame = now;
    if (timeOK) getLocalTime(&now_tm, 0);
    brainUpdate(dt);
    menuTry(true); animate(dt); menuTry(false);             // (trying a look on: he moves in that style)
    render();
    speedNote(micros() - drawT);
  }

  const uint32_t restT = micros();
  canvasBrain(now);
  quickBrain();
#if BUDDY_S3
  batteryBrain(now);
  sndBrain(now); memoBrain(now); hwBrain(now);
#endif
  wifiUpdate();
  labBrain();
  menuBrain(now);
  if (cfgPending) { applyConfig(); cfgPending = false; }
  if (memInReady) {                                         // his memories came back from the relay
    MEM.restoreTok = max(MEM.restoreTok, (uint32_t)memRestoreTok);
    memTokSeen = memRestoreTok;
    memApplyRestore();
    free(memIn); memIn = nullptr;
    memWantRestore = false;
    memInReady = false;
  }
  if (wxNewData) { wxNewData = false; wx = wxIncoming; onWeatherUpdate(); }
  if (rdNewData) { rdNewData = false; rd = rdIncoming; onRelayUpdate(); }
  serialUpdate();
  if (prefsDirty && now - lastSave > 120000) savePrefs();
  static uint32_t lastAlive = 0;
  if (now - lastAlive > 15000) {
    lastAlive = now;
    Con.printf("[alive] mood: %s, free memory %u (biggest piece %u)\n", MOOD_NAMES[mood], (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
    Con.println(spText);
  }
  spRest += micros() - restT;
  delay(1);
}
