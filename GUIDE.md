# Desk Buddy 3.7.1: install and update guide

**Already have a Buddy?** Go to **"Updating"** just below.
**Setting up from nothing?** Skip to **"Full install"**.
**Got the new Waveshare S3 board?** Go to **"Setting up the S3 board"**.

---

## Updating

**From now on he does it himself.** New versions are built and put out automatically. He looks every 6 hours and installs a new one
when he's idle. You don't need the Arduino IDE, GitHub Desktop or your PC.

- **To get it now:** on Buddy, Settings > **Updates** > **Check now**.
- **To choose when:** turn **Auto updates** off there, and use **Check now** when you're ready.

### If "Check now" fails (likely on 2.7, which can run short of memory)
Do this once, and he'll manage by himself after that.

**From your phone:**
1. Open https://github.com/TheColourPurple29/desk-buddy-updates and tap **docs**, **firmware**, then **c3**.
2. Tap the file starting **Desk_Buddy_C3-**, then the **download** button.
3. On Buddy: Settings > **Updates** > **Upload from phone**. Open the address he shows, choose that file, and tap **Upload**.

**Or by USB, from Chrome or Edge on your PC:** open https://thecolourpurple29.github.io/desk-buddy-updates/ and follow the steps.
**Leave "Erase device" unticked**, or his memories go.

**You should see:** System > Updates shows **3.7.1**, and the Care page has Buddy in his room with rings all round him. His age,
tricks, settings, memories and best scores are all kept. If he's grown up, he'll be wearing his new look.

**Skipped a version?** That's fine, 3.7.1 has everything in it. Each version has its own section below.

**On something older than 2.7?** Use the USB way above.

---

## New in 3.7.1: gentle charging (S3 board only)

**Install this before you plug in a battery.** Buddy now sets the charging speed himself, and checks it every 20 seconds:

- **300 mA, stopping at 4.2 V.** An empty 1200 mAh battery takes very roughly 5 hours, or longer while he's awake.
- **He watches the temperature** with the board's own sensor, and charging waits below 0 C or above 45 C.
- If he can't set it, he turns charging off, and Settings > System > **Battery** says **no charge**.

**What to buy:** a 3.7 V LiPo that charges to 4.2 V (not 4.35 V), with a built-in protection circuit, **at least 1000 mAh**, and an
MX1.25 2-pin plug. Never fit a smaller one. Check with a multimeter that the plug's + meets the board's + before you connect it.

## New in 3.7: volume and brightness in one place

