# Call of Duty: Black Ops: rewrite progress

Generated on 2026-11-11 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 21 | 255 | 8.2% | every call the game imports exists in `any360::sys` (the four only this game uses were added for it), but the game does not run on the full binding yet: it stops after its first network calls (see known problems). Opt-in: `--any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio` |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 283 | 323 | 88% | opt-in: `--any360_gpu=true`; the game draws its first scenes through `any360::gfx` at 60 FPS (1,400 to 1,700 draws a frame), on ReXGlue's kernel |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 1 | 18,915 | 0.01% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 0 | 0 | 0% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 0 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 96 | 1,306,463 | 0.01% | PowerPC instructions of the original |

## System calls

The 255 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **ready**: native in Any360, not switched on in this title yet. **runtime**: ReXGlue's runtime. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | ready | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|
| stateless | 0 | 36 | 0 | 0 | 0 | 36 |
| files | 0 | 26 | 0 | 0 | 0 | 26 |
| objects | 0 | 23 | 0 | 0 | 0 | 23 |
| threads | 0 | 31 | 0 | 0 | 0 | 31 |
| memory | 0 | 19 | 0 | 0 | 0 | 19 |
| xam | 0 | 87 | 0 | 0 | 0 | 87 |
| input | 0 | 5 | 0 | 0 | 0 | 5 |
| audio | 0 | 7 | 0 | 0 | 0 | 7 |
| video | 21 | 0 | 0 | 0 | 0 | 21 |

<details><summary>Every call</summary>

