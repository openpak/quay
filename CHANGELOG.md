# Changelog — Quay (OpenPak fork)

Only OpenPak's changes are listed; everything else is upstream. `git log` stays the source of
truth. Tags are `vX.Y.Z`; `v*.*.*` publishes a GitHub Release (`nightly` is a rolling pre-release).

## v0.4.10 — 2026-12-15

- Fix blank friend names and a crash when checking whether a private host is a friend. Two Linux clients joined the same Mario Kart 8 room.

## v0.4.9 — 2026-11-30

- Build (macOS): guard `keyboard_default_mapping()` body inside `#if BOOST_OS_LINUX || BOOST_OS_BSD || BOOST_OS_WINDOWS` so macOS builds compile cleanly instead of referencing undeclared `ch`/`kEnter`/`kUp` after `#else return {}; #endif`.

## v0.4.8 — 2026-11-29

- Upstream Cemu Tier 1 bug-fix cherry-picks (all OpenPak networking, DNS profile redirection, identity, and `nn_act`/`nn_ec` hooks preserved):
  - Network: `nsysnet` blocking `accept()` + NSSL context locking and bounds checks (`1f29e853`); `nlibcurl` rework for Wii U struct/enum accuracy (`83904818`) and `settings.xml` proxy override (`3b103161`)
  - Title shutdown & HLE state reset: `CafeStaticVar` module-lifetime guest allocations (`bb28394c`, `a3c4d359`), closing open IPC handles and cleaning up `coreinit`/GX2/H264/HLE/queue state across title exit and relaunch (`f3f85d9e`, `5b430d65`, `0fa6cd02`, `bfb15452`, `fe5ef4bf`, `02b5f211`, `9bfdf816`, `2d600762`), `nn_sl` module registration (`c15df109`), and avoiding crash in `OSFreeToSystem` on title exit (`0df18ba8`)
  - Graphics & CPU: Vulkan async pipeline compile race fix (`feb7c7b0`), Vulkan identity views for framebuffer attachments (`2f49c079`, Vulkan files only), Latte guard for invalid GS copy shader (`5a0430b7`), and PPCRec invalidation range tracking & `STWCX`/`FMSUB`/rotate instruction fixes (`922f6179`, `04eaa92a`)

## v0.4.7 — 2026-11-09

- Network: guest DNS (`nsysnet` `gethostbyname`/`getaddrinfo`) resolves through the applied OpenPak network profile's `redirect.*` (overrides, exact names, families; `never` names stay on the host's resolver). Before, every guest lookup went to the host's DNS, so the NEX NAT check (`nncs1/nncs2.app.nintendowifi.net`) reached Nintendo's dead servers instead of OpenPak and never completed. The wiiu profile now sends `nncs2` to OpenPak's second address. Built-in fallback (no profile fetched or cached) redirects nothing, as before. prds#166

## v0.4.6 — 2026-11-09

- Input: the keyboard now has a default layout for the Wii U GamePad and the Pro Controller (`keyboard_default_mapping`): WASD left stick, TFGH right stick, arrow keys D-pad, IJKL as X/B/Y/A (I up, K down, J left, L right), Q/E L/R, Z/C ZL/ZR, Return Plus, Backspace Minus, O Home, R/Y stick clicks (Linux and Windows key codes; none on macOS). Upstream's `set_default_mapping` had no Keyboard case, so a keyboard added to a controller stayed unbound and games ignored it
- A saved keyboard controller with no mappings at all gets that layout when the profile loads, so a profile created by opening the Input settings and never mapping anything now works

## v0.4.5 — 2026-11-07

- nn_act: `Finalize` implemented (drops the Initialize reference count; it was an unsupported call returning 0)
- nn_ec: the `ShoppingCatalog`, `Query` and `DateTime` constructors and the first two destructors return their this pointer instead of 0, so a title that builds them no longer dereferences null
- Minecraft: Wii U Edition needs the Mii resource files (`FFLResMiddle.dat` and `FFLResHigh.dat` of system title 0005001b10056000) under `mlc01/sys/title/0005001b/10056000/content`. Without them its FFL init fails and the game dereferences null right after init (the crash seen after `nn_act.Finalize`)

## v0.4.4 — 2026-11-07

- OpenPak sign-in: account.dat MiiName is written as the 11 UTF-16 units Account::ParseFile requires, and ASCII is decoded with 7 bits; before, every signed-in OpenPak account failed to load and Quay silently ran the offline first account (no NEX traffic), with a garbled Mii name. Accounts signed in with an earlier build: sign in again (or fix the MiiName line in account.dat)
- imgui: advertise a gamepad to ImGui (`ImGuiBackendFlags_HasGamepad`) and clear the legacy NavInputs each frame; ImGui 1.89 ignored controller navigation without the flag, so the software keyboard could not be used with a controller

## v0.4.3 — 2026-11-04

- Cemu rebranded to Quay across CI, build, packaging, GUI strings and docs; the AppImage and
  macOS packaging steps now use the renamed `org.openpak.quay.*` and `quay.macos.entitlements`
  files (the rebrand left both pointing at the old names, so the nightly packaging failed)
- napi_act: the nex_token host resolves to IPv4; over-long host, password or token refused
- Unsupported HLE calls logged once per export on every CPU path
- openpak-client bumped to 056de92 (shared library; Account.h became WiiUAccount.h)
- Nightly builds that run only when the source changed; upstream sync of 2026-10-24

## v0.4.0 to v0.4.2 — 2026-09-23 to 2026-09-26

- Network Service choice OpenPak next to Nintendo, Pretendo and Custom; network profile fetch
  at launch; Wii U family UX
