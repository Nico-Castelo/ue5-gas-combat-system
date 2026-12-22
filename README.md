# Blade — Gameplay Ability System Combat Project

A Sekiro-inspired melee combat project built with Unreal Engine 5.9 and C++. It's a demonstration of combat and gameplay systems built around Epic's Gameplay Ability System. The project is actively in development.

This project is part of my journey learning the Unreal Engine 5 ecosystem, C++, and Blueprints through self-directed study and the Tom Looman Unreal Engine 5 C++ course.

The main goal of the project is to build a strong understanding of the Gameplay Ability System and learn how to design solid gameplay architectures and maintainable codebases. Another important goal is learning how to build systems that are not only technically robust, but also easy for other team members to use and extend. Where appropriate, gameplay systems expose functionality through Blueprint — montages, Gameplay Effects, and Gameplay Cues for VFX and sound — simulating working with artists and other non-programmers so they can configure those pieces without modifying the underlying C++ code.

# Project Features

* Third-person melee character movement
* **Enhanced Input**
* Shared character base for player and AI
* Custom `AnimInstance` implemented in C++ and shared by player and AI
* WeaponTraceComponent - Actor component to enable traces and send gameplay events
* **Gameplay Ability System**
  * AttributeSet (Health, MaxHealth, Posture, MaxPosture, MoveSpeed)
  * Light attack — a three-hit combo montage. Animation notifies open a hit window for socket-based weapon traces
  * Block — a blocked hit deals posture damage instead of health. `UBladeCombatStatics` determines whether a hit lands cleanly, is blocked, or is deflected
  * Hit reactions
  * Evade — directional dodge montages with root motion
  * Sprint — held ability that overrides movement speed through a Gameplay Effect
* C++ & Blueprint integration
* Sword combat animation set
* Duel AI using Behavior Trees — the enemy shares attack, block, hit reaction, death, and posture break abilities with the player. It does not evade or sprint
* Lock-on and directional strafe movement
* Attack combos
* Parry / deflect mechanic for both the player and the enemy
* Posture break into a knockdown. The character gets back up after a few seconds and posture resets
* Posture regen via GAS MMC
* Health and posture UI. Player bars on the HUD and enemy bars above its head after the first hit
* Hit feedback through Gameplay Cues and hit stop (placeholder VFX and sound)
* Attacks track the lock-on target with Motion Warping

# Planned / WIP

* Executions on a knocked down enemy
* Refine the sound and VFX for clean hits, blocks and deflects. Licensed pack assets are excluded from this repository
* The current animation pack stays until the combat loop is finished. Switching packs is a later call, not the next step
* Improve hit detection and the lock-on component

# Status

The core 1v1 duel is playable in Unreal Engine 5.9. The enemy can now deflect up to two attacks in a row and raises its guard after taking two clean hits in a row.

I'm working on the timing of the enemy's defense and on making hits, blocks and deflects easier to tell apart. Gameplay Cues and hit stop are already in place, and I'm still tuning the sound and visual effects.

# Credits

The sword animation pack was created by 9CG. The pack contains raw animations, which has given me the opportunity to learn how to build a basic combat animation setup, integrate the animations into Unreal Engine, and fine-tune them for the project. It is a paid asset pack and is not included in this repository.

The combat sound effects are layered and edited from two Fab packs: Free Realistic Sword Sound Effects Pack by Modern Monkey Studios and Slash Trail by SoftTofu. Both are under the Fab Standard License, so neither the packs nor the sounds built from them are included in this repository.
