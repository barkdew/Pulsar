# Legacy Pack Revival
This is the source code for Legacy Pack Revival v2. It is a fork of Pulsar, and uses features from other forks as listed in Licensing.

If you are planning to use this code for your own project, this information is needed:

Countdown Mode, while also loading a separate GCT, uses its own Code.pul. You can find any changes made in that by searching comments containing CTDN. The GCT can be found in the CORE pack in lpr\CORE\CTDN, which is modified from the one made for [Japanese CT Collection Reboot](https://mkwiiki.org/wiki/Japanese_CT_Collection_Reboot).

The Mega TCs flag has been repurposed for enabling gameplay differences in Hack Pack v6. These are the No Bullet Bill Icon code by [AmiTami](https://github.com/Ami-Tami), and removing Bloopers/POWs/TCs from the item roulette. The Ultra Mini Turbos flag was initially repurposed for Hack Pack vX support, which was never finished.

## Editing text without rebuilding Config.pul
`RaceAssets.szs` contains a text file, `message/Config.bmg`. Any text in it replaces the text with the same ID in Config.pul and in the game, both in the menus and in races. It is read once when the game starts. If the file is missing or broken, Config.pul's text is used as before.

To add or change texts with [Wiimm's SZS Tools](https://szs.wiimm.de/):
1. `wszst extract RaceAssets.szs`
2. `wbmgt decode RaceAssets.d/message/Config.bmg`, then edit `Config.txt` next to it. It is written like `PulsarBMG.txt`, but write the actual CC instead of `{CC}`.
3. `wbmgt encode RaceAssets.d/message/Config.txt --overwrite`, then move `Config.txt` out of the folder.
4. `wszst create RaceAssets.d --overwrite`

Good to know:
- The packs share the `RaceAssets.szs` in `lpr/CORE/Assets`, so a text in it changes in every pack. For a single pack, put a copy of `RaceAssets.szs` in that pack's own `Assets` folder.
- These texts also replace the ones set with "Edit Pulsar BMGs" in the pack creator, so only add the ones you want to change.
- Leave track and cup names in Config.pul. Their IDs depend on the order of the tracks and would no longer match after a track update.

## Licensing
All source code in this repository is licensed under GPLv3. See LICENSE.

[Pulsar](https://github.com/MelgMKW/Pulsar) is licensed under MIT. See LICENSE_pulsar.

Features are borrowed from [OptPack](https://github.com/Optllizer/OptPack) under MIT. See LICENSE_optpack.

Features are borrowed from (unfortunately) [Retro Rewind](https://github.com/Retro-Rewind-Team/rr-pulsar) under GPLv3. See LICENSE_rr.

Features are borrowed from [Yosh's Track Pack DX](https://github.com/YoshTaku/ytpdx3) under MIT. See LICENSE_ytpdx.

# Pulsar

Pulsar is a Mario Kart Wii Kamek-Based engine to create CT distributions. It comes with its own [software](../main/PulsarPackCreator/Executable) to aid in building custom distributions, and multiple quality of life features:

Core:
- Cup select expansion
- Settings that are directly modifiable in-game, including in friend rooms
- Up to four time-trial modes (150cc, 150cc feather, 200cc and 200cc feather)
- Ghost saving on all tracks and all four modes (on the SD on console and on the NAND on dolphin)
- Support for staff ghosts should the creator make them
- KO mode
- OnlineTT mode
- LEX support
- [XPF support](https://github.com/Gabriela-Orzechowska/LE-CODE-XPF) (from Gabriela)
- [USB GCN Support](https://github.com/Gabriela-Orzechowska/MKW-Cosmos/blob/main/code/System/WUP028.hpp) (from Gabriela)


UI:
- A speedometer that is flush with the game UI
- In-game crediting of track authors
- Between Races Change Combo, which has its own UI along with a randomize button
- Team selection, where the host of a room can manually set the team of each player. Moreover, team VS has been edited to play exactly as normal VS while keeping the coloured minimap icons and the scoreboard after races.
- Boot in wiimmfi directly
- Better ghost replay which allows multi ghost watching and point-of-view switching


Sound:
- BRSAR entry size patch to make all brstms loop normally
- Conditionnal channel switches; the game will only switch channel (on Koopa Cape for example) if the currently playing brstm has at least as many channels as the brsar entry requires.
- BRSTM Volume, much like it works in CTGP by editing byte 0x3F of any BRSTM
- BRSTM expansion
- Optional Music speedUp on final lap (the music is sped up when you cross the line instead of switching to the fast lap version)


Gameplay:
- 200cc support
- Ultra Mini-Turbos
- Mega TCs
- CLF78 and stebler's feather
- Support for custom CC distribution
- COOB (both kHacker35000vr's and Riidefi's versions)


Network:
- Rooms that can only be joined by people on the same pack (including the same version)
- A much faster Host Always Wins where the host selects the next track directly in the race.
- Worldwides that work as on vanilla
- The features that impact gameplay the most (200cc, UMTs, feather, mega TCs) can be turned off in the software when making your distribution. Pulsar can also be used as a base to add your own features. CTTP is such an example. The software only outputs the tracks and a config file, but the code binaries can be modified to fit your needs.


Credits:
- Treeki for [Kamek](https://github.com/Treeki/Kamek/tree/master). The engine has been ever so slightly modified to create a new output format which combines the usual 4 binaries. 

# Yosh's Track Pack DX

Hello, I am very stupid. I do not really use GitHub, but here is the source code for YTPDX v3.

Thank you to Optllizer for the OptPack source code. I would also like to thank the Retro Rewind & Insane Kart Wii team for the source codes to those mods as well. Most features are not from those mods, but I did look at the source codes for reference on how Pulsar works.