**Swipe down from the top edge** of any page. (Not while you're in a game: swipes belong to the game.) It's also the first line in
Settings > System.

- **Left edge:** slide a finger along it for brightness. The screen changes as you go.
- **Right edge:** the same for volume. He makes a small sound when you let go, so you can judge it. (S3 only: the C3 board has no speaker.)
- **Tap the speaker** for silence, and tap it again to go back.
- **To close:** tap his face, swipe up, or leave it for six seconds.

## New in 3.6.1: quicker on the S3

- **Less work for each picture:** his glow and all the thick lines are drawn a faster way. He looks the same.
- **Less waiting:** he only asks the touch screen for news when it has some, instead of 50 times a second.
- **The Speed test says where the time goes:** a small line under the score, in thousandths of a second. If he's still slow,
  a photo of that line shows what to fix next.

## New in 3.6: voice memos and a hardware check (S3 board only)

The older round C3 board has no speaker, microphone or motion sensor, so nothing changes there.

### Voice memos
Swipe to the **Memos** page. It looks like a little tape deck.

1. Tap the big **red button** and talk. Buddy listens while the tape turns.
2. Tap it again to stop. It's saved straight away, and swiping away saves it too.
3. Tap the **list button** to see your memos. Tap one to play it, and tap again to pause.
4. To delete one, play it, tap the **bin**, then say yes.

- He keeps up to 60 memos, about 20 minutes altogether, and up to 5 minutes each.
- They stay on Buddy. Nothing is sent to the internet.

**To save or name them on your phone:** tap the **phone button** on the Memos page and scan the code. Your phone needs to be on
the same Wi-Fi. For the next 15 minutes you can play, download, rename and delete them there. **Anyone on your Wi-Fi could open
that page during those 15 minutes**, and then it locks again.

### Hardware check: "How am I working?"
Go to Settings > System > **Hardware check**. Tap **Check all** to go through everything, or tap one part to test it:

| Test | What you do |
|---|---|
| **Screen** | Look for dots that are stuck, or colours that look wrong |
| **Touch** | Rub out all the spots with your finger |
| **Motion** | Sit him flat and still to set his level, then tip him to try it |
| **Speaker** | Listen to a tune and set the volume |
| **Microphone** | Watch the bars move as you talk, then hear yourself played back |
| **Battery** | See whether he can find one, and how full it is |
| **Wi-Fi** | See how strong the signal is where he sits |
| **Speed** | See how many pictures a second he manages |

## New in 3.5.2: faster on the S3

- **Smoother on the S3 board:** he now redraws and sends only the parts of the screen that changed, and the second half of
  the chip handles the screen and Wi-Fi, so news and weather don't make him stutter.
- **No more "Looking for your PC":** the Music page and the PC settings only appear once he has found the relay on your PC.
  If you use the relay, they come back by themselves.
- **Both S3 boards work:** the standard 1.75 and the 1.75C.
- **Serial Monitor:** type `speed` to see how many pictures a second he manages.

## New in 3.5: the pet makeover, and a life of his own

### The new Care page
Swipe to it as before. Buddy is in his room in the middle, and everything is **one tap** away.

| Tap | What it does |
|---|---|
| **Ramen** (top) | Opens the kitchen, to choose his food. The ring shows how full he is |
| **Ball** (right) | Opens the games. The ring shows how much fun he's had |
| **Duck** (bottom) | Washes him **and** tidies up any mess. The ring shows how clean he is |
| **Moon** (left) | Lights off, or back on. The ring shows his energy |
| **Wand** | Teach him a trick (from the Kid stage) |
| **Medicine box** | Lights up only when he's poorly |
| **Book** | His shelf: your **Memories**, his **Diary**, and what he **Likes** |
| **Cog** | Settings. Holding anywhere on the page still works too |
| **Buddy himself** | His card: age, weight, and a star for every trick |

Green rings are fine, orange is getting low, and a pulsing red one needs you now.

### Feeding him
1. Tap the **ramen**, or the food he's thinking about.
2. Pick one of six: **ramen, roast, greens** (meals), or **apple, donut, cookie** (treats).

He has a favourite, and one he can't stand. Once you've found them out, they're marked with a heart and a frown.

### What else looks different
- **A thought bubble replaces the yellow "!".** He pictures what he needs. Tap the bubble to go straight there.
- **Bath, medicine, bedtime, messes and being poorly** each have their own scene. At bedtime the picture fades right down after
  a minute and a half.
- **Tricks are on a stage.** Tap **Yes!** or **Nope**. When he's learned one he gets a medal.
- **Growing up:** a new egg, hatching, and a look for each age. The five grown-ups are now easy to tell apart. If you've chosen
  an **Accessory**, he wears that instead (Star keeps his stars).
- **The egg gives you a clue:** dots for shy, stripes for cheeky, clouds for dreamy, zigzags for bold.

### His projects
He makes things, one at a time: a **sunflower** (called Kevin), then the **ukulele**, then a **card tower**. Each takes
about a week, with a few quiet days in between.

- He'll show you every hour or two. You'll also see it in his room.
- **Tap the sunflower** while he's showing you, to help water it.
- **Don't tap the card tower.** On the S3, don't knock on the desk either.
- Projects only move on days you're together, so you can't lose one by being away.
- The ukulele is silent for now. You'll see the notes, and hear them once the S3 has sound.
- He needs to know the date, so he needs Wi-Fi.

### His diary
Care page > **book** > **Diary**. He writes about what really happened that day. Tap the right side for older pages, the left for
newer ones, and hold to go back. It keeps the last 30 pages, and the relay backs them up if you use it.

### What he likes
A favourite food, game, weather and colour, and one silly thing he's afraid of. They're picked once and never change, even after
updates. You find them out by being with him. They're under **Likes** on his shelf, and on your phone under **Pet**.

### Jokes between you
Now and then he brings up something that really happened: your usual move in Rock Paper Scissors, your best Cake Stack, the
time you dropped him. It's a couple a week at most.

### To try things without waiting
Type these in the Serial Monitor: `life` (how he's getting on), `life show` (what he's making), `life next` (a day together
passes), `life joke`, `life fear`. The simulator has buttons for all of it on its **Pet** tab.

---

## New in 3.4: a character of his own

### Who he is
He leans one of four ways, and it changes how he looks, moves, reacts and talks.

| Character | What he's like |
|---|---|
| **Shy** | Hides first, then warms up. Speaks softly |
| **Cheeky** | Teases, winks, and wants the last word |
| **Dreamy** | Slow to notice, and half somewhere else |
| **Bold** | Big reactions, right up at the glass |

- **He grows into it.** Playing games makes him cheekier. Focus sessions together make him dreamier. Pets, and cheering him
  up, make him braver. Poking him until he snaps makes him shyer. It takes weeks, so one bad day won't change him.
- **Your Buddy starts from how you've treated him so far.** A newly hatched one is born leaning one way.
- **To see who he is:** Care page > **book** > **Memories**, then tap the right side once.
- **To choose instead:** Care page > **Settings** > **Pet** > **Character**. Tap a picture to see how he'd say hello, then
  **Keep**. On your phone it's at the top of **Pet**. **Let him grow** puts it back.

### Feelings that last
Some things stay with him for a while, always for a real reason: your team won, he beat you three times in a row, you gave
him lots of pets, you dropped him (S3 board).

1. **Yellow dots** at the top right mean something's on his mind.
2. **Tap the dots.** He tells you what happened.
3. If he's low, choose **Cheer up** or **Not now**. "Not now" is fine.

- Low moods fade by themselves, two hours at most. Good ones last up to four.
- Petting him three times cheers him up too.
- He won't sulk because you were busy or away. The old "I miss you" lines are gone.

### New expressions
Embarrassed, trying not to laugh, sulking, proud, fibbing (give him a treat, then wait), hesitating, fighting sleep, sorry,
touched, nervous, relieved, and "wasn't me".

### Speech bubbles are on now
He has more to say, so this version switches them on. When he's on his own he only mutters every few minutes. **To turn them
off:** Settings > **Focus** > **Speech bubbles**. You'll still see it all on his face, and he still answers when you tap the
yellow dots.

**In the simulator:** the **Pages** tab has buttons for his character, for what happens, and for each feeling.

---

## New in 3.3: six new games

They come first on the Play page. The other nine are still there: use the arrows.

| Game | How to play |
|---|---|
| **Loop the Loop** | Buddy runs around the rim. **Tap** to hop to the planet, and tap again to hop back. Miss the spikes, grab the stars. He gets faster and faster. |
| **Hit for Six** | **Tap** when the ball meets the green ring. Spot on is six, close is four, then two and one. Miss and you're bowled. 12 balls, 3 wickets. Some balls swing, and some are slower than they look. |
| **Footy Flick** | **Flick the ball** up through the two big sticks. Slide slowly and dots show your line, but not what the wind will do. The yellow arrow shows the wind: aim the other way. 10 kicks. Goals in a row count double, then triple. |
| **Cake Stack** | **Tap** to drop each layer. Anything hanging over gets sliced off. Three perfect drops in a row and the cake starts growing back. |
| **Four in a Row** | **Slide** along the board to choose, and **lift** to drop. Get four in a line before Buddy does. You take turns going first. |
| **Marble Maze** (S3 board only) | **Tip Buddy** to roll to the star without falling down the holes. You have 75 seconds, plus a few more for each star. After two stars the mazes get smaller and trickier. |

- **To leave a game:** hold your finger down. In **Four in a Row**, hold on Buddy at the bottom. In **Marble Maze** and
  **Buddy Run**, swipe sideways.
- **Marble Maze** starts from however you're holding him, flat or upright. Hold still during the 3, 2, 1. His screen stops
  turning while you play. If the sensor isn't found, lead the marble with your finger.
- All six follow your difficulty setting and are kept in his backup. When he asks for a game, it can be one of these.
- **In the simulator**, start any game from the **Pages** tab. For Marble Maze, hold the mouse button and lead the marble.

---

## New in 3.2: real scoreboards, and games with Buddy in them

### Scoreboards
**Change it:** Care page > **Settings** > **Play** > **Scoreboard**. You see them all as pictures. Tap one to try it with
your own game on it, then **Keep**. On your phone it's under **Scores and news**.

| Scoreboard | What it's like |
|---|---|
| **Match sport** (the new default) | Picks one of the boards below to suit each game |
| **Stadium lights** | Coloured lamps and a rolling message. For AFL, NFL and baseball |
| **Flip board** | Numbers flip over when the score changes. For soccer |
| **Village green** | Hung number plates, with Buddy on the roof. For cricket: runs, wickets, overs, and what's needed to win |
| **TV broadcast** | Team colours in front of a full crowd. For rugby league and union |
| **Gym board** | Red numbers and a big clock. An arrow shows who's ahead. For basketball and ice hockey |
| **Green screen** | An 80s terminal, with bars for the scores |
| **Simple** | The plain one from before, with every game rolling along the bottom |

- The boards use **each team's real colours** when the score feed gives them. If two are too alike, one team gets its other colour.
- **My sports** is the small button at the bottom. Tapping the sides and holding a game work as before.

### When your team scores
**Hold a game** and tap your team first, if you haven't. Then, when they score, Buddy takes over the screen for a few
seconds: goal umpire flags for AFL, flying stumps, a try, a goal in the net, arms up for a touchdown. **Tap** to skip it.

- It happens on his face, clock and scores pages. Not during a focus session, a game or while he's asleep.
- **Cricket** is for wickets your team takes. The score feed doesn't say when somebody hits a six.
- **Basketball** is for taking the lead, because the score never stops moving.
- When your team **wins**, he gets the cup out.

### The games
The rules you know, with new scenes and Buddy in all of them.

- **Choosing:** four pictures at a time. Tap one to see how to play, then tap **Play**. The arrows show more, and the
  button at the bottom changes how hard they are.
- **Fast games start with 3, 2, 1.**
- **At the end:** one to three stars, and **Again** or **Games**.

| Game | What's changed |
|---|---|
| **Snack Attack** | He watches the food and opens wide. Four in a row counts **double**, eight counts **triple**. Golden cookies are worth 3. Chillies, or letting food drift away, end the streak |
| **Hide and seek** | On a stage. If you wait more than 5 seconds at the end, his lid lifts for a moment |
| **Rock paper scissors** | You face him across the screen |
| **20 Questions** | He asks you himself. Tap him for **not sure** |
| **Noughts and crosses** | Three marks each: your fourth rubs out your first. The faint one is next to go. So it hardly ever ends in a draw |
| **Buddy Run** | A tap is a hop, and **holding jumps higher**. Five coins give you double points for 8 seconds. Day turns to night as you run |
| **Buddy Says** | Each colour has its own shape, so you don't need to tell the colours apart |
| **Bug Bop** | Gold bugs are worth 3. Bugs in helmets take two bops. Streaks work here too |
| **Pairs** | Three card packs: Buddies, Snacks and Sky. A different one each time |

### Fixed: his needs on "Desk time"
On the usual pet pace, **Desk time**, his daytime clock wasn't being set properly in versions 1.7 to 3.1. He may have stayed
full, clean or young for longer than he should. From 3.2 he gets hungry and grows as this guide says, so expect him to
ask for things more often. Too much? Settings > **Pet** > **Pace** > **Slow**.

---

## New in 3.1: new looks, and he feels it when you move him

### His look
**Change it:** Care page > **Settings** > **Looks** > **Look**. You see all four as pictures. Tap one to try it on, then
**Keep**. On your phone it's the first tab under **Looks**.

| Look | What it's like |
|---|---|
| **Glass** (the new default) | Glossy eyes with a soft shine and a window's reflection |
| **Hologram** | Fine lines through them, like a projection. His cheeks are three quick strokes |
| **Storybook** | Whites, coloured irises, eyelids that close, and eyebrows |
| **Original** | How he looked up to 3.0 |

- Your eye style, colour, pupils, mouth and accessory all still work, on every look.
- His **cheeks** are lower now and always behind his eyes, so they can't cover them.
- He has more in his face: a real grin, an open mouth with a tongue, eyebrows when he's surprised, cross or sad, and
  a tear when he's sad.
- Both boards get this. The glow around his eyes is only on the S3.

### When you move him (S3 board only)
The C3 has no motion sensor, so this waits for the S3. You can try it now in the simulator, on the **Move** tab.

| What you do | What he does |
|---|---|
| **Tilt him** | Slides to the low side and leans to stay level |
| **Turn him upside down** | Hangs there going red, then flips himself the right way up after about 4 seconds |
| **Lay him on his side** | Turns to stay upright. Leave him about a minute and it's bedtime |
| **Pick him up** | "Up we go!", and a little bounce when you put him down |
| **Shake him** | His eyes rattle, then spin. Do it again within 20 seconds and he's cross |
| **Drop him** (somewhere soft!) | Yells on the way down. A soft catch gets a thank you |
| **Lay him face down** | Lights out, and he sleeps. Lift him and he peeks out first |
| **Knock on the desk** | Looks up. If he's asleep one eye opens, and a second knock wakes him |

**His whole screen turns with him**, menus and clock included, and touches turn too.

**Switch it off:** Settings > **System** has **Feels movement** and **Screen turns**. They're on the phone page as well.

**If he's too jumpy, or doesn't notice things:** type `motion` in the Serial Monitor while you move him, and send me what
it says. The numbers to change are together at the top of `moves.h`.

---

## New in 3.0: a new settings menu, and all of it on your phone

### Settings on Buddy
**Get there:** swipe to the Care page. The cog comes first now: tap it. (Holding anywhere on that page still works.)

| Group | What's in it |
|---|---|
| **Looks** | Look (3.1), eye lab, eye colour and style, pupils, mouth, movement, background, accessory, old TV effect |
| **Pet** | Pet mode, name, character (3.4), difficulty, pace, growing up, what he needs, start over |
| **Focus** | Focus and break lengths, water, move and grass reminders, speech bubbles |
| **Clock** | The clock page, its style, weather, 24-hour time, stopwatch page |
| **Play** | My sports, scoreboard (3.2), game level |
| **System** | Wi-Fi, updates, brightness (and battery on the S3) |

- **Tap** a row to change it. Switches flip straight away. Numbers open a screen with **-**, **+** and **Done**.
- The **arrows**, or a **swipe**, show more rows.
- Tap the **title** to go back. **Holding** anywhere also goes back one step, without saving.

### See it before you pick it
Anything about how he looks shows **pictures of every choice**, drawn by Buddy himself. The one in use is outlined.

1. Tap a picture to **try it on**. It shows large, with the rest of his look, and the arrows step through the others.
2. **Keep** saves it. **Back** leaves him as he was. Tap the preview to see it full size, and tap again to return.

### Settings on your phone
1. Tap **Phone** in the middle of the ring, or the phone button at the bottom of any group.
2. **Scan the code** with a phone on the **same Wi-Fi** as him. The same group opens on your phone.
3. Most settings save as you change them. In **Looks** and **Clock** you try things out first, then tap **Send to Buddy**.

Everything is there, including settings that used to need the PC: brightness, reminders, sleepy hours, cheek colour,
weather place and time zone, how long headlines show, and **your news sources**. To add one, type a topic
(like *Fremantle Dockers*) or paste a feed address. It shows how many stories he found.

**Save the page to your phone's home screen** if you use it a lot. It's at the address under the code. (The address can
change if your router restarts: scan again if the page stops opening.)

**What it can't do:** change Wi-Fi, install updates or start him over. Those stay on Buddy's own screen, because anyone
on your Wi-Fi could open this page.

**Using the PC relay as well?** News sources you change on the phone stay, until you next change the list on the PC.

**If the page doesn't open:** check the phone is on the same Wi-Fi, not mobile data or a guest network. The page is
closed while "Upload from phone" is open. If it says he didn't answer, he's probably fetching news: try again in a few seconds.

---

## New in 2.9: new eyes, and the eye lab

### Tune his eyes from your phone
1. On Buddy: Settings > **Looks** > **Eye lab**. He shows a code. (Or on your phone: Looks > **Fine-tune how his eyes move**.)
2. **Scan it** with a phone on the **same Wi-Fi** as him. (Or type the address under the code into any browser.)
3. His current look is on the left, yours is on the right. Pick moods, drag a finger on either face, move the sliders.
4. Tap **Send to Buddy**. He changes straight away, shows it off, and keeps it after a restart.

The page comes from Buddy himself, so the PC, the relay and the internet aren't needed.

| Tab | What's in it |
|---|---|
| **Motion** | Glance speed, bounce, squash, eye lag |
| **Acting** | How sharply moods snap in, wind-up, blink speed, how much his head turns |
| **Look** | Glow (S3 only), gradient, shine, eyelid curve |
| **Eyes** | Shape, pupils, mouth, and any colour you like |

**Gentle**, **Lively** and **Cartoon** (bottom left) are starting points. **Undo** steps back.

Shape, pupils, mouth and colour are the same settings as on his own Settings screen and the relay page, so changing them in one place changes them everywhere.
The page can only change his looks. Wi-Fi details and updates can't be reached from it.

### What's different about his eyes
- They glide instead of stepping from pixel to pixel, and their edges are smooth, eyelids included.
- Each eye has its own spring. The one on the side he turns to goes first, and they squash and wobble as they stop.
- Moods happen in order: eyelids, then eyes, then mouth, with a small wind-up first.
- Blinks shut fast and open slowly.
- Light and shade on the eyes, with a highlight that shifts as he looks around. On the S3, a soft glow too.

Prefer him calmer? Settings > **Movement** > **Classic** turns the springs off. Sending from the eye lab turns them back on.

**If the page doesn't open:** check the phone is on the same Wi-Fi (not mobile data, not a guest network). While
"Upload from phone" is open, the eye lab is closed: only one page at a time. If Send says he didn't answer, he's
probably fetching news. Try again in a few seconds.

---

## New in 2.8: live scores, and ready for the S3

### Scores page
Swipe to it, just after the news. The first time, tap it to pick your sports.

- **The games roll by** every 7 seconds: live games first, then your teams, then whatever is closest to now. A ticker
  with every game runs along underneath (from 3.2, on the **Simple** scoreboard).
- **Tap the right side** for the next game, **the left side** for the one before.
- **Tap "My sports"** at the bottom to change your sports. It's also in Settings > **Play** > **My sports**.
- **Start times** are in Buddy's own time zone.
- **How fresh:** live games refresh every 30 seconds while you're on this page and every minute otherwise. When
  nothing is on he checks every 20 minutes, and again when a game is about to start.
- While a game is live he stays on this page for 10 minutes before going back to his face.

**Sports to choose from:** AFL, NRL, Big Bash, world cricket, A-League, NBL, Super Rugby, NFL, college football, NBA,
MLB, NHL, Premier League, Champions League, MLS. Tick as many as you like. It's all saved on Buddy: no PC, relay or
re-uploading.

### Cheer for a team
**Hold a game**, then tap your team. It turns green. If Buddy is on his face or clock when something happens, he reacts:
excited when they score, sad when the others do, and he tells you when the game starts and how it ended. (3.2 adds celebrations: see near the top.) He keeps quiet during a focus session or while he's asleep.

### Ticker on his face
When a picked sport has a live game, the scores run along the bottom of his face. Turn it off on the last page of
**My sports** ("Live ticker on face").

### News and updates that don't give up
Buddy used to refuse a secure connection unless he had 36 KB of memory free in one piece, which the C3 often doesn't.
Now he needs far less, and if he's still short he switches to a lighter screen for a few seconds (colours may look a
little flatter) and tries again. Updates from GitHub also free the screen's memory first. If something still fails,
the News and Scores pages show the reason under the message.

