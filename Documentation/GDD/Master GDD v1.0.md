# Master GDD v1.0

**Approved:** 2026-12-14 | **Owner:** Project lead | **Scope:** Independent PC combined-arms FPS

## Vision and design principles
Create an original spiritual successor to Battlefield 2 Complete Collection v1.50 in Unreal Engine 5. Preserve first, improve second, reinvent only when necessary. Modernize presentation, networking, accessibility and technology without replacing deliberate infantry movement, fixed class roles, teamwork or combined arms. Set the fictional conflict in alternate-history 2007. Use original IP, original maps and independently created or appropriately licensed assets. BF2 is a reference, not a distribution dependency. No modern hero mechanics, universal weapons, battle passes or immersion-breaking cosmetics.

## Content and launch scope
Full 1.0 is targeted at functional content parity with BF2 base game, Special Forces, Euro Force, Armored Fury and official patch additions. Ten launch faction equivalents, seven classes, 30 original map environment counterparts, up to 64 players. Two additional conventional factions (US Army and Russian Armed Forces) reserved for post-launch; twelve planned factions total. See [[Registers/Content Register]]. Exact original inventory and variants require audit; this is a parity target, not a certification that all entries have been identified.

## Weapons and infantry equipment
Fixed faction/class configurations and optics; no attachment customization. Two tiers of class-specific sidegrade unlocks; no paid advantages. Preserve all original playable weapon/equipment roles, including suppressed variants, grenade launcher configurations and expansion items. Special Forces gear (grappling hooks, ziplines, gas masks, tear gas and flashbangs) is map/kit dependent; night vision on applicable night maps. Model and audio assets may be shared by configurations. See content register for seed inventory.

## Ground, air, naval and commander assets
Preserve original gameplay vehicle families, civilian vehicles, crew seats and roles, reconnaissance aircraft and two-seat aircraft cooperation. Vehicles spawn at fixed map points, have no ownership, automatic repair or customization. Engineer/supply/appropriate station repairs, directional armor, destruction, aircraft rearming at bases, countermeasures, amphibious movement, joystick support; third-person vehicle camera subject to server options. Accessible hybrid flight/ground handling rather than full simulation. Preserve fixed emplacements and static carriers. Commander assets are physical, destructible and repairable.

## Maps and modes
Thirty independently designed environments reference the original combat archetypes, not copied layouts. Where appropriate, provide 16/32/64 player-specific layouts. Data defines factions, flags, tickets, vehicle spawns, commander assets, special equipment, infantry-only settings, AI navigation, sound and lighting, and boundaries. Conquest, Conquest Assault, Double Assault where applicable, infantry-only setting, offline and co-op Conquest, LAN. No campaign, Rush, TDM, extraction or battle royale at launch.

## Infantry movement, combat and health
Limited sprint and gradual stamina recovery, heavy/light kit differences, jumping costs stamina, standing/crouch/prone, swimming, ladders, parachutes, weapon transition after sprint. No sliding, tactical sprint, parkour or advanced vaulting initially. Benchmark reference movement, accuracy and transition values. Weapon-specific recoil, stance/movement-dependent dispersion, accuracy recovery, fixed aiming sights, finite magazines, hit-location damage, armor and server-configurable friendly fire; server-authoritative hit registration with latency compensation. Avoid exaggerated suppression blur and abusive stance transitions. No passive healing, self-revive, bleeding or limb injury systems. Medic bags and revives, limited revive window, ticket consequences and controlled spawns. Preserve dropped-kit exchange and appropriate vehicle-based support abilities.

## Seven classes
Assault (heavy, frontline), Anti-Tank (heavy, counter-armor), Support (heavy, ammunition), Medic (light, healing/revive), Engineer (light, repair), Special Ops (light, reconnaissance/sabotage), Sniper (light, ranged). Verify original kit variations and armor exceptions. Classes are selected at spawn.

## Squads, commander and communications
Six-person squads (one leader, five members). Leader-only squad spawning, custom names, private squads, leadership transfer, joining mid-round, squad orders, requests, and lone-wolf play permitted. One actual player commander per team, application/rank priority and mutiny voting; tactical map, scan, UAV, artillery, supply and vehicle drops, orders and requests, team-performance scoring. Asset destruction/repair controls associated abilities. Contextual radio calls, spotting, team/squad/global text, squad and commander-to-leader voice. Optional proximity voice is an improvement candidate, not required for launch parity.

## Audio, visual presentation and UI
Near 1:1 BF2 sonic identity is a critical creative target, subject to rights. Seek licensed recordings, independently license identified source libraries, or recreate acoustic characteristics with original recordings. Prioritize weapons, radio, vehicles, aircraft, ambience, impacts, commander and UI cues; no unauthorized game audio in distributed builds or repositories. See [[Registers/Audio and Asset Provenance]]. Modern realistic materials, lighting, shadows, animation and scalable visuals; preserve clarity. Selective destruction, destructible bridges and commander assets, restrained gore, optional ray tracing, map-specific weather/time. Original UI for deployment, tactical map, commander, squads, server browser, profiles, unlocks, scoreboard, results and options; minimal in-game HUD.

## Progression, servers, anti-cheat
Persistent accounts, ranks, two unlock tiers, badges (including veteran/expert), ribbons, medals, service awards, per-class/vehicle/commander/squad statistics and leaderboards. No seasonal resets, prestige or battle passes. Player stats website is optional. Dedicated community servers on Linux/Windows, browser, passwords, rotation, ticket/player settings, friendly fire, infantry-only, bots, reserved slots, remote admin, kicks/bans, votes and ranked/unranked options. Offline/LAN work without central service. Server authority, validated movement/combat, authenticated ranked servers, abuse throttles, audit logs, reporting, moderation/appeals, secure progression; anti-cheat provider to evaluate.

## AI, replay and modding
Infantry, objectives, class assistance, vehicles and aircraft, squads, commander AI, difficulty settings and co-op/offline play use shared gameplay systems. Broader bot layout support is a proposed improvement. Spectator/replay support and custom maps/server configs included in design; extensible factions, gear and modes long-term, full SDK timing unresolved.

## Engineering and delivery
See [[TDD/Technical Design v0.1]] and [[Roadmap/Milestones]]. Initial 64-player cap, 30 Hz server target to validate, 60 FPS baseline target on defined hardware, scalable settings, adjustable FOV, ultrawide and supported controllers/joysticks. Development starts with a small networked greybox prototype. Full release scope is ambitious and not a schedule or guarantee.