| Group | Library | Function | State |
|---|---|---|---|
| stateless | xboxkrnl | `DbgBreakPoint` | ready |
| stateless | xboxkrnl | `DbgPrint` | ready |
| stateless | xboxkrnl | `ExGetXConfigSetting` | ready |
| stateless | xboxkrnl | `KeBugCheck` | ready |
| stateless | xboxkrnl | `KeBugCheckEx` | ready |
| stateless | xboxkrnl | `RtlCaptureContext` | ready |
| stateless | xboxkrnl | `RtlCompareMemoryUlong` | ready |
| stateless | xboxkrnl | `RtlCompareStringN` | ready |
| stateless | xboxkrnl | `RtlFillMemoryUlong` | ready |
| stateless | xboxkrnl | `RtlImageXexHeaderField` | ready |
| stateless | xboxkrnl | `RtlInitAnsiString` | ready |
| stateless | xboxkrnl | `RtlInitUnicodeString` | ready |
| stateless | xboxkrnl | `RtlMultiByteToUnicodeN` | ready |
| stateless | xboxkrnl | `RtlNtStatusToDosError` | ready |
| stateless | xboxkrnl | `RtlRaiseException` | ready |
| stateless | xboxkrnl | `RtlTimeFieldsToTime` | ready |
| stateless | xboxkrnl | `RtlTimeToTimeFields` | ready |
| stateless | xboxkrnl | `RtlUnicodeToMultiByteN` | ready |
| stateless | xboxkrnl | `RtlUnwind` | ready |
| stateless | xboxkrnl | `RtlUpcaseUnicodeChar` | ready |
| stateless | xam | `XGetAVPack` | ready |
| stateless | xam | `XGetGameRegion` | ready |
| stateless | xam | `XGetLanguage` | ready |
| stateless | xam | `XamGetExecutionId` | ready |
| stateless | xam | `XamGetSystemVersion` | ready |
| stateless | xam | `XamVoiceClose` | ready |
| stateless | xam | `XamVoiceCreate` | ready |
| stateless | xam | `XamVoiceHeadsetPresent` | ready |
| stateless | xam | `XamVoiceSubmitPacket` | ready |
| stateless | xboxkrnl | `XeCryptSha` | ready |
| stateless | xboxkrnl | `XeKeysConsolePrivateKeySign` | ready |
| stateless | xboxkrnl | `XeKeysConsoleSignatureVerification` | ready |
| stateless | xboxkrnl | `__C_specific_handler` | ready |
| stateless | xboxkrnl | `_snprintf` | ready |
| stateless | xboxkrnl | `_vsnprintf` | ready |
| stateless | xboxkrnl | `sprintf` | ready |
| files | xboxkrnl | `FscSetCacheElementCount` | ready |
| files | xboxkrnl | `IoCheckShareAccess` | ready |
| files | xboxkrnl | `IoCompleteRequest` | ready |
| files | xboxkrnl | `IoCreateDevice` | ready |
| files | xboxkrnl | `IoDeleteDevice` | ready |
| files | xboxkrnl | `IoDismountVolume` | ready |
| files | xboxkrnl | `IoDismountVolumeByFileHandle` | ready |
| files | xboxkrnl | `IoInvalidDeviceRequest` | ready |
| files | xboxkrnl | `IoRemoveShareAccess` | ready |
| files | xboxkrnl | `IoSetShareAccess` | ready |
| files | xboxkrnl | `NtCreateFile` | ready |
| files | xboxkrnl | `NtDeviceIoControlFile` | ready |
| files | xboxkrnl | `NtFlushBuffersFile` | ready |
| files | xboxkrnl | `NtOpenFile` | ready |
| files | xboxkrnl | `NtQueryDirectoryFile` | ready |
| files | xboxkrnl | `NtQueryFullAttributesFile` | ready |
| files | xboxkrnl | `NtQueryInformationFile` | ready |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | ready |
| files | xboxkrnl | `NtReadFile` | ready |
| files | xboxkrnl | `NtReadFileScatter` | ready |
| files | xboxkrnl | `NtSetInformationFile` | ready |
| files | xboxkrnl | `NtWriteFile` | ready |
| files | xboxkrnl | `ObCreateSymbolicLink` | ready |
| files | xboxkrnl | `ObDeleteSymbolicLink` | ready |
| files | xboxkrnl | `StfsControlDevice` | ready |
| files | xboxkrnl | `StfsCreateDevice` | ready |
| objects | xboxkrnl | `KeResetEvent` | ready |
| objects | xboxkrnl | `KeSetEvent` | ready |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | ready |
| objects | xboxkrnl | `KeWaitForSingleObject` | ready |
| objects | xboxkrnl | `NtCancelTimer` | ready |
| objects | xboxkrnl | `NtClearEvent` | ready |
| objects | xboxkrnl | `NtClose` | ready |
| objects | xboxkrnl | `NtCreateEvent` | ready |
| objects | xboxkrnl | `NtCreateMutant` | ready |
| objects | xboxkrnl | `NtCreateSemaphore` | ready |
| objects | xboxkrnl | `NtCreateTimer` | ready |
| objects | xboxkrnl | `NtDuplicateObject` | ready |
| objects | xboxkrnl | `NtPulseEvent` | ready |
| objects | xboxkrnl | `NtReleaseMutant` | ready |
| objects | xboxkrnl | `NtReleaseSemaphore` | ready |
| objects | xboxkrnl | `NtSetEvent` | ready |
| objects | xboxkrnl | `NtSetTimerEx` | ready |
| objects | xboxkrnl | `NtWaitForMultipleObjectsEx` | ready |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | ready |
| objects | xboxkrnl | `ObDereferenceObject` | ready |
| objects | xboxkrnl | `ObIsTitleObject` | ready |
| objects | xboxkrnl | `ObReferenceObject` | ready |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | ready |
| threads | xboxkrnl | `ExCreateThread` | ready |
| threads | xboxkrnl | `ExTerminateThread` | ready |
| threads | xboxkrnl | `HalReturnToFirmware` | ready |
| threads | xboxkrnl | `KeAcquireSpinLockAtRaisedIrql` | ready |
| threads | xboxkrnl | `KeDelayExecutionThread` | ready |
| threads | xboxkrnl | `KeEnterCriticalRegion` | ready |
| threads | xboxkrnl | `KeGetCurrentProcessType` | ready |
| threads | xboxkrnl | `KeInitializeDpc` | ready |
| threads | xboxkrnl | `KeInsertQueueDpc` | ready |
| threads | xboxkrnl | `KeLeaveCriticalRegion` | ready |
| threads | xboxkrnl | `KeQueryBasePriorityThread` | ready |
| threads | xboxkrnl | `KeQueryPerformanceFrequency` | ready |
| threads | xboxkrnl | `KeQuerySystemTime` | ready |
| threads | xboxkrnl | `KeReleaseSpinLockFromRaisedIrql` | ready |
| threads | xboxkrnl | `KeSetAffinityThread` | ready |
| threads | xboxkrnl | `KeSetBasePriorityThread` | ready |
| threads | xboxkrnl | `KeTlsAlloc` | ready |
| threads | xboxkrnl | `KeTlsFree` | ready |
| threads | xboxkrnl | `KeTlsGetValue` | ready |
| threads | xboxkrnl | `KeTlsSetValue` | ready |
| threads | xboxkrnl | `KfAcquireSpinLock` | ready |
| threads | xboxkrnl | `KfReleaseSpinLock` | ready |
| threads | xboxkrnl | `KiApcNormalRoutineNop` | ready |
| threads | xboxkrnl | `NtResumeThread` | ready |
| threads | xboxkrnl | `NtSuspendThread` | ready |
| threads | xboxkrnl | `NtYieldExecution` | ready |
| threads | xboxkrnl | `RtlEnterCriticalSection` | ready |
| threads | xboxkrnl | `RtlInitializeCriticalSection` | ready |
| threads | xboxkrnl | `RtlInitializeCriticalSectionAndSpinCount` | ready |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | ready |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | ready |
| memory | xboxkrnl | `ExAllocatePool` | ready |
| memory | xboxkrnl | `ExAllocatePoolTypeWithTag` | ready |
| memory | xboxkrnl | `ExFreePool` | ready |
| memory | xboxkrnl | `KeLockL2` | ready |
| memory | xboxkrnl | `KeUnlockL2` | ready |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | ready |
| memory | xboxkrnl | `MmFreePhysicalMemory` | ready |
| memory | xboxkrnl | `MmGetPhysicalAddress` | ready |
| memory | xboxkrnl | `MmMapIoSpace` | ready |
| memory | xboxkrnl | `MmQueryAddressProtect` | ready |
| memory | xboxkrnl | `MmQueryStatistics` | ready |
| memory | xboxkrnl | `MmSetAddressProtect` | ready |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | ready |
| memory | xboxkrnl | `NtFreeVirtualMemory` | ready |
| memory | xboxkrnl | `NtQueryVirtualMemory` | ready |
| memory | xboxkrnl | `RtlFreeAnsiString` | ready |
| memory | xboxkrnl | `RtlUnicodeStringToAnsiString` | ready |
| memory | xam | `XamAlloc` | ready |
| memory | xam | `XamFree` | ready |
| xam | xboxkrnl | `ExRegisterTitleTerminateNotification` | ready |
| xam | xam | `NetDll_WSACleanup` | ready |
| xam | xam | `NetDll_WSAGetLastError` | ready |
| xam | xam | `NetDll_WSAStartup` | ready |
| xam | xam | `NetDll_XNetConnect` | ready |
| xam | xam | `NetDll_XNetGetConnectStatus` | ready |
| xam | xam | `NetDll_XNetGetEthernetLinkStatus` | ready |
| xam | xam | `NetDll_XNetGetTitleXnAddr` | ready |
| xam | xam | `NetDll_XNetInAddrToString` | ready |
| xam | xam | `NetDll_XNetInAddrToXnAddr` | ready |
| xam | xam | `NetDll_XNetQosListen` | ready |
| xam | xam | `NetDll_XNetQosLookup` | ready |
| xam | xam | `NetDll_XNetQosRelease` | ready |
| xam | xam | `NetDll_XNetQosServiceLookup` | ready |
| xam | xam | `NetDll_XNetRandom` | ready |
| xam | xam | `NetDll_XNetServerToInAddr` | ready |
| xam | xam | `NetDll_XNetStartup` | ready |
| xam | xam | `NetDll_XNetUnregisterInAddr` | ready |
| xam | xam | `NetDll_XNetXnAddrToInAddr` | ready |
| xam | xam | `NetDll_XNetXnAddrToMachineId` | ready |
| xam | xam | `NetDll_XnpLogonGetStatus` | ready |
| xam | xam | `NetDll___WSAFDIsSet` | ready |
| xam | xam | `NetDll_bind` | ready |
| xam | xam | `NetDll_closesocket` | ready |
| xam | xam | `NetDll_connect` | ready |
| xam | xam | `NetDll_inet_addr` | ready |
| xam | xam | `NetDll_ioctlsocket` | ready |
| xam | xam | `NetDll_recv` | ready |
| xam | xam | `NetDll_recvfrom` | ready |
| xam | xam | `NetDll_select` | ready |
| xam | xam | `NetDll_send` | ready |
| xam | xam | `NetDll_sendto` | ready |
| xam | xam | `NetDll_setsockopt` | ready |
| xam | xam | `NetDll_socket` | ready |
| xam | xam | `XCustomGetLastActionPress` | ready |
| xam | xam | `XCustomSetAction` | ready |
| xam | xam | `XMsgCancelIORequest` | ready |
| xam | xam | `XMsgInProcessCall` | ready |
| xam | xam | `XMsgStartIORequest` | ready |
| xam | xam | `XMsgStartIORequestEx` | ready |
| xam | xam | `XNetLogonGetTitleID` | ready |
| xam | xam | `XNotifyGetNext` | ready |
| xam | xam | `XNotifyPositionUI` | ready |
| xam | xam | `XamContentClose` | ready |
| xam | xam | `XamContentCreateEnumerator` | ready |
| xam | xam | `XamContentCreateEx` | ready |
| xam | xam | `XamContentGetDeviceData` | ready |
| xam | xam | `XamContentGetDeviceState` | ready |
| xam | xam | `XamCreateEnumeratorHandle` | ready |
| xam | xam | `XamEnumerate` | ready |
| xam | xam | `XamGetPrivateEnumStructureFromHandle` | ready |
| xam | xam | `XamLoaderGetLaunchData` | ready |
| xam | xam | `XamLoaderLaunchTitle` | ready |
| xam | xam | `XamLoaderSetLaunchData` | ready |
| xam | xam | `XamLoaderTerminateTitle` | ready |
| xam | xam | `XamNotifyCreateListener` | ready |
| xam | xam | `XamSessionCreateHandle` | ready |
| xam | xam | `XamSessionRefObjByHandle` | ready |
| xam | xam | `XamShowDeviceSelectorUI` | ready |
| xam | xam | `XamShowDirtyDiscErrorUI` | ready |
| xam | xam | `XamShowFriendRequestUI` | ready |
| xam | xam | `XamShowFriendsUI` | ready |
| xam | xam | `XamShowGamerCardUIForXUID` | ready |
| xam | xam | `XamShowKeyboardUI` | ready |
| xam | xam | `XamShowMarketplaceDownloadItemsUI` | ready |
| xam | xam | `XamShowMarketplaceUI` | ready |
| xam | xam | `XamShowMessageBoxUIEx` | ready |
| xam | xam | `XamShowSigninUI` | ready |
| xam | xam | `XamTaskCloseHandle` | ready |
| xam | xam | `XamTaskSchedule` | ready |
| xam | xam | `XamTaskShouldExit` | ready |
| xam | xam | `XamUserAreUsersFriends` | ready |
| xam | xam | `XamUserCheckPrivilege` | ready |
| xam | xam | `XamUserGetMembershipTierFromXUID` | ready |
| xam | xam | `XamUserGetName` | ready |
| xam | xam | `XamUserGetOnlineCountryFromXUID` | ready |
| xam | xam | `XamUserGetSigninInfo` | ready |
| xam | xam | `XamUserGetSigninState` | ready |
| xam | xam | `XamUserGetXUID` | ready |
| xam | xam | `XamUserReadProfileSettings` | ready |
| xam | xam | `XamUserWriteProfileSettings` | ready |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | ready |
| xam | xboxkrnl | `XexGetModuleHandle` | ready |
| xam | xboxkrnl | `XexGetProcedureAddress` | ready |
| xam | xboxkrnl | `XexLoadImage` | ready |
| xam | xboxkrnl | `XexLoadImageHeaders` | ready |
| xam | xboxkrnl | `XexUnloadImage` | ready |
| input | xam | `XamInputGetCapabilities` | ready |
| input | xam | `XamInputGetKeystrokeEx` | ready |
| input | xam | `XamInputGetState` | ready |
| input | xam | `XamInputSetState` | ready |
| input | xam | `XamUserGetDeviceContext` | ready |
| audio | xboxkrnl | `XAudioGetSpeakerConfig` | ready |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolume` | ready |
| audio | xboxkrnl | `XAudioRegisterRenderDriverClient` | ready |
| audio | xboxkrnl | `XAudioSubmitRenderDriverFrame` | ready |
| audio | xboxkrnl | `XAudioUnregisterRenderDriverClient` | ready |
| audio | xboxkrnl | `XMACreateContext` | ready |
| audio | xboxkrnl | `XMAReleaseContext` | ready |
| video | xboxkrnl | `VdCallGraphicsNotificationRoutines` | any360 |
| video | xboxkrnl | `VdEnableDisableClockGating` | any360 |
| video | xboxkrnl | `VdEnableRingBufferRPtrWriteBack` | any360 |
| video | xboxkrnl | `VdGetCurrentDisplayGamma` | any360 |
| video | xboxkrnl | `VdGetCurrentDisplayInformation` | any360 |
| video | xboxkrnl | `VdGetSystemCommandBuffer` | any360 |
| video | xboxkrnl | `VdInitializeEngines` | any360 |
| video | xboxkrnl | `VdInitializeRingBuffer` | any360 |
| video | xboxkrnl | `VdInitializeScalerCommandBuffer` | any360 |
| video | xboxkrnl | `VdIsHSIOTrainingSucceeded` | any360 |
| video | xboxkrnl | `VdPersistDisplay` | any360 |
| video | xboxkrnl | `VdQueryVideoFlags` | any360 |
| video | xboxkrnl | `VdQueryVideoMode` | any360 |
| video | xboxkrnl | `VdRetrainEDRAM` | any360 |
| video | xboxkrnl | `VdRetrainEDRAMWorker` | any360 |
| video | xboxkrnl | `VdSetDisplayMode` | any360 |
| video | xboxkrnl | `VdSetGraphicsInterruptCallback` | any360 |
| video | xboxkrnl | `VdSetSystemCommandBufferGpuIdentifierAddress` | any360 |
| video | xboxkrnl | `VdShutdownEngines` | any360 |
| video | xboxkrnl | `VdSwap` | any360 |
| video | xam | `XGetVideoMode` | any360 |

</details>

## Graphics

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: opt-in: `--any360_gpu=true`; the game draws its first scenes through `any360::gfx` at 60 FPS (1,400 to 1,700 draws a frame), on ReXGlue's kernel.

| Family | Native | Not yet | Total |
|---|---|---|---|
| command processor | 43 | 7 | 50 |
| primitive types | 11 | 8 | 19 |
| render features | 54 | 1 | 55 |
| render target formats | 14 | 0 | 14 |
| shader ALU scalar | 50 | 0 | 50 |
| shader ALU vector | 30 | 0 | 30 |
| shader control flow | 16 | 0 | 16 |
| shader fetch | 9 | 0 | 9 |
| texture formats | 41 | 23 | 64 |
| vertex formats | 15 | 1 | 16 |

## Game code

Every function of the executable by module (named address ranges; the rest by 1 MB area until symbol recovery names them). **native**: rewritten: bound to C++. **verified**: checked against the original in the sandbox. **library**: SDK code, replaced as a unit by Any360. **middleware**: third-party engine code (physics, AI, video ...): kept or relinked, not rewritten. **recompiled**: recompiled PowerPC, still to rewrite.

| Module | Kind | Functions | Instructions | Native | Verified | Still recompiled | Native share |
|---|---|---|---|---|---|---|---|
| code 825xxxxx | game | 3,959 | 268,324 | 0 | 0 | 3,959 | 0% |
| code 822xxxxx | game | 3,793 | 259,828 | 0 | 0 | 3,793 | 0% |
| code 823xxxxx | game | 4,017 | 258,898 | 1 | 0 | 4,016 | 0.02% |
| code 824xxxxx | game | 3,923 | 258,815 | 0 | 0 | 3,923 | 0% |
| code 821xxxxx | game | 2,610 | 226,810 | 0 | 0 | 2,610 | 0% |
| code 826xxxxx | game | 613 | 33,788 | 0 | 0 | 613 | 0% |

<details><summary>The 1 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|
| `82332180` | code 823xxxxx | 96 | `-` | error_log.cpp |

</details>

## Host

Any360's own steps towards hosting a title without ReXGlue's runtime ([Any360 README](https://github.com/GaetanVigner/Any360#state)).

| Step | What | State |
|---|---|---|
| 9 | no call reaching the runtime: every path, the raw hard drive devices, the profile defaults on `any360::sys` | done (Crackdown; the host stays ReXGlue's until step 13) |
| 10 | a second title (The Simpsons Game) on the full system binding | done (all groups, levels, saves, sound, gamepad) |
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 602 of 2,914 exports native with scenario tests, none of the 2,294 reference stubs sorted |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |
