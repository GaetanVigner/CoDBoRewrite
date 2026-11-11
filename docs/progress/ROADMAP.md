# Call of Duty: Black Ops: roadmap

Generated on 2026-11-11 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

21 of 255 imports run on `any360::sys`; 234 do not yet.

| Group | Calls to switch | Of which Any360 already has | Missing in Any360 |
|---|---|---|---|
| stateless | 36 | 36 | 0 |
| files | 26 | 26 | 0 |
| objects | 23 | 23 | 0 |
| threads | 31 | 31 | 0 |
| memory | 19 | 19 | 0 |
| xam | 87 | 87 | 0 |
| input | 5 | 5 | 0 |
| audio | 7 | 7 | 0 |

<details><summary>stateless: 36 calls</summary>

`DbgBreakPoint` `DbgPrint` `ExGetXConfigSetting` `KeBugCheck` `KeBugCheckEx` `RtlCaptureContext` `RtlCompareMemoryUlong` `RtlCompareStringN` `RtlFillMemoryUlong` `RtlImageXexHeaderField` `RtlInitAnsiString` `RtlInitUnicodeString` `RtlMultiByteToUnicodeN` `RtlNtStatusToDosError` `RtlRaiseException` `RtlTimeFieldsToTime` `RtlTimeToTimeFields` `RtlUnicodeToMultiByteN` `RtlUnwind` `RtlUpcaseUnicodeChar` `XGetAVPack` `XGetGameRegion` `XGetLanguage` `XamGetExecutionId` `XamGetSystemVersion` `XamVoiceClose` `XamVoiceCreate` `XamVoiceHeadsetPresent` `XamVoiceSubmitPacket` `XeCryptSha` `XeKeysConsolePrivateKeySign` `XeKeysConsoleSignatureVerification` `__C_specific_handler` `_snprintf` `_vsnprintf` `sprintf`

</details>

<details><summary>files: 26 calls</summary>

`FscSetCacheElementCount` `IoCheckShareAccess` `IoCompleteRequest` `IoCreateDevice` `IoDeleteDevice` `IoDismountVolume` `IoDismountVolumeByFileHandle` `IoInvalidDeviceRequest` `IoRemoveShareAccess` `IoSetShareAccess` `NtCreateFile` `NtDeviceIoControlFile` `NtFlushBuffersFile` `NtOpenFile` `NtQueryDirectoryFile` `NtQueryFullAttributesFile` `NtQueryInformationFile` `NtQueryVolumeInformationFile` `NtReadFile` `NtReadFileScatter` `NtSetInformationFile` `NtWriteFile` `ObCreateSymbolicLink` `ObDeleteSymbolicLink` `StfsControlDevice` `StfsCreateDevice`

</details>

<details><summary>objects: 23 calls</summary>

`KeResetEvent` `KeSetEvent` `KeWaitForMultipleObjects` `KeWaitForSingleObject` `NtCancelTimer` `NtClearEvent` `NtClose` `NtCreateEvent` `NtCreateMutant` `NtCreateSemaphore` `NtCreateTimer` `NtDuplicateObject` `NtPulseEvent` `NtReleaseMutant` `NtReleaseSemaphore` `NtSetEvent` `NtSetTimerEx` `NtWaitForMultipleObjectsEx` `NtWaitForSingleObjectEx` `ObDereferenceObject` `ObIsTitleObject` `ObReferenceObject` `ObReferenceObjectByHandle`

</details>

<details><summary>threads: 31 calls</summary>

`ExCreateThread` `ExTerminateThread` `HalReturnToFirmware` `KeAcquireSpinLockAtRaisedIrql` `KeDelayExecutionThread` `KeEnterCriticalRegion` `KeGetCurrentProcessType` `KeInitializeDpc` `KeInsertQueueDpc` `KeLeaveCriticalRegion` `KeQueryBasePriorityThread` `KeQueryPerformanceFrequency` `KeQuerySystemTime` `KeReleaseSpinLockFromRaisedIrql` `KeSetAffinityThread` `KeSetBasePriorityThread` `KeTlsAlloc` `KeTlsFree` `KeTlsGetValue` `KeTlsSetValue` `KfAcquireSpinLock` `KfReleaseSpinLock` `KiApcNormalRoutineNop` `NtResumeThread` `NtSuspendThread` `NtYieldExecution` `RtlEnterCriticalSection` `RtlInitializeCriticalSection` `RtlInitializeCriticalSectionAndSpinCount` `RtlLeaveCriticalSection` `RtlTryEnterCriticalSection`

