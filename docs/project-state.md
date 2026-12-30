# Project state

Current focus: S016.

## Comparison baseline

The original game, update 1.6.2225577, on a Switch in docked mode.

| ID | Capability | State | Depends on | Goals | Evidence or gap |
|---|---|---|---|---|---|
| S001 | The game loads from the player's files and reaches its first draw | verified | none | G001 | Warning screen, `tools/run_hidden.py --seconds 60` and `/frame` |
| S002 | Title screen with correct colours | verified | S001 | G001 | `tools/run_hidden.py --seconds 90` and `/frame`: films, logo, prompt; judged by eye, not beside a console; one press skips what comes before it (`docs/opening.md`) |
| S003 | Peach's Castle opening, walking around | verified | S002 | G001 | New file, then the control channel: walking, camera, coins; judged by eye. |
| S004 | First battle | verified | S003 | G001 | Beacon Beach's first battle won through the control channel: aiming, technique, enemy turns, explosion, rewards, back to the map; judged by eye, without sound |
| S005 | Sound | partial | S001 | G001 | Fedora, the game's stream recorded: title music and the beach without gaps or clipping, 5.1 stream; the skill tree is silent because the game stops its own streams there and hands over zeros, with no call refused (`--debug audio,ipc`), not compared with a console; not listened to |
| S006 | Saves | partial | S001 | G001 | A new file is saved and listed at the next start; it loads into the ship, Beacon Beach and the battle there |
| S007 | DLC | missing | S003 | G001 | |
| S008 | 60 fps | partial | S003 | G002 | Plan 0002: 60 at the title, the castle and the first battle, walking and films at their speed; the Fedora PC and sound at 60 are not checked |
| S009 | Higher resolution and wide screen | partial | S003 | G002 | 720p to 4K from the menu, at once in both games (plan 0026); a large battle at 1440p and 4K on both machines (issue 0009); FSR 1 in both games, on the Ally too (plan 0046); no wide screen (`docs/picture-size.md`) |
| S010 | Prompts of the keyboard or controller in use | partial | S002 | G001 | Keys, Xbox or Switch pictures (`docs/button-pictures.md`): keys seen in Sparks of Hope's menu, battle and tutorial and Kingdom Battle's title and notices (issue 0041); a virtual Xbox pad of SDL's gets Xbox ones; a change from keyboard to pad in play and a real pad are not tried |
| S011 | The port's options in the game's own menus | partial | S002 | G001 | Plan 0005: full screen, frame rate, resolution, button pictures, confirm button and choosing the game files again; reached from the title and the pause menu; a mouse is not tried; QUIT GAME in the pause menu and the settings asks and ends cleanly, also in a battle (plan 0032), not run in the add-ons |
| S016 | Kingdom Battle runs in the same port, with frame rate and resolution settings | partial | S013 | G005 | Plan 0007: title screen, menu, new and saved file, opening film, walking in Ancient Gardens, chapter 1 with its two battles, the hub and the first battle of chapter 2 won, judged by eye; its sound recorded, not listened to, without clipping or gaps in play; 30 or 60 pictures a second with the clock, walking, animation and films at their speed; 720p to 4K, a battle at 4K with 60; the port's settings in the game's Options page, and Xbox or Switch pictures of buttons; a choice between the two games at the start; one press skips the warning and logos; QUIT GAME at the title and in the pause menu, not run in the add-on; nothing after that is tried |
| S012 | 60 fps on the ROG Ally | partial | S008 | G003 | Plan 0002: castle, first battle and standing on Beacon Beach; walking there is 54 to 57, the winter world 49 to 55; free cores add 2 to 3 but are off (plan 0004) |
| S014 | A window, a controller and the keyboard | partial | S002 | G001 | Fedora, headless Gamescope: window, F11, closing, menus and walking with the keyboard; `bootstrap.py --built` and the desktop entry start it and it closes cleanly; a virtual Xbox pad drives the menus, the pause menu, walking and a round of battle; a real one is not tried |
| S018 | The port finds and installs its own updates | partial | S011 | G001 | Plan 0008: the cards look, say what came of it and turn the daily look off; a build that calls itself 0.4.0 installed 0.5.0 from the real page and started it, on Fedora and as the Windows ZIP under Wine (`tools/check_update.py`); nothing tells of a new version outside the settings |
| S017 | A window asks for the player's files and says what is wrong with them | partial | S001 | G001 | `docs/game-files.md`: the files of either game, one game with the other's update, another game, an add-on, wrong keys, a key file without the header key or master keys, and missing files; opened from the menus of both running games; files dropped on it; its file dialog is not tried |
| S013 | The Switch runtime is a separate shared repository | verified | none | G004 | `external/switchport` |
| S015 | The knowledge of the game's program is a repository of its own | verified | none | G004 | `external/decomp`, `external/kingdom-battle-decomp` |
| S019 | A Linux package that starts on other systems | partial | S014, S017 | G001 | `docs/linux-package.md`: glibc 2.35, no library of the build machine; started on the ROG Ally; a visible window and other distributions are not tried |
| S020 | A Windows version | partial | S014, S017 | G001 | Plan 0010, `docs/windows-package.md`: under Wine the setup window, a battle in each of the two games, and an update of itself; a player reports that 0.1.2 runs well on Windows 11 with an AMD card (RecompLauncher 231688), two with NVIDIA cards that the screen stays black up to 0.2.2 (issue 0020), and one that 0.3.0 plays on Windows 10 with a GeForce RTX 3080 (GitHub issue 4) |
| S021 | No stutter from translating code or building shaders | partial | S001 | G006 | Plan 0011: on the ROG Ally the very first start is free of it up to the first battle; places no list knows yet still stutter once |
| S022 | The game's language as a setting | partial | S014 | G001 | `docs/language.md`: changes at once in Sparks of Hope (German, French, English seen); Kingdom Battle has its own menu for it; the other languages of Sparks of Hope have not been looked at |
