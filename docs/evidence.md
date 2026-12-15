# Evidence: quay

## Mario Kart 8 on Linux, 14 December 2026

The European base game and update v81 both crashed in GX2 when the title
submitted four pixel uniform words with a null source. Quay now ignores
that submission before writing the command header. Other uniforms follow
the existing path.

With Vulkan, update v81 and DLC v80, the game reached the v4.2 title
screen and the online tournament search returned an empty list. With
the single-core recompiler, the Mario Kart Stadium staff replay reached
lap three. Online ghost downloads, uploads and completed tournament
results remain unverified. Quay crashed on exit from Mario Kart TV in
one test and on quitting a replay in another.

## What works today

- Gate 0 (user-visible Cemu → Quay rename) has landed: `Quay` project and
  binary, `Quay` app identity and user-data directories, `org.openpak.quay`
  desktop and app ids, `X-OpenPak-Client: quay/…`, the Quay installer, and
  Quay release titles. The Cemu self-updater is disabled.
- Inherited from the Cemu fork, unchanged in behaviour: the OpenPak Network
  Service choice, network profile with signed redirect ceiling, OpenPak
  sign-in with Wii U identity install, and the OpenPak menu and window. These
  are described in `OPENPAK.md`.
- Verified 2026-10-27: Quay builds on Linux (`bin/Quay_release`, 49.7 MB
  ELF), launches to the first-run assistant with Quay strings, and boots a
  commercial title (New Super Mario Bros. U, `00050000-10101e00`) to in-game
  dialogs at 60 FPS on Vulkan. Window title `Quay <hash>`, Wayland app id
  `org.openpak.quay`, fresh user data in `~/.local/share/Quay`. Screenshots in
  the 2026-10-27 session notes.
- Fixed 2026-10-27 (uncommitted): `nex_token` hosts longer than 15 chars no
  longer truncate silently — Quay resolves them to IPv4 literals (console
  ABI keeps the field at 16 bytes) or fails the token loudly, as do
  over-long passwords/tokens. Splatoon (`00050000-10176a00`, Europe) boots
  to character select under the same build.
- Fixed 2026-10-27 (uncommitted): on the OpenPak service, DNS names in
  `nex_token` responses must sit inside the platform's signed ceiling
  (checked before resolving); IP literals pass (today's rows serve them)
  and other services keep their own trust. Semantics pinned by probe
  against the built library; NSMBU regression boot green.
- Fixed 2026-10-27 (uncommitted): missing HLE exports no longer vanish —
  called-but-unimplemented imports log `Unsupported lib call: lib.func`
  once on every CPU path (recompilers used to swallow them; the
  interpreter needed a flag), and debug builds list all missing imports
  at link time. NSMBU shows 33 called vs 92 imported-never-called; the
  menu inventory greps for exactly this.
- Not verified: no system title (Wii U Menu, Mii Maker) has booted — no owner
  firmware dump exists locally yet. The OpenPak Wii U servers have never been
  run from a console or an emulated game (the launch-time profile/ceiling
  fetch does succeed: ceiling v16, wiiu profile v1), so online play is not
  promised.

## Friends-only join regression check

Use two distinct OpenPak test users who are Wii U friends, separate data directories
and the same game update. For Mario Kart 8 EU, check for version 4.2 on both title
screens. Use a list with fewer than eleven friends to exercise the screen-name
buffer boundary. Also check a longer list when available.

1. Open Online – One Player, then Friends and Rivals. Check that the last
   friend's name matches the account. Refresh the list and check again.
2. Create a private room on one client. On the other, select the host and
   check that Join becomes available without a crash.
3. Leave the room and refresh. A stale or offline host must not remain joinable.

The guest supplies one 11-unit name buffer per requested friend. Clear only
that many buffers. For friends-only presence, both the host ID and the
relationship result must be in guest memory for the IPC call. A failed
lookup must leave Join disabled.

On 15 December 2026 two Linux Vulkan clients with eight friends each
displayed all eight names. With the host already waiting, the joining
client showed the checkered flag, offered Join and entered the room.
Both screens showed both players. This check did not cover a full race.

## Mario Kart 8 private race on Linux, 15 December 2026

Two Quay v0.4.10 Linux Vulkan clients with the European 4.2 update
and DLC selected Baby Park at 150cc with no items or CPU racers. Both
reached lap seven. The host crossed the finish line. The visitor saw
FINISH and the end-of-race message before an independent crossing could
be confirmed. Both displayed the same results and returned to course
selection. Both could then leave for Friends and Rivals.

Reversing the host reached lap five before a disconnect. Leaving either
kart on the grid also reproduced a communication error. Keep both
drivers moving when testing connectivity and record wrong-way warnings.
This check covers one race result. A full cup, repeatable finishes in
both roles and play with other editions remain unverified.
