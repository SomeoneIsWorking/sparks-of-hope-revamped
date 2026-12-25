---
id: 0007
title: Mario + Rabbids Kingdom Battle in the same port
status: in-progress
created: 2026-12-23
---

Asked for on 2026-12-23: the first game belongs in this project too. It is much lighter, and emulators run it with ease, so little is
wanted beyond it: a frame rate setting and a resolution setting. Asked about again on 2026-12-24: it is expected now, beside the other work.

## What is known

Title 010067300059A000, update 1.9.589692. Read from its files, nothing run yet:

- The same engine: Snowdrop, its data in `sdf` archives, and the program knows the same `fpslimit` option that gives Sparks of Hope its 60.
- 461 of its 599 imported functions are ones Sparks of Hope imports too. The other 138 are mostly the C library, sockets, controllers and amiibo.
- Of the 478 graphics functions it names, two are not named by Sparks of Hope: `nvnDeviceApplyDeferredFinalizes`, `nvnQueueAcquireTexture`.
- An older system library, and one more program module (`subsdk0`) with the shader compiler's functions.
- The player's update file ends in `.nsp_c04fcbeb`, which `find_packages` passes over.

## Design

1. One program for both games: what is tied to Sparks of Hope's addresses (workers, film player, collector threads, frame limit) becomes
   that title's own part, chosen by the title found in the player's files.
2. Its start, title, first battle and saves through the shared runtime. Whatever is missing goes in `external/switchport`.
3. 60 pictures a second, with animation, logic and films checked for running at the right speed.
4. Resolution, made once in switchport and used by both games (S009).
5. Its findings in a decomp repository of its own.
6. A choice between the two games at the start when the player has both.

## Progress

- Started on 2026-12-24, on the branch `kingdom-battle` in a worktree of its own, landing on `main` in small steps.
- The program is split: `src/sparks_of_hope` holds what is tied to that game, `src/kingdom_battle` what will be tied to this one, and
  `src/title.*` chooses by the title in the player's packages. The window, input, options, updates and control channel are shared.
- `SPARKS_GAME_FOLDER` finds a package whose name ends in a checksum, such as `.nsp_c04fcbeb`.
- What a title remembers between runs, its saves and the lists of what to translate in advance (plan 0011) are kept for each title apart:
  those of Kingdom Battle in the folder `kingdom-battle` beside or below those of Sparks of Hope, which stay where they were.
- First pictures on 2026-12-24, in the first run: it loads, starts and plays the Snowdrop film (hidden run, `/frame` after 27 s). Of the
  graphics functions it asks for, the two above were missing and are there now; three more (`nvnDeviceWalkDebugDatabase` and the two for
  sample locations) are looked up and answered with nothing.
- Its compute shaders were refused: the compiler of its SDK 4.4 puts no header in front of them, and the control section names the
  stage. switchport reads both layouts now.
- On 2026-12-24 a hidden run went from the language choice over the title screen, the menu and a new file through the opening film and
  the first scenes to walking in Ancient Gardens and the scene before the first battle, with nothing refused or skipped. Judged by eye,
  not beside a console, without sound.
- The next run the same day loaded that file and won the first battle (Learn the Basics); the graphics skipped nothing.
  The three missing graphics functions are still never called.
- Frame rate, 2026-12-24, Fedora PC: 60 pictures a second at the title, walking and in the second battle, 30 with the option at 30. Game
  time over real time is 0.9995 to 1.0000 at both; a walk of 1.5 s and back ends in the same places; an idle animation takes 2.65 s; the opening
  film plays its 25 pictures a second at both.
- Resolution: the second battle at 3840x2160 with 60 a second, the scene drawn at the whole size instead of the console's five sixths.
  720p and 1440p are right too.
