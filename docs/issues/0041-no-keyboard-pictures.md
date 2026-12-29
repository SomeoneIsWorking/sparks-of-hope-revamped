---
id: 0041
title: A player at the keyboard is shown buttons of a controller
status: investigating
symptom: prompts show Xbox or Switch buttons while playing with the keyboard, so the keys have to be guessed
state_items: [S014, S016]
tags: [input, interface, keyboard]
created: 2026-12-29
updated: 2026-12-29
---

The user, 2026-12-29. What it should be, in both games:

- Every prompt shows the key that does it: in battle, while exploring, in menus and tutorials, and where a text names a button.
- The pictures follow the keys as they are bound, also when that changes.
- They change between keyboard and controller at once with what was used last.
- The art is the shared set of `port-assets`; what is missing is added there.

The port has no way to bind other keys and does not use the mouse, so today there is one set of keys to show.

Done (2026-12-29): with the keyboard, both games show its keys, taken from the one list that also reads them; the arrow keys were added to `port-assets`. Automatic follows what was used
last, and "Keyboard" in the settings keeps the keys. `docs/button-pictures.md` has how.

Seen: Sparks of Hope's title, a battle's start and a tutorial at 4K; Kingdom Battle's title and notices. Not seen: Kingdom Battle's battle and its sticks' pictures, and the change
between keyboard and pad during play. Kingdom Battle's picture of a pressed stick stays, as nothing says which stick it means.

In 0.5.0 (2026-12-29).
