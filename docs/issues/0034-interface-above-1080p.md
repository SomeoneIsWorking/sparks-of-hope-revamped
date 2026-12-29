---
id: 0034
title: Parts of the interface are misplaced or cut above 1080p
status: investigating
symptom: above 1080p speech bubbles in the world are cut off at the sides, the prompt at a battle's start leaves the screen, and the title's green ribbon covers the name of the menu entry
state_items: [S009]
tags: [graphics, interface]
created: 2026-12-29
updated: 2026-12-30
---

GitHub issues 1 and 6, RecompLauncher 239359 (0.4.0; RTX 3080 on Windows, RTX 4090 on Linux, a Steam Machine). The user sees them on an AMD card too. All is right at 1080p and 720p.

What Lexyana82 measured:

- **Speech bubbles**: the shader gets cutting planes for 1920x1080 in the middle of the larger picture, so at 2560x1440 all left of x = 320 is gone. This is what issue 0031 is about.
- **Prompt of the first fights of Beacon Beach**: at 2160p its right edge is near x = 4043 of 3840. Right at 1440p.
- **Title, SETTINGS chosen**: the ribbon is about 85 pixels too low at 2160p, less at 1440p. The label itself is right.

The three patches that came with it correct numbers on their way to the card, by shader and place. The cause is in how the game works these places out.

Another player saw text scroll oddly in some text boxes at 4K, without saying which.

**Cause** (`docs/interface-areas.md`): areas that belong to a place in the world are 1920x1080 whatever the picture is, and a size that follows its content is measured in the picture's pixels
and scaled once more. **Fix**: `src/sparks_of_hope/interface_areas.*`. Seen right at 4K on 2026-12-29: the title's ribbon and "HERE WE GO!". A speech bubble and the odd scrolling have not been seen.

In 0.5.0 (2026-12-29).

Confirmed by a player at 4K on an RTX 5080 with Windows (RecompLauncher 239359, 0.5.0, 2026-12-30): no problems left there in the intro. The odd scrolling of text is still not found.