### One sketch, two boards
The same sketch now builds for the C3 and the Waveshare S3. Pick the board in **Tools > Board** and it does the rest.

### Where the scores come from
ESPN's public scoreboard, the one its own website uses. It's free and needs no account, but it isn't an official
service, so it could change one day. If one sport stops working while the others are fine, that's the likely reason.

---

## Setting up the S3 board (Waveshare ESP32-S3-Touch-AMOLED-1.75)

**This part hasn't been tried on a real S3 yet.** It's written from Waveshare's own pin list and examples. Expect the
first start to need a tweak or two, and keep the C3 Buddy running until the S3 one is happy.

**What works on it so far:** everything the C3 does, drawn at the full 466 x 466, plus everything in "When you move him"
above, and battery level. **Not yet:** sound, microphones, Claude and the SD card. Those come next.

1. Plug the S3 into your PC with USB-C. You don't need the battery for this.
2. In **Chrome or Edge**, open https://thecolourpurple29.github.io/desk-buddy-updates/ and press **Install**. It's a new board, so
   tick **Erase device**.
3. If it can't connect: hold **BOOT**, unplug the cable and plug it back in, let go, and try again. When it's done, unplug him and
   plug him back in.
4. **"Tap the dot":** the first time he starts he shows a gold dot. Tap it once, so he knows which way round the
   touch panel is. (To do it again, type `touch` in the Serial Monitor.)
5. **The movement check:** next he asks you to **hold him upright** and tap, then **lay him on his back** and tap. That's how
   he learns which way is up. Leave it alone for a minute and a half and he skips it and guesses. (Do it again any time:
   Settings > **System** > **Movement check**.)
6. **Wi-Fi:** tap the setup card and join your network on his screen.
7. **Bring your Buddy across:** with the relay running, a brand-new board collects his name, pet and memories from the
   relay's backup by itself. First type `memory backup` in the C3's Serial Monitor so the backup is fresh. Then
   **unplug the C3 Buddy**, or the two will overwrite each other's backups. Sports and teams need picking again.

