<p align="center">
    <img src="thumbnail.png" width="512" alt="GRAD Inspect Cycle">
</p>

<p align="center">
    <a href="https://reforger.armaplatform.com/workshop/77D4A2E617580048">
        <img src="https://img.shields.io/badge/Workshop-Arma%20Reforger-orange.svg?style=flat-square" alt="GRAD Inspect Cycle on the Workshop">
    </a>
    <a href="https://www.bohemia.net/community/licenses/arma-public-license">
        <img src="https://img.shields.io/badge/License-APL-red.svg?style=flat-square" alt="GRAD Inspect Cycle License">
    </a>
</p>

# GRAD Inspect Cycle

## Summary
GRAD Inspect Cycle is a mod for Arma Reforger that steps through the interaction points of a weapon while you inspect it. Press **Left Shift + R** and the view turns to the next point: muzzle, bayonet, magazine, fire mode, optic and so on. **Left Ctrl + R** goes back to the previous one.

In the unmodded game, you have to find each point with the mouse.

## Features
- Next and previous point, the selection wraps around at both ends
- Turns the view to the selected point and selects its action
- Works with the points of the weapon, its attachments and its magazine
- The mouse takes over again at any time
- Keys can be changed in the settings, an on-screen hint shows them during inspection
- No dependencies

## Usage
1. Hold **R** to inspect your weapon.
2. Press **Left Shift + R** to go to the next point, from the muzzle to the stock and then from the start. **Left Ctrl + R** goes the other way.
3. Use the action as usual, e.g. hold **F** to detach the magazine.

Move the mouse to look around freely again. The next press continues from the point you are looking at.

Both keys can be changed in the settings under Equipment, "Next / Previous interaction point (while inspecting)". There are no default gamepad buttons.

## Good to know
- The mod has to be loaded on the server. Players download it when they join.
- Only points with an available action are included. Points on the far side of the weapon, e.g. the fire selector of an AK-74, are included after you turn the weapon with **R**.
- Outside of inspection, Left Shift + R and Left Ctrl + R still reload.
- With some weapons the head cannot turn far enough to center a point, e.g. the safety of the PKM while crouched. The point is selected anyway.
- If you pass out during an inspection while looking down at the weapon, the game can refuse to inspect a weapon again after you wake up. This also happens without the mod.
- Tested with Arma Reforger 1.9.0.42, hosted and on a dedicated server, also together with GRAD Quick Slot Interrupt. Not tested together with other mods that change the weapon inspection.

## For modders
These classes are modded:
- `SCR_InteractionHandlerComponent` (`GetOverrideListReferencePoint`, `GetManualOverrideList`, `OnPostFrame`)
- `SCR_CharacterControllerComponent` (`GetInspectTargetLookAt`)

Points come from the action contexts of the weapon, its attachments and its magazine, so modded weapons need no extra setup.

Everything runs on the machine of the player, the mod itself sends nothing over the network.

## Links
- Workshop: https://reforger.armaplatform.com/workshop/77D4A2E617580048
- Discord: https://discord.com/invite/ZDqp45q
- Website: https://gruppe-adler.de/home

## License
GRAD Inspect Cycle is licensed under the [Arma Public License (APL)](https://www.bohemia.net/community/licenses/arma-public-license).