</details>

<details><summary>memory: 19 calls</summary>

`ExAllocatePool` `ExAllocatePoolTypeWithTag` `ExFreePool` `KeLockL2` `KeUnlockL2` `MmAllocatePhysicalMemoryEx` `MmFreePhysicalMemory` `MmGetPhysicalAddress` `MmMapIoSpace` `MmQueryAddressProtect` `MmQueryStatistics` `MmSetAddressProtect` `NtAllocateVirtualMemory` `NtFreeVirtualMemory` `NtQueryVirtualMemory` `RtlFreeAnsiString` `RtlUnicodeStringToAnsiString` `XamAlloc` `XamFree`

</details>

<details><summary>xam: 87 calls</summary>

`ExRegisterTitleTerminateNotification` `NetDll_WSACleanup` `NetDll_WSAGetLastError` `NetDll_WSAStartup` `NetDll_XNetConnect` `NetDll_XNetGetConnectStatus` `NetDll_XNetGetEthernetLinkStatus` `NetDll_XNetGetTitleXnAddr` `NetDll_XNetInAddrToString` `NetDll_XNetInAddrToXnAddr` `NetDll_XNetQosListen` `NetDll_XNetQosLookup` `NetDll_XNetQosRelease` `NetDll_XNetQosServiceLookup` `NetDll_XNetRandom` `NetDll_XNetServerToInAddr` `NetDll_XNetStartup` `NetDll_XNetUnregisterInAddr` `NetDll_XNetXnAddrToInAddr` `NetDll_XNetXnAddrToMachineId` `NetDll_XnpLogonGetStatus` `NetDll___WSAFDIsSet` `NetDll_bind` `NetDll_closesocket` `NetDll_connect` `NetDll_inet_addr` `NetDll_ioctlsocket` `NetDll_recv` `NetDll_recvfrom` `NetDll_select` `NetDll_send` `NetDll_sendto` `NetDll_setsockopt` `NetDll_socket` `XCustomGetLastActionPress` `XCustomSetAction` `XMsgCancelIORequest` `XMsgInProcessCall` `XMsgStartIORequest` `XMsgStartIORequestEx` `XNetLogonGetTitleID` `XNotifyGetNext` `XNotifyPositionUI` `XamContentClose` `XamContentCreateEnumerator` `XamContentCreateEx` `XamContentGetDeviceData` `XamContentGetDeviceState` `XamCreateEnumeratorHandle` `XamEnumerate` `XamGetPrivateEnumStructureFromHandle` `XamLoaderGetLaunchData` `XamLoaderLaunchTitle` `XamLoaderSetLaunchData` `XamLoaderTerminateTitle` `XamNotifyCreateListener` `XamSessionCreateHandle` `XamSessionRefObjByHandle` `XamShowDeviceSelectorUI` `XamShowDirtyDiscErrorUI` `XamShowFriendRequestUI` `XamShowFriendsUI` `XamShowGamerCardUIForXUID` `XamShowKeyboardUI` `XamShowMarketplaceDownloadItemsUI` `XamShowMarketplaceUI` `XamShowMessageBoxUIEx` `XamShowSigninUI` `XamTaskCloseHandle` `XamTaskSchedule` `XamTaskShouldExit` `XamUserAreUsersFriends` `XamUserCheckPrivilege` `XamUserGetMembershipTierFromXUID` `XamUserGetName` `XamUserGetOnlineCountryFromXUID` `XamUserGetSigninInfo` `XamUserGetSigninState` `XamUserGetXUID` `XamUserReadProfileSettings` `XamUserWriteProfileSettings` `XexCheckExecutablePrivilege` `XexGetModuleHandle` `XexGetProcedureAddress` `XexLoadImage` `XexLoadImageHeaders` `XexUnloadImage`