**Updates for the S3** arrive by themselves, the same way as the C3's. Neither board will take the other's file.

**If something's off, tell me what you see plus the Serial Monitor text:**

| What you see | Try |
|---|---|
| Black screen, "no PSRAM" in the Serial Monitor | Tools > PSRAM > **OPI PSRAM** |
| Black screen, "the AMOLED didn't start" | Send me the start-up text |
| Picture shifted sideways a little | `LCD_COL_OFFSET` in `s3_amoled_pins.h` |
| Touches land in the wrong place | Type `touch` and tap the dot again |
| His picture turns or leans the wrong way | Settings > System > **Movement check** |
| He reacts to nothing, or to everything | Type `motion`, and see the end of "When you move him" |
| Movement looks slow | Try `S3_QSPI_HZ 80000000` in `s3_amoled_pins.h` |

**Battery:** check the plug's red and black wires against the **+** and **-** beside the **BAT** socket before you connect
it. The level shows in Settings > **System** > **Battery**.

---

## New in 2.7: updates on any Wi-Fi

Buddy can now be updated wherever he is, on any network, with your PC off. There are two ways:

| Way | Works when | You do |
|---|---|---|
| **By himself** | Anywhere he has internet | Nothing. He installs it when he's idle. |
| **From your phone** | You're on the same Wi-Fi as him | Settings > Updates > Upload from phone, open the address he shows, pick the file. |

The relay's **Install** button still works too.

