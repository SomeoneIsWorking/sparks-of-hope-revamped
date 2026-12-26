---
id: 0025
title: Shadows change at an odd distance in the first scene
status: resolved
symptom: the distance at which shadows appear looks wrong in the kingdom, the first scene after starting the game
state_items: [S003, S009]
tags: [graphics, shadows]
created: 2026-12-26
updated: 2026-12-26
---

Reported by the user on 2026-12-26 from playing; the device was not named. Taken to be Peach's Castle in Sparks of Hope, where a new game starts.

Seen in the user's running game on Fedora the same day, at 1440p by the castle gate, and in a hidden run: a large shadow ends in a straight line across
the ground, the line moves with the player, and more of the shadow comes as one walks on. Small things such as a rabbid have no shadow beyond it.

Cause: `ImageStore::view` of switchport read the engine's layer count of 0, which stands for all, as 1. The sun's shadows are four layers, here up to
22, 48, 85 and 166 units from the camera, and only the first was read, so every shadow ended where it does. Textures lost their smaller levels the same way.
Fixed there (its issue 0028). In the castle grounds a rabbid, the bushes and the castle's own towers now have their shadows from afar.

A player on Linux with an NVIDIA card (GitHub issue 1, 2026-12-26) says that shadows from the middle distance on move and are cut off. That fits this fault, which 0.3.0 still
has. In 0.3.0 pieces of a tower's shadow also come and go at the right edge of the screen as the camera turns by the castle, which main does not do. Unconfirmed for that player until a release has the correction.

Confirmed as the cause on an NVIDIA card too: Lexyana82 (GitHub issue 4, 2026-12-26) found misplaced shadows with 0.3.0 on a GeForce RTX 3080 and, independently, the count of 0 taken as 1 for the
shadows' layers. The correction, switchport `e8bec7b`, is in the version after 0.3.0.
