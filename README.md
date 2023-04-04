## Pogxel
---
### A minimalistic, free program for basic sprite design and animation
---
#### Authors: Joren Larm, Isaac Glover, Samuel Powell, Spencer Robinson, Charles Knudson
##### Inspired by Aseprite: https://www.aseprite.org/
##### Created in partial fulfillment of the requirements for CS-3505, Spring 2023, University of Utah

---

#### Info

* serialization info: https://doc.qt.io/qt-6/qtcore-serialization-savegame-example.html
* stylesheet info: https://github.com/Alexhuszagh/BreezeStyleSheets
* all sprites imported, exported, loaded or saved MUST use square dimensions in powers of two, up to 256.
* import spritesheet option in File menu will place a selected png on the current layer
* exporting a spritesheet will deliver a horizontal png grid of all frames (flattened to images)

#### Alpha Meeting Notes

* build a partitioned UI from scratch
* merge animation POC (Sam) with composite frame (Charles) -- use image layers as frame display
* incorporate working layer (Isaac) with Editor class
* basically copy joren's UI code into the UI in its own section of the layout

#### Issues/Nuances

* files in project are prefixed with [category]_[classname] for programmer sanity with organization due to time constraints on making actual directories work with qmake -- this MUST be reverted before submission
* having zero frames in the timeline is not allowed (prevented in code)
* having zero layers in a frame is not allowed (prevented in code)
* save/load should have support for auto-generating a project from sprite sheet given dimensions, loading .ssp (sprite sheet project [JSON]), .pog (full pogxel project with layer support [more extensive save [JSON]]), and exporting/importing .pngs as a project or to a layer -- this will make or break the usefulness of the app (.ssp implemented, still need others)
