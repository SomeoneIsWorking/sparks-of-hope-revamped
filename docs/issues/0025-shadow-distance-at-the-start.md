---
id: 0025
title: Shadows change at an odd distance in the first scene
status: investigating
symptom: the distance at which shadows appear looks wrong in the kingdom, the first scene after starting the game
state_items: [S003, S009]
tags: [graphics, shadows]
created: 2026-12-26
updated: 2026-12-26
---

Reported by the user on 2026-12-26 from playing; the device was not named. Taken to be Peach's Castle in Sparks of Hope, where a new game starts.

Seen in the user's running game on Fedora the same day, at 1440p by the castle gate, and in a hidden run: a large shadow ends in a straight line across
the ground, the line moves with the player, and more of the shadow comes as one walks on. Small things such as a rabbid have no shadow beyond it.

What is known:

- The engine keeps four shadow layers, here up to 22, 48, 85 and 166 units from the camera. The line is where the first ends.
- The rabbid and the trees are drawn into the second layer, so the layer is not empty; what reads it does not find them.
- Not the cause: the values the engine sets for a docked console (`PerformanceModeRunner`), each tried in a running game.