### The Updates screen (Settings > System > Updates)
- **Check now**: looks on GitHub straight away. If there's a newer version, he installs it right then.
- **Auto updates** (On to start with): he looks every 6 hours. If there's a newer version, he waits until he's idle
  (on his face or clock page, no focus timer, no game, nobody's touched him for 2 minutes), then installs it.
- **Upload from phone**: opens an upload page on Buddy for 10 minutes (see below).
- The line under the version says what happened last: *Up to date*, *2.8 found - installs when I'm idle*,
  *Can't reach GitHub*, and so on. If an update fails, he doesn't keep retrying it. Press **Check now** to try again.

### Building it yourself (only if you want to change the code)
Change the code in the repository's **Desk_Buddy_C3** folder and raise `DESK_BUDDY_VERSION`. GitHub builds it for both boards and,
if both work, puts it out for Buddy. If a build fails, nothing changes.

**The repository is public, so keep private things out.** Leave `WIFI_PASSWORD` as `"YOUR_WIFI_PASSWORD"` and set Wi-Fi on Buddy's
own screen. The build refuses a real password. Set your weather place on Buddy or your phone, not in the code.

### Upload from phone
1. On Buddy: Settings > **Updates** > **Upload from phone**. He shows an address like **192.168.1.42**.
2. On a phone or laptop **on the same Wi-Fi as Buddy**, open that address in the browser.
3. Tap **Choose file**, pick the **Desk_Buddy_C3-** or **Desk_Buddy_S3-** file for your board and tap **Upload**.
   Buddy shows the progress ring and restarts on the new version.

The page only opens when you start it on Buddy's screen, and closes itself after 10 minutes (or when you tap Buddy).
So nobody else on the network can send him a file. He also checks that the file is for this board before he
installs it. On a phone, the file needs to be in Files / Downloads first (email it to yourself, or keep it in
OneDrive or Google Drive).

### Serial Monitor
`updates` shows his status. Also: `updates check`, `updates auto on` / `updates auto off`, `updates upload`, and
`updates url <address>`.

## New in 2.6: news without the PC

Buddy now gets the news **himself**, straight from the internet, so the News page and its QR codes work with the PC
off and the relay closed.

- **Where the headlines come from:** the same sources as before. Out of the box that's ABC top stories, ABC WA and
  Eyre Peninsula (Google News). He fetches them when he starts and then every 15 minutes, mixes them together (the top
  story from each, then the next from each, and so on) and shows up to 15.
- **Changing the sources:** still done on the relay page (**News sources**), as before. When the relay is running,
  Buddy copies the list from it within a few seconds and **keeps it**, so it carries on working after the relay is
  closed. If the relay has never run, he uses the three sources above.
- **QR codes** are now made on the buddy. Same rules: the story itself if its address fits, the story without its
  tracking bits if that fits, otherwise the news site's home page. Google News stories give the home page of the
  site that wrote them.
- **If he can't get the news** (Wi-Fi down, a site not answering), the page says *"Can't reach the news"* and he
  tries again every 2 minutes. Any headlines he already had stay on the page.
- **Serial Monitor:** type `news` to see the sources he's using and fetch fresh headlines straight away.

Still needs the relay: music (Spotify), messages from your phone, the settings page on the PC, sending updates, and
backing up his memories. Weather never needed it.

## New in 2.5: Wi-Fi on the buddy's own screen

You can now set up or change his Wi-Fi without a phone or computer.

**Get there:** Settings > **System** > **Wi-Fi**. Or, if he has no Wi-Fi
yet, just **tap the "Set up my Wi-Fi" card**. Typing `wifi` in the Serial Monitor opens it too.

**The Wi-Fi screen** shows the network he's on, its signal strength and his address. Tap left/right to choose, and the
middle to do it:
- **Choose a network:** he looks for networks nearby (strongest first, with signal bars and a lock on the ones that
  need a password). Tap left/right to flip through them and the middle to pick one. The last one, **Other network**,
  is for typing the name of a hidden network.
- **Reconnect:** tries the saved network again.
- **Forget this network.**
- **Set up from my phone:** turns on the DeskBuddy-Setup network, the same as before.

**Typing a password:** the keyboard has nine big keys, each holding a few letters (like an old phone).
1. Tap the key with the letter you want, for example **pqrs**.
2. Its letters open up big. Tap the one you want.

The bottom row has **ABC** (switches to capitals, then 123, then symbols, then back to small letters), **del**
(deletes the last letter) and **join**. Capitals go back to small letters after one letter, like a phone keyboard.
The space key is the **_ - .** key. Tap the password box at the top to hide or show what you've typed.

**Joining:** he tries for up to 20 seconds.
- **If it works,** he saves it and shows "Connected!".
- **If it doesn't,** he says why ("Wrong password?", "Can't find that network") and goes back to the network he was
  on before, so you don't lose your connection. Tap the middle to type the password again.

**Hold** anywhere to go back a step.

---

## New in 2.4: livelier movement, and mouth styles

### Movement: Lively (the new default)
He moves more like the EMO and LOOI desk robots:
- **Springy glances:** his eyes dart to where he's looking, overshoot a touch and settle, like a little head with
  some weight to it. Big glances often come with a blink.
- **Squash and stretch:** his eyes stretch wide when they move sideways and tall when they move up or down. A blink
  squashes them flat and wide, and they pop back open.
- **Head turns:** when he looks to one side, his eyes move further, close up a little, and the nearer eye looks a bit
  bigger.
- **Head tilts:** he tilts his head (one eye higher than the other) when he's curious or in love, when he looks to
  the side, and now and then for no reason at all.
- A gentle breathing pulse while he's idle.

Settings > **Looks** > **Movement**: **Lively** or **Classic** (the old smooth glide). It's on the relay's settings
page too, under **Looks**.

### Mouth styles
Settings > **Looks** > **Mouth** (or the relay's settings page):

| Mouth | What it looks like |
|---|---|
| **None** | Just his eyes, like EMO and LOOI |
| **Classic** | The mouth he's always had |
| **Small** | A smaller, neater version |
| **Cat** | A little "w" (upside down when he's sad) |
| **Pixel** | Chunky retro blocks |

---

## New in 2.3.1: steadier updates over Wi-Fi
- **Everything stops for an update:** the moment you press Install, the buddy stops everything else (animations,
  clips, games, touch and his other network jobs) and only saves his memories and downloads the update.
- **Full-speed Wi-Fi:** the Wi-Fi power saving is switched off during the download. The progress ring is drawn less
  often, with a percentage, so it doesn't slow the download down.
- **Retries:** if the download stalls or is cut off, he tries again by himself (three tries, with a 30-second
  allowance for slow moments).
- **Install works again after a failure:** pressing **Install** on the relay page has another go. Before, he wouldn't
  try again until he was restarted.
- **Clearer errors:** if it still fails, the buddy shows the error number, and the relay page says what it means and
  what to do.

---

## New in 2.3: more personality

16 new little clips he does on his own, between the ones he already had:

| Clip | What happens |
|---|---|
| **Sneeze** | "ah... ah..." then ACHOO!, a shake, and "Excuse me!" |
| **Yawn** | A huge yawn and a big stretch (more often when he's tired or it's late) |
| **Coffee** | A mug with a heart rises up, steaming. He sips it happily (mostly in the mornings) |
| **Painting** | He paints a rainbow across the top of the screen with a little brush. Ta-da! |
| **Fishing** | He waits for a nibble with his rod over a pond, then reels in a fish. Or an old boot |
| **Balloon** | He blows up a balloon (cheeks going pink). It pops, or sometimes floats away |
| **Stargazing** | Evenings only: twinkling stars, a shooting star, and he makes a wish |
| **Disco** | A disco ball, sweeping coloured lights, and dancing |
| **Photo** | He holds up a camera, counts down 3-2-1, FLASH!, and the photo slides out |
| **Butterfly** | His eyes follow a butterfly round the screen until it lands on his head |
| **Hiccups** | "hic!" with a little jump, until they stop |
| **Idea** | He has a good think ("...") then a lightbulb pops on |
| **Bubbles** | He blows soap bubbles that drift up and pop |
| **Yo-yo** | Up and down, and his eyes follow it |
| **Fan** | Hot days only (28 degrees or more): he fans himself, with a drop of sweat |
| **Scarf** | Cold days only (10 degrees or less): a stripy scarf, shivering, and his breath fogging |

---

## New in 2.2: clock, stopwatch and timer

Pages now go: face > **clock** > care > play > **stopwatch & timer** > weather > music > news > focus.

### Clock
| Style | What it shows |
|---|---|
| **Classic** (default) | Day, big time, seconds, the full date, and the weather now with today's high/low |
| **Dial** | A clock face with hands and a ticking second hand, plus the day, date and temperature |
| **Buddy** | His eyes (blinking) over the time, the day and date, and the weather |
| **Minimal** | Just the time, big, in his eye colour, with the seconds going round the edge |
| **Flip** | Flip-clock cards for the hours and minutes, the day, the date and the weather |

- **Change style:** tap the **left** or **right** side of the clock. Its name shows for a moment at the bottom.
- **Home screen:** **hold** the clock to make it the home screen (hold again to undo). Pages then go back to the clock
  after a while instead of to his face, and he starts on it. He still pops up when he has something to say (a reminder,
  a message, a question, the focus timer). Then it goes back to the clock.
- **See him:** tap the middle of the clock.
- **Settings:** Care page > **Settings**, or the relay's settings page under **Clock and timers**:
  **Clock page** (on/off), **Clock as home**, **Clock style**, **Weather on clock** (on/off) and **24-hour time**
  (on/off; 12-hour is the default).
- The clock dims at night along with him.

### Stopwatch & timer
Tap the coloured label at the top to switch between them.
- **Stopwatch** (teal): tap the **middle** to start or stop. While it's running, tap the **left** side for a lap (the
  last three are listed). While it's stopped, tap the **left** side to reset.
- **Timer** (orange): before you start, tap the **left/right** sides to pick 1 minute to 2 hours, then the **middle** to
  start. While it's running, the middle pauses and the left side cancels. It remembers the last time you used.
  - It keeps going on any page. His face shows the time left in a small orange tag.
  - When it's done, the buddy jumps to the timer page, which flashes orange ("TIME'S UP!") and pulses the screen light.
    Tap anywhere to stop it. It stops by itself after a minute.
- **Hold** on either one to reset it.
- Turn the page off in Settings > **Clock** > **Stopwatch page**.

---

## New in 2.1.1
(The "!" became a thought bubble in 3.5. Tapping it does the same.)

- **The yellow "!" now goes away** as soon as he's looked after. Before, it could get stuck on when his time wasn't
  running (at night, or while you were away from the PC on Desk pace), even after you'd fixed what he needed.
- **Tap the "!"** (top left of his face) to go straight to what he needs: the Care page with the right action ready,
  or the Play page if he's bored.
- The Care page says what he's calling for ("He needs a game!").
- A pat cheers him up a little too. Games are still the best cure for boredom.
- Typing `pet` in the Serial Monitor now also says what he's calling for.

## New in 2.1

### QR codes open the story itself
The code now holds the story's own web address, so it works on mobile data too, not just your home Wi-Fi. Under the code
the buddy shows which site it opens (for example *Scan: story on abc.net.au*).
- Some addresses are too long to fit in a code the buddy's small screen can show. For those the code opens the
  **news site's home page** instead, and the buddy says *(home page)*.
- Google News topics always give the home page of the site that wrote the story, because Google's own links are very
  long and only work through Google.

### Posts from X, Bluesky and Mastodon
On the relay page, under **News sources**, there's a new **Posts from someone** box. Posts appear among the headlines,
labelled with the account (like *@NASA*), and you can hold them for a QR code too.
- **Bluesky:** type the handle (like `@someone.bsky.social`, or just `@someone` for short).
- **Mastodon:** type `@name@server` (like `@someone@mastodon.social`).
- **X (Twitter):** X no longer offers free feeds, and most of the free sites that used to make them have shut down.
  The way that works: make a feed for the account at **rss.app**, which has free and paid plans (paste the x.com
  profile address there), then paste the feed link rss.app gives you into the second box. If you know a Nitter site
  that still works, its `https://that-site/handle/rss` link works too.

### Three more games
| Game | How to play |
|---|---|
| **Buddy Says** | Four colours light up in order. Tap them back in the same order. One more is added each round. Harder levels play the colours faster. |
| **Bug Bop** | Bugs pop out of the holes. Tap them before they hide. Don't tap the flowers! 30 seconds. |
| **Pairs** | Tap two cards to turn them over. Find all the matching pairs in as few turns as you can. Easy is 8 cards, Normal 12, Hard 16. |

### He asks for what he needs
When he's hungry, grubby, sick, sleepy or bored, he says so in a bubble with **"tap me!"** underneath. Tap his face
and you go straight to the right place: the kitchen, or the Play page with a game picked.
- When a break starts, he asks you to play a quick game.
- When the break's over, he asks if you're ready for another round. Tap him to start it.
- He never interrupts a focus session.
- Settings > **Pet** > **Asks for things**: **Never**, **Sometimes** (the default) or **Often**.

### Focus timer
- **Set the lengths on the buddy:** on the Focus page, before you start, tap the **left/right** sides to make the focus
  shorter or longer (10 to 90 minutes). Care page > **Settings** also has **Focus length**, **Short break**,
  **Long break** and **Long break after**. They're on the relay's settings page too, as before.
- **Bolder colours:** focus is **red**, a short break **green**, a long break **blue**, and "ready for another" **amber**.
  The Focus page fills with the colour and has a thick ring. The ring around his face is thicker too, and flashes in
  the last minute of a focus session.
- When a focus session or break ends, the **whole screen flashes** the new colour for a couple of seconds.

---

## New in 2.0.2
**Easier way into Settings:** swipe to the Care page and **hold** anywhere on it, or tap the cog.

## New in 2.0: game difficulty, new games, QR fix, and his memory of you

### Six games
(From 3.2 the menu shows four at a time: see "The games" near the top.)

| Game | How to play |
|---|---|
| **Snack Attack** | Tap the snacks to feed him. Not the chillies! |
| **Hide and seek** | Watch which box he hides in, then find him after the shuffle. |
| **Rock paper scissors** | First to 3. On harder levels he learns your habits and plays what beats your usual move. |
| **20 Questions** (new) | Think of something, then tap **Animal**, **Vegetable** or **Mineral**. Answer his questions with **No** (left), **Not sure** (middle) or **Yes** (right). He gets 20 questions to guess it. He copes with a wrong answer or two, and he remembers what you've picked before. |
| **Noughts & crosses** (new) | Tap a square to play X. You take turns going first. On Hard he's very hard to beat. |
| **Buddy Run** (new) | Like the no-internet dinosaur game. Tap to jump the rocks. Later on, birds come: jump the **low** ones and stay down for the **high** ones. It speeds up as you go. |

### Difficulty
**Easy**, **Normal**, **Hard** or **Adaptive** (the default). On Adaptive, every game has its own level from 1 to 10.
Play well and it goes up (faster snacks, more shuffles, a smarter opponent, a quicker run). If you struggle, it comes
back down. The result screen tells you when it changes. Change it by holding on the Play menu, under Care page >
Settings > **Play** > **Game level**, or on the relay's settings page.

### QR codes for the news
Holding a headline should now give a working code. Two things were tightened up:
- The buddy sends the headline along with the request, so the relay finds the right story even if its list has changed
  since.
- If a news source doesn't give a link for a story, the code opens a web search for the headline instead.

If you ever still see **"No link for this one"**, check the relay's console window or log. It now says exactly why.
**"Couldn't reach the PC"** means the relay isn't running.

### His memory of you
He now keeps a long-term memory that only ever grows:
- **Days together**, your **streak** of days in a row, and roughly **when you usually arrive** ("You're early today!").
- **Milestones:** the day you met, hatching, growing up, tricks learned, best scores, game levels, name changes, and the
  times you came back after a few days away.
- A **bond** that grows over weeks: New friends > Friends > Good friends > Close friends > Best friends > Inseparable.
  It grows a little each day you're together, and with pats, games and care. There's a daily limit, so it can't be
  rushed, and it never goes backwards. The closer you are, the less his mood drops when you're away.

He talks about it: a greeting each day, celebrations at 7, 30, 100 and 365 days and on the monthly anniversary of the day
you met, and now and then a memory ("Remember teaching me Spin?"). These bubbles show even if speech bubbles are off.
To turn them off, go to Settings > **Pet** > **Memory chat**.

**See them:** Care page > **book** > **Memories**. The first card is a summary. Tap right for each memory, newest first.

**Kept safe:**
- His memories (and his pet, name and game stats) live in a part of the board that updates don't touch.
- They're also **backed up to the relay** (`buddy_memory.json` in the relay folder) every half hour, after anything worth
  remembering, and just before every update.
- If the board is ever wiped, or you move him to a **new board**, he asks the relay for them when he first starts
  and greets you with "I remember you!".
- The relay page has a **Restore the buddy from this backup** button for anything else.

---

## New in 1.9: quick hatch
A new egg hatches within about a minute, so you don't have to wait. It's **on** by default and can be turned off in
Settings > **Pet** > **Quick hatch** (or on the relay's settings page). With it off, the egg takes about 10 minutes
of his time, which on Desk pace only passes while you're at your PC.

---

## New in 1.8: pupils, eye shapes and an old TV look

### Pupils
| Pupils | What they look like |
|---|---|
| **None** | His classic solid eyes (the default) |
| **Dots** | Small pupils with a tiny shine |
| **Big** | Large, friendly cartoon pupils |
| **Cat** | Tall slits |
| **Sparkle** | Big pupils with two shines, anime style |

His pupils follow where he's looking. They shrink when he's surprised and grow when he's happy or excited.
On Pixel eyes, the pupils are square too. Pick the pupil colour on the buddy (Ink, Black, White, Gold, Pink, Blue)
or choose any colour on the relay page.

### Eye shapes
Classic, Round, Sparkly, Pixel and Little are joined by **Oval**, **Square**, **Tall** and **Wide**.
(Sparkly's shines only show when Pupils is set to None.)

### Old TV effect
Makes the screen look like an old CRT TV:
- **Subtle:** faint scanlines, a slow darker band rolling down the screen, and a gentle flicker.
- **Strong:** deep scanlines, a stronger flicker, a quick brown-out now and then, and the odd glitch where a strip of
  the picture jumps sideways.

It switches itself off while a news QR code is showing, so the code still scans.

## New in 1.7: Pet mode

Like a Tamagotchi, he now has needs, grows up, and learns tricks. It's all on the **Care page**, one swipe left from
his face.

### The Care page
It was redrawn in 3.5: see **"The new Care page"** near the top for what each picture does.

- He'll refuse a meal if he's already full. A while after a meal there'll be something to tidy up...
- Too many donuts and cookies close together give him a tummy ache.
- He won't go to bed if he's wide awake. If he falls asleep with the lights on, he doesn't rest as well.

Playing any game on the **Play** page also counts: it fills his fun bar.

### When he needs you
A thought bubble means he needs something. Tap it to go straight there. If you leave a call for
about 15 minutes, it counts as a **care mistake**. Mistakes don't hurt him straight away, but they shape what he grows
into.

### Growing up
**Egg** (about a minute with Quick hatch, otherwise about 10 minutes) > **Baby** (5 hours) > **Kid** (16 hours) > **Teen** (36 hours) > **Adult**.
These are hours of *his* time. With the default **Desk pace**, his time only passes while you're at your PC and it isn't
night, so he grows up over a couple of weeks of workdays.

When he becomes an adult, how you looked after him decides who he becomes:

| Adult | How you get him | What he looks like |
|---|---|---|
| **Star** | Very few care mistakes, and 3 or more tricks | Stars around his head |
| **Brainy** | Lots of training | Big glasses and a graduation cap |
| **Sporty** | Lots of games together | A headband, and a bounce when he's happy |
| **Scruffy** | Lots of care mistakes | Messy hair, a plaster and a bit of mud |
| **Chill** | Anything else | A woolly hat and relaxed eyes |

### Training
1. Care page > the **wand**. He tries a trick: spin, jump, wink, roll, dance or sing.
2. When he's had a go, it asks **"Did he do it?"** Tap **Nope** or **Yes!**
   If he fell over, the answer is **Nope**.
3. Judging him correctly teaches him faster. Five tries per lesson. Tap to move to the next try.
4. Once he's learned a trick, he shows it off by himself now and then.

### Settings (on the buddy)
Swipe to the Care page and tap the **cog** (or **hold** anywhere). These are the pet options and a few others: "New in 3.0" at the top shows how the menu works.

| Setting | Choices |
|---|---|
| **Pet mode** | On (default) or Off |
| **Difficulty** | **Gentle:** he never gets sick or leaves. **Classic** (default): he can get sick and needs medicine; if he's neglected for hours, he goes to stay with a friend (tap his face to call him home). **Hardcore:** like Classic, but neglect him and he's gone for good, and a new egg appears. |
| **Pace** | **Desk** (default): his time only passes while you're at your PC. **Real time:** all day and night, even while he's unplugged (up to a day of catching up). **Slow:** about a third of real time. |
| **Quick hatch** | On (default): a new egg hatches within a minute. Off: about 10 minutes of his time |
| **Growing up** | **Evolves** (default), **Grows** (no adult forms), or **Levels** (he stays grown up and earns levels instead) |
| **Game level** | Easy, Normal, Hard or Adaptive (default) |
| **Memory chat** | On (default): he talks about your memories together |
| **Asks for things** | Never, Sometimes (default), Often |
| **Focus length, Short break, Long break, Long break after** | The focus timer |
| **Clock page, Clock as home, Clock style, Weather on it, 24-hour time, Stopwatch page** | The clock and timers (new in 2.2) |
| **Feeding, Cleaning, Bedtime, Training** | Turn each kind of care on or off. Off means he never needs it. |
| **Name** | Tap the **left/right** sides to pick a letter, the **middle** to add it. Go to **delete** to remove the last letter, and **OK** to save. Up to 10 letters. |
| **Eye colour, Eye style, Background, Accessory** | Pictures of every choice. Tap one to try it on, then **Keep**. |
| **Start over** | Tap it, then **hold** the red button. He becomes a new egg. |

Anything you change on the buddy also shows up on the relay's **Buddy settings** page, and the relay page has a
new **Pet mode** section with the same options.

## New in 1.6

### Read the full story (QR codes)
On the news page, **hold a headline** and a QR code appears for that story:
1. Open your phone's camera and point it at the buddy, the same as for any QR code.
2. Tap the link that appears, and the full article opens.
3. Tap the buddy to go back to the headlines. (The code also goes away by itself after a minute.)

While the code is showing, the headlines don't move on, so take your time. The code links to your relay, which
sends your phone on to the article. That keeps the code small and easy to scan, but it means it **works on your home
Wi-Fi**, not from outside.

### Choose your news sources
On the PC, open **http://127.0.0.1:8765** and scroll down to **News sources**. You'll see your current sources,
how many headlines each gives, and buttons to change them.

**To add a source**, use whichever is easiest:

| Way | How | Example |
|---|---|---|
| **From the list** | Pick one and click **Add** | ABC (top stories, just in, WA), BBC World, The Guardian Australia, Hacker News |
| **Any topic** | Type a topic and click **Add topic**. It uses a Google News search for the last 3 days | `drones`, `WA cricket`, `Port Lincoln`, `ESP32` |
| **Any feed link** | Paste an RSS or Atom link, give it a short name, and click **Add link** | a local paper's or blog's feed |

- Each new source is **checked before it's added**. You'll see how many headlines it found and an example. If the link
  doesn't work, you'll get a message instead.
- **Headlines** sets how many each source gives (1-10). Change the number and click **Save**.
- **Remove** takes a source off the list.
- The buddy shows up to 15 headlines, taking turns between your sources. Changes show up on him within a minute or so.

> Looking for a site's feed link? Many news sites and blogs have one. Search for the site's name plus "RSS feed",
> or look for the orange RSS symbol on the site.

---

## New in 1.5


### Games (the Play page)
Swipe to the Play page:

| Game | How to play |
|---|---|
| **Snack Attack** (left) | Snacks float around him for 30 seconds. Tap one to throw it into his mouth. **Don't feed him the red chillies!** |
| **Where's Buddy?** (middle) | Watch which box he hides in. The boxes shuffle, then tap the box he's in. Each round he shuffles faster. How many in a row can you get? |
| **Rock Paper Scissors** (right) | Tap rock, paper or scissors. First to 3 wins. |

- After a game, tap **Again** or **Games**. **Hold** your finger down at any time to quit a game (in Buddy Run, swipe instead: holding jumps).
- Games make him like you more. The hearts on the games menu show how much.
- He remembers your best scores and how many games you've played (also on his clock card: hold his face).
- Sometimes, when he's not busy, he'll pull out a ball and ask **"Wanna play?"**. Tap him to go straight to the games.

### His looks
In **Buddy settings > Looks** on the PC:

| Setting | Choices |
|---|---|
| Eye colour | Any colour |
| Eye style | Classic, Round, Sparkly, Pixel, Little |
| Background | Black, Midnight blue, Plum, Forest, Charcoal |
| Cheek colour | Any colour (when he blushes) |
| Accessory | None, Bow, Party hat, Cap, Glasses, Flower |

### His name
In **Buddy settings > Name**. Change it, click **Save**, and he announces it.

---

# Full install

Follow the steps in order. Each step tells you what to do, then what you **should see** before you move on.
It takes about 30 minutes the first time.

---

## What's in this zip

| Folder | What it is | Where it goes |
|---|---|---|
| `Desk_Buddy_C3` | The program for the buddy (the round screen). Keep all its files together | `Documents\Arduino\` |
| `DeskBuddy_Relay` | A small helper program for your Windows PC. It fetches news, Spotify and messages, and has the settings page | `Documents\DeskBuddy_Relay\` |
| `Web_page_source` | The phone settings page and the eye lab, in case you ever want to change them. Buddy already has his copies | Leave it |
| `README.md` | This guide | Wherever you like |

---

## Before you start: checklist

You should already have these from the earlier versions. If one isn't ticked, see "Setting up from scratch" at the end.

- [ ] **Arduino IDE 2** installed
- [ ] In the Arduino IDE, Boards Manager: **esp32 by Espressif Systems, version 2.0.14** (not newer)
- [ ] In the Arduino IDE, Library Manager: **TFT_eSPI** (with the `User_Setup.h` swap done) and **ArduinoJson version 7**
- [ ] **Python** installed on the PC (from python.org, with "Add python.exe to PATH" ticked)
- [ ] The buddy and a USB-C data cable
- [ ] Your phone, and your home Wi-Fi password

---

## Step 1: Unzip

1. Right-click **Desk-Buddy-3.5.zip** and choose **Extract All**, then **Extract**.
2. A folder opens with `Desk_Buddy_C3`, `DeskBuddy_Relay`, `Web_page_source` and this README inside.

**You should see:** those five items in one folder.

---

## Step 2: Put the relay on your PC

**Have you run the relay before (version 1.2 or 1.3)?**

### 2A. No, this is the first time
1. Copy the whole **DeskBuddy_Relay** folder into your **Documents** folder.
2. Open `Documents\DeskBuddy_Relay` and double-click **run_relay.bat**.
3. A black window opens. If Windows Firewall pops up asking about Python, tick **Private networks** and click **Allow**.

### 2B. Yes, I already have a DeskBuddy_Relay folder
1. If the relay is running in the background, stop it: open your existing `DeskBuddy_Relay` folder and double-click
   **remove_startup.bat**. If you were running it in a black window instead, close that window.
2. From the new zip, copy **only `deskbuddy_relay.py`** into your existing `DeskBuddy_Relay` folder. Choose
   **Replace** when Windows asks.
   *Don't* replace `config.json` or `state.json`. They hold your Spotify link and settings.
3. Double-click **run_relay.bat**.

**You should see (both 2A and 2B):** the black window says
`Desk Buddy relay 2.6 running from C:\...\DeskBuddy_Relay (process 1234). Phone page: http://192.168.x.x:8765 ...`

**Leave that window open** for now. Step 6 makes it start by itself.

**Check it in a browser:** on the PC, open **http://127.0.0.1:8765**. You should see the relay page, with a section
called **The buddy** and a **Buddy settings** button.

---

## Step 3: Upload to the buddy (by USB, for the first and last time)

1. Copy the **Desk_Buddy_C3** folder into **Documents\Arduino**. If one is already there, choose **Replace**.
2. Open the Arduino IDE, then **File > Open** and pick `Documents\Arduino\Desk_Buddy_C3\Desk_Buddy_C3.ino`.
3. Plug the buddy into the PC with the USB-C cable.
4. Check the **Tools** menu. All of these must match:

   | Tools menu item | Set it to |
   |---|---|
   | Board | **ESP32C3 Dev Module** |
   | Port | the COM port that appears when you plug the buddy in |
   | USB CDC On Boot | **Enabled** |
   | Flash Size | **4MB** |
   | Flash Mode | **DIO** |
   | **Partition Scheme** | **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)** (this one is new) |

   The new partition scheme leaves room for updates over Wi-Fi later. Without it, step 3 may fail with
   "Sketch too big".
5. You **don't** need to type your Wi-Fi into the code any more. You'll do that from your phone in Step 4.
6. Click **Upload** (the right-arrow button). The first build takes a few minutes.

**You should see:** "Hard resetting via RTS pin..." at the bottom of the Arduino IDE, then the buddy's screen shows
**"Set up my Wi-Fi"** with a little Wi-Fi symbol.

> **Upload says "Failed to connect"?** Hold the **BOOT** button, tap **RST** (or unplug and replug), let go of BOOT,
> and click Upload again. Press RST once it's finished.
>
> **The buddy went straight to his face?** He found Wi-Fi details from an earlier version. That's fine: skip Step 4.

---

## Step 4: Connect the buddy to your Wi-Fi (on your phone)

1. On your phone, open **Settings > Wi-Fi**.
2. Join the network called **DeskBuddy-Setup**. It has no password.
3. A setup page should pop up by itself after a few seconds.
   - If it doesn't, open your phone's browser and go to **192.168.4.1**.
   - If your phone says "This network has no internet", choose **Stay connected** / **Keep**.
4. On the setup page, pick **your home Wi-Fi** from the list, type its **password**, and tap **Save and connect**.
5. Your phone goes back to your normal Wi-Fi by itself, or you can switch it back.

**You should see:** the buddy restarts, shows his face, and wakes up. Within a few seconds he knows the time.

> Your home Wi-Fi must be **2.4 GHz**. Most routers do both 2.4 and 5 GHz under the same name, which is fine.
> If he can't connect, the "Set up my Wi-Fi" screen comes back after about 2 minutes, so you can try again.
> The password is case-sensitive.

---

## Step 5: Check it's all working

Swipe left on his face to go through the pages: **play → weather → music → news → scores → focus timer**, then back to his face.

| Check | You should see |
|---|---|
| Weather page | Today's temperature and the next three days |
| News page | Headlines (tap for the next one) |
| Music page | Your Spotify song, or "Spotify isn't linked" (see Extras) |
| Relay page on the PC (refresh http://127.0.0.1:8765) | Under **The buddy**: "Running version **3.5**" |
| Lock your PC (**Windows key + L**), wait a few seconds | He says "See you soon..." and gets sleepy |
| Unlock your PC and move the mouse | He wakes up and says "Welcome back!" |

If something doesn't match, check **Troubleshooting** at the end.

---

## Step 6: Make the relay start by itself

1. Close the black relay window.
2. In `Documents\DeskBuddy_Relay`, double-click **install_startup.bat**, then press any key to close it.

From now on the relay runs in the background every time you log in to Windows (you won't see a window).
To stop it, double-click **remove_startup.bat**.

**You should see:** http://127.0.0.1:8765 still opens in the browser.

**That's the install done.** Everything below is optional or for later.

---

# Extras

## Change his settings, looks and name (no re-uploading)
**On your phone (no PC needed):** on Buddy, open Settings, tap **Phone** in the middle and scan the code.

**On the PC**, if you run the relay:
1. Open **http://127.0.0.1:8765** and click **Buddy settings**.
2. Change what you like: his name, his looks (eye colour and style, background, cheeks, accessory), brightness,
   sleepy hours, reminder times, focus and break lengths, weather place, how soon he decides you're away, and more.
3. Click **Save**. Within about 10 seconds he does a little sparkle. That means he has the new settings.

The settings page only works on the PC itself, so other people on your Wi-Fi can't change it.

## Link Spotify (Premium accounts only)
1. Go to **developer.spotify.com/dashboard** and log in with your Spotify account.
2. Click **Create app** and fill in:
   - App name: `Desk Buddy`
   - App description: anything
   - Redirect URI: `http://127.0.0.1:8765/callback` (type it exactly, then click **Add**)
   - Tick **Web API**, tick the terms box, click **Save**
3. Open the app's **Settings** and copy the **Client ID**.
4. On the PC, open **http://127.0.0.1:8765**, paste the Client ID into the Spotify box, click **Save**, then click
   **Link my Spotify** and **Agree**.
5. Play something on Spotify. The buddy's music page shows it.
   Tap the bottom-left for back, the bottom-middle for play/pause, and the bottom-right for skip.

## Send him a message from your phone
- **At home:** open the **Phone page** address from the relay window (e.g. `http://192.168.x.x:8765`) on your
  phone's browser, type a message and tap **Send**. Tip: add it to your home screen.
- **From anywhere:** install the free **ntfy** app, subscribe to the topic shown on the relay page (it looks like
  `deskbuddy-1a2b3c...`), and send a message to it. Keep the topic name private.

## The focus timer
Swipe right once from his face. **Tap** to start or pause, **hold** to stop. He goes quiet and focused, saves his
reminders for your break, and a red ring around his face counts down. If you lock your PC mid-session, it pauses
and carries on when you're back.

---

# Updating in future (over Wi-Fi, no cable)

When you get a new version:

1. Open the new `Desk_Buddy_C3.ino` in the Arduino IDE (the buddy doesn't need to be plugged in).
2. Click **Sketch > Export Compiled Binary** and wait for "Done compiling".
3. Open the sketch folder (**Sketch > Show Sketch Folder**), then go into **build** and the folder inside it.
   Find the file ending **`.ino.bin`**, for example `Desk_Buddy_C3.ino.bin`.
   **Not** the one with "merged" in the name.
4. On the PC, open **http://127.0.0.1:8765**. Under **Update the buddy over Wi-Fi**, choose that file and click **Upload**.
   The relay checks the file is right for the buddy.
5. Click **Install**. The buddy shows "Updating..." with a progress ring, restarts, and the relay page says
   **up to date**.

If an update ever fails, he keeps running his old version and the page tells you what happened. You can always
fall back to the USB cable (Step 3).

---

# Troubleshooting

| What you see | What to do |
|---|---|
| An update over Wi-Fi stops partway or fails | Read the message on the relay page: it says what the error means. Usually: press **Install** again (2.3.1 and newer), or move the buddy closer to the router. On 2.3 or older, unplug the buddy and plug it back in before pressing Install again. You can always install with the USB cable instead. |
| The relay page shows an old version (like v1.4), but the relay's log says the new one | An old copy of the relay is still running in the background and answering some requests. Double-click **remove_startup.bat** in the new relay folder: it now stops every copy, from any folder. Then double-click **install_startup.bat**. From 2.0.1 on, a new relay also stops old copies by itself when it starts. |
| "Sketch too big" when uploading | Tools > Partition Scheme > **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)**. |
| Upload says "Failed to connect" | Hold **BOOT**, tap **RST**, let go of BOOT, upload again. Press RST when done. |
| Screen flashes and goes dark after uploading | Board package must be **2.0.14** (Tools > Board > Boards Manager > esp32). |
| No **DeskBuddy-Setup** network on the phone | Hold your finger on his face for **8 seconds**, and the setup screen comes back. |
| Setup page doesn't pop up | Open **192.168.4.1** in the phone's browser while joined to DeskBuddy-Setup. |
| He keeps showing "Set up my Wi-Fi" | He can't join your network. Run the setup again, check the password (case-sensitive) and that it's 2.4 GHz. |
| Music page says "Looking for your PC..." | The relay isn't running, or the PC's network is set to Public. Settings > Network & internet > your Wi-Fi or Ethernet > **Private**. (The news page doesn't need the relay from 2.6.) |
| Updates says "buddy.json not found (404)" | The address is wrong, or nothing's been published yet. Check `UPDATE_BASE` (your GitHub name, `desk-buddy-updates`, ending `/main/`) and that the repository is **Public**. |
| Updates says "Can't reach GitHub (-1)" | Wi-Fi or internet trouble, or not enough memory free just then. Try **Check now** again in a minute. |
| A new version is on GitHub but he doesn't take it | Its `DESK_BUDDY_VERSION` must be higher than his. With Auto updates on, he waits until he's idle: press **Check now** to install it straight away. |
| News page says "Can't reach the news" | Check his Wi-Fi (Settings > System > Wi-Fi). If Wi-Fi is fine, type `news` in the Serial Monitor: it shows which source isn't answering and its error number. |
| QR code says "No link for this one" | That source doesn't give links for its stories. Try another source. |
| His settings page won't open on my phone | The phone must be on the same Wi-Fi as him. The page is also closed while "Upload from phone" is open. If his address changed, scan the code again. |
| Tapping a look goes straight to the big preview, with no small pictures | He's short of memory just then (C3 only). Use the arrows to step through, or go back and try again in a minute. |
| Phone can't open the QR link | The phone must be on your home Wi-Fi, not mobile data or a guest network. |
| Relay page says "That's the 'merged' file" | Pick the file ending `.ino.bin`, not `.merged.bin`. |
| He doesn't nap when I lock the PC | Check the relay page says **v2.4**, and that "Nap when I'm away" is ticked in Buddy settings. |
| `run_relay.bat` closes straight away | Python isn't installed, or wasn't added to PATH. Reinstall it with "Add python.exe to PATH" ticked. |

Still stuck? Open the Serial Monitor (magnifying glass, top right in the Arduino IDE, set to **115200**), press RST
on the buddy, and copy what it says. Or copy the last lines of `relay.log` from the relay folder.

## Serial Monitor commands
Type these in the Serial Monitor and press Enter.

| Command | What it does |
|---|---|
| `help` | Lists all commands |
| `status` | His mood, energy, and what's connected |
| `scores` | Lists the games he has and gets fresh scores |
| `news` | Lists his news sources and gets fresh headlines |
| `touch` | S3 only: the "tap the dot" check again |
| `motion` | S3 only: what the motion sensor says right now |
| `motion check` | S3 only: teaches him which way is up again |
| `wifi` | Wi-Fi status and saved network |
| `wifi setup` | Turns the DeskBuddy-Setup network on |
| `wifi forget` | Forgets your Wi-Fi and restarts into setup |
| `relay` | Whether he's found the PC relay |
| `away` | What he thinks about you being at your desk |
| `focus test` | Focus timer counts in seconds instead of minutes (type again to switch back) |
| `msg hello` | Shows a test message |
| `games` | Games played, best scores, and how much he likes you |
| `pet` | His needs, stage, care mistakes and tricks |
| `settings` | Opens the Settings menu on the buddy's screen |
| `wifi` | Opens the Wi-Fi screen on the buddy |
| `memory` | Days together, bond, streak, game levels and every memory |
| `memory backup` | Backs his memories up to the relay now |
| `memory restore` | Gets his memories back from the relay's backup |
| `page clock` / `page timer` | Jump to the clock or the stopwatch & timer |
| `level 0` to `level 3` | Game difficulty: 0 easy, 1 normal, 2 hard, 3 adaptive |
| `pet fast` | His time runs 60 times faster (1 minute = 1 hour), to try growing up. Type again to switch back |
| `pet grow` | Grows him up to the next stage now |
| `pet sick` | Makes him sick, to try the medicine |
| `pet reset` | Starts over with a new egg |
| `page care` | Jump to the Care page |
| `life`, `life show`, `life next`, `life joke`, `life fear` | His projects, opinions and jokes (new in 3.5) |
| `eyes 0` to `eyes 8` | Eye shape: 0 classic, 1 round, 2 sparkly, 3 pixel, 4 little, 5 oval, 6 square, 7 tall, 8 wide |
| `pupils 0` to `pupils 4` | Pupils: 0 none, 1 dots, 2 big, 3 cat, 4 sparkle |
| `crt 0` to `crt 2` | Old TV effect: 0 off, 1 subtle, 2 strong |
| `page play` | Jump to the games |
| `page news` | Jump to the news (then hold a headline for its QR code) |
| `settings reset` | Goes back to the settings written in the code |

---

# Setting up from scratch (only if something in the checklist is missing)

**Arduino IDE:** download **Arduino IDE 2** from arduino.cc/en/software and install it.

**ESP32 board support:** File > Preferences > "Additional boards manager URLs", paste
`https://espressif.github.io/arduino-esp32/package_esp32_index.json`, click OK. Then open Boards Manager (left
side, second icon), search **esp32**, find **esp32 by Espressif Systems**, choose **2.0.14**, click **Install**.

**Libraries:** Library Manager (left side, third icon). Install **TFT_eSPI** by Bodmer, and **ArduinoJson** by
Benoit Blanchon (a 7.x version).

**Screen setup for TFT_eSPI:**
1. In File Explorer, turn on View > Show > **File name extensions**.
2. Open `Documents\Arduino\libraries\TFT_eSPI`.
3. Rename `User_Setup.h` to `User_Setup.h.bak`.
4. Copy `TFT_eSPI_Setup.h` from the `Desk_Buddy_C3` folder into it, and rename the copy to `User_Setup.h`.

**Python:** python.org/downloads, run the installer, tick **Add python.exe to PATH**, click **Install Now**.
