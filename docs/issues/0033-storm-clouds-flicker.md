---
id: 0033
title: The storm clouds over Beacon Beach flicker
status: resolved
symptom: dark clouds in the sky of Beacon Beach flicker, also with a camera that stands still
state_items: [S003, S009]
tags: [graphics]
created: 2026-12-29
updated: 2026-12-29
---

GitHub issue 1 (0.4.0): a GeForce RTX 4090 on Linux and an RTX 3080 on Windows. The user sees it on an AMD card too (2026-12-27), so no driver's fault.

Lexyana82 took it apart there: the cloud's mesh, 165,996 indices, is drawn twice, first for its depth (vertex b9c9a314065bd0a5), then in colour (vertex
d376de995cba3b55) where the depth has to be equal. The two vertex shaders do not give quite the same depth here. A depth bias of 256 on the second hides it; that is a
workaround for one draw, not the cause.

**Cause**: both shaders were translated right. They work out the wobble in another order and differ in the last bit now and then, on the console too, whose 24-bit depth hides
it; the port keeps that depth as a 32-bit float. switchport issue 0032 has the details and the fix, `CoarseDepth`.

Shown on 2026-12-29 on an RX 6700 XT, 148 pictures of the storm's sky with the camera still: 47 had black holes of up to 4,473 pixels before, none after.