</details>

<details><summary>input: 5 calls</summary>

`XamInputGetCapabilities` `XamInputGetKeystrokeEx` `XamInputGetState` `XamInputSetState` `XamUserGetDeviceContext`

</details>

<details><summary>audio: 7 calls</summary>

`XAudioGetSpeakerConfig` `XAudioGetVoiceCategoryVolume` `XAudioRegisterRenderDriverClient` `XAudioSubmitRenderDriverFrame` `XAudioUnregisterRenderDriverClient` `XMACreateContext` `XMAReleaseContext`

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: opt-in: `--any360_gpu=true`; the game draws its first scenes through `any360::gfx` at 60 FPS (1,400 to 1,700 draws a frame), on ReXGlue's kernel.

Still to do: make it the default renderer (today ReXGlue's Xenos emulation is), then drop the emulated GPU from the build.

- Check what is drawn against ReXGlue's GPU, scene by scene, beyond the first minute.

GPU features `any360::gfx` does not handle yet (40 of 323; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| command processor | MEM_WRITE_CNTR, COND_EXEC, EVENT_WRITE_CFL, DRAW_INDX_2_BIN, SET_STATE, SET_BIN_BASE_OFFSET, IM_STORE |
| primitive types | kTriangleWithWFlags, kExplicitMajorModeForceStart, k2DCopyRectListV1, k2DCopyRectListV2, k2DCopyRectListV3, k2DFillRectList, k2DLineStrip, k2DTriStrip |
| render features | tessellation |
| texture formats | k_1_REVERSE, k_1, k_8_B, k_16_16_EDRAM, k_8_8_8_8_A, k_16_16_16_16_EDRAM, k_32, k_32_32, k_32_32_32_32, k_32_AS_8, k_32_AS_8_8, k_16_MPEG, k_16_16_MPEG, k_8_INTERLACED, k_32_AS_8_INTERLACED, k_32_AS_8_8_INTERLACED, k_16_INTERLACED, k_16_MPEG_INTERLACED, k_16_16_MPEG_INTERLACED, k_32_32_32_FLOAT, k_DXT3A_AS_1_1_1_1, k_8_8_8_8_GAMMA_EDRAM, k_2_10_10_10_FLOAT_EDRAM |
| vertex formats | kUndefined |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 602 of 2,914 exports native with scenario tests, none of the 2,294 reference stubs sorted |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

No library range is named yet for this title (titles/codbo/modules.json in Any360): the first step is recognising the SDK code (D3D runtime, CRT, audio and video middleware) so it is not decompiled as game code.

## 5. Game code as portable C++

18,914 of 18,915 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 823xxxxx | 4,016 | 258,802 | 1 | 0 |
| code 825xxxxx | 3,959 | 268,324 | 0 | 0 |
| code 824xxxxx | 3,923 | 258,815 | 0 | 0 |
| code 822xxxxx | 3,793 | 259,828 | 0 | 0 |
| code 821xxxxx | 2,610 | 226,810 | 0 | 0 |
| code 826xxxxx | 613 | 33,788 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- A network layer in `any360::sys`: the game runs a local server over loopback sockets even in solo play, and Any360 answers today as a console with no network (every socket call fails, no XNADDR). Until then the game's network calls stay on ReXGlue's runtime (`--any360_sys_runtime_calls=NetDll_...`), and mixing the two kernels stops it.
- Then every system group on `any360::sys` through the campaign and Zombies: saves, sound, the gamepad.
- Recompile `default_mp.xex`, the multiplayer executable.
- Find the XDK and C runtime functions Any360 already has (`memcpy`, `memset`, the string functions) in this executable and bind them after a check in game.

## Known problems

- With every system group on `any360::sys` and the network on ReXGlue's runtime, the game stops a few seconds in, reading through a null pointer right after `XNetQosLookup` (answered by the runtime).
- With only some groups switched, the game can report a missing asset (`couldn't find shell shock 'flashbang'`) or stop drawing: each group alone needs the others' objects (events, APCs, completion ports), so those runs say little; the full binding is what counts.
