# Upscaling

The option UPSCALING has FSR 1 enlarge the scene, from 67, 59, 50 or 33% of the picture's width and height. The interface and text keep the picture's size (`docs/picture-size.md`).

- **What the engine gives.** Both games draw a scene, smooth its edges with FXAA and stretch it into the picture with one triangle that also grades the colors; the interface comes
  after. No frame has motion vectors or a jittered camera, so FSR 2 and 3 have nothing to work with. (`external/decomp/docs/notes/picture-size.md`, From the scene to the picture)
- **The scene's size** is the engine's own setting, five sixths in Sparks of Hope on the console. `PictureSize::set_scene` replaces the function that sets it and writes it between
  two pictures. Off means the whole picture in both games.
- **The pass** is found by `find_scene` (`src/snowdrop/upscaling.*`): a triangle that reads a table of 32x32x32 colors and a smaller picture of the target's shape. switchport's
  `Upscaler` runs both parts of FSR 1 before it, and the pass reads the result in the scene's place, so it only grades.

Check in a hidden run: `SPARKS_PICTURE_UPSCALING=1` to `4`, or `/upscaling?1` during the run, then `/frame`; `/draws` says "the scene is enlarged from".
