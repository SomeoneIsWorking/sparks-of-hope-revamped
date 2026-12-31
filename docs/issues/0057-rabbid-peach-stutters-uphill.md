---
id: 0057
title: Rabbid Peach's skipping stutters going up a small slope
status: resolved
symptom: her skipping animation stutters while she goes up a small slope, not on the way down
state_items: []
tags: [animation, frame-rate]
created: 2026-12-31
updated: 2026-12-31
---

GitHub issue 11 (2026-12-31), a player on 0.6.7; system and frame rate not named.

**Cause (2026-12-31):** `main:0x2535a50` chooses between `Walk` and `Run` by the speed of one step, with no margin. At 60 pictures a second a follower's speed goes up and down by about 0.17
from step to step. Up a slope of 14 to 17 degrees Rabbid Peach slows to her limit of about 6.76, and the two animations took turns at every step. Down the slope she is faster than that.
At 30 the same climb changes once. The leading hero has the same choice at 8.0, between `Run` and `Sprint`.

**Fix:** the mean of the last two steps, `docs/hero-walk.md`. In the castle's garden up to eight changes in a row became one, as at 30.

Not the cause: the clips, which differ neither in length nor in step, and the smoothing of the slope, which goes by time.