- The window that asks for the files takes either game and names what is wrong for the game at hand (setup trial, 2026-12-24: each game's right
  files, Kingdom Battle with the other game's update, an add-on). RecompLauncher's entry knows both. Kingdom Battle has its own lists of what
  to translate in advance, from runs over title, opening film, first scenes and the first two battles: 415,904 blocks and 559 shaders.
  A start without a history of its own used them: title, menu, file, chapter and pause menu needed 40 blocks and no shader beyond them.
- The game's own Options page has the port's settings below its own rows, scrolling, with no menu beside it (`docs/options-page.md`): full screen, frame
  rate, resolution, game files, button pictures, confirm button and the updates. Hidden run of 2026-12-24 in the pause menu of a chapter: each
  row shows its name, choice and description, changes with left and right, and the choice is kept in the file.
- Buttons have Xbox pictures or Switch ones, and A and B change places with the confirm button, at once (`docs/button-pictures.md`).
- A player with both games chooses one at the start (`docs/game-chooser.md`). Hidden trial of 2026-12-24: the panels, the move between them and
  the opening are right, and two runs draw the same pictures; a player with one game goes straight into it. In a window on 2026-12-25 the
  keys chose Kingdom Battle and it started; Sparks of Hope started from the choice in a hidden run. The Linux and Windows packages have it too.
  A trial package that updated itself out of Kingdom Battle, with both games there, started the new version in Kingdom Battle without asking.
- Choosing 30 on the Options page takes the game from 299 pictures in 5 s to 150, and 60 brings it back.
- The two odd pictures after the opening film are right, seen again on 2026-12-24 and 25. The washing machine's ring is a mirror: its
  texture is the surroundings, which the game draws side by side into a cube as it runs, and the ring shows the water, meadows and shores
  below. That cube has ground missing in whole rectangles; whether a console's has too is not known. The close view of Rabbid Peach is
  her feet and belly, as she lies on her back; a second later she sits up with eyes, hair and crown.
- Full screen from the Options page, in a compositor nobody sees: 1280x720 to 1920x1080 and back, chosen with left and right.
- Not reachable with the saves at hand, which end after the second battle: the page with its Credits row, and Donkey Kong Adventure.
- Its findings have a repository of their own since 2026-12-25, `external/kingdom-battle-decomp`, and the port takes the addresses from there.
- An update started from Kingdom Battle comes back to it through a one-time option instead of the environment, which the updater now gives back as
  the program first had it. Hidden runs of 2026-12-25 with both games: the start with `title.resume` played Kingdom Battle, the next one asked.
- Sound, 2026-12-25, the game's own streams recorded in hidden runs (`SPARKS_SOUND_FOLDER`), not listened to: 5.1 through `audout` for the
  title, menus, walking, battles and the hub, and stereo through the renderer (32 voices) for the opening film. Nothing clipped, no call of the
  sound services refused. Title and film are without gaps at 60 and 30 pictures a second, the second battle and the way to the hub at 60. Loading
  leaves gaps of up to 0.25 s, and so did a run while the machine was short of memory. The page of a won chapter is silent
  after its fanfare until a key is pressed; not compared with a console. A battle at 30 is not recorded yet.
- Played on, 2026-12-25: the second battle and with it chapter 1 won, that save loaded again, the hub at Peach's Castle, and the first talk of
  chapter 2 at the sunflower; no draw skipped, no wrong picture seen, the three missing graphics functions still never called. The lists of
  what to translate in advance have these runs too: 426,424 blocks and 630 shaders.

## Where the work stopped on 2026-12-25

The machine restarted between runs; no run was cut off. Three things were open:

1. Branch `kingdom-wip` has the newer switchport pin (`f3f33be`: a recorded sound no longer stops while the drive is busy). Built, tests passed, and
   Kingdom Battle played twice with the fix. It waits for one hidden run of Sparks of Hope to its title, which was queued and taken out. After that run:
   rebase the branch on `main`, push it to `main`, delete it.
2. The next run of Kingdom Battle was to load the save at the sunflower, choose `/frame-limit?30`, and record the first battle of chapter 2 at 30. Then check
   the recording with `external/switchport/tools/check_sound.py`.
3. After that, on through World 1 to its first boss, watching `/graphics` for skipped draws, the log for missing functions, and the picture for missing ground.
   Then merge the runs' `history` folders into the lists (`docs/needed-lists.md`).

One run in the queue at a time, at most 300 s, each from the save the last one left.

- Saves, in the worktree `sparks-kingdom` beside this checkout: `env-assets/kingdom-battle/saves/`, `world1-chapter2-start` and
  `hub-chapter2-sunflower` (the latest). Kingdom Battle reads `<parent of SPARKS_SAVE_FOLDER>/kingdom-battle/saves`.
- Scripts, in `~/.claude/jobs/38e0c74a/tmp/kingdom`, each with its use in its first lines: `play.sh <run> 300` queues a run from the save in `play`, `start.sh <run>
  <picture> a 4 a 4 a 24 shot` loads the file, `d.sh <picture> <steps>` plays and takes pictures, `after.sh <run>` checks sound and log and keeps save and
  history, `sparks.sh <run> 75` runs Sparks of Hope. The save in `play` is the latest one.
- In a battle: the left stick moves the cursor, `a` moves the hero, then `a` twice aims and fires; `r` and `l` change the hero; `y`, then `a`, ends the turn.
