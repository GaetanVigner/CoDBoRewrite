# Call of Duty: Black Ops: rewrite progress

Generated on 2026-12-25 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. Built and tested with Any360 0.1.1473 (8a5ff999). What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 243 | 255 | 95% | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel); ReXGlue's runtime still answers the video calls that no Any360 binding has yet; its local server's sockets on Any360's network (loopback: nothing leaves the machine); played 10 minutes in a level |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 285 | 286 | 100% | by default (`--any360_gpu=false` for ReXGlue's GPU); menus, a campaign level and Zombies drawn through `any360::gfx` at 60 FPS, 10 minutes in a level with no GPU reset since the translator's forward jumps stay in one pass |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 2 | 16,313 | 0.01% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 92 | 2,472 | 3.7% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 130 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 1,539 | 1,306,463 | 0.1% | PowerPC instructions of the original |

## System calls

The 255 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **opt-in**: bound to any360::sys behind a flag that is off by default: ReXGlue's runtime answers it. **ready**: native in Any360, its binding not in this title yet. **unbound**: native in Any360, bound by nothing yet: ReXGlue's runtime answers it. **runtime**: ReXGlue's runtime, not in Any360. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | opt-in | ready | unbound | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|---|---|
| stateless | 36 | 0 | 0 | 0 | 0 | 0 | 0 | 36 |
| files | 26 | 0 | 0 | 0 | 0 | 0 | 0 | 26 |
| objects | 23 | 0 | 0 | 0 | 0 | 0 | 0 | 23 |
| threads | 31 | 0 | 0 | 0 | 0 | 0 | 0 | 31 |
| memory | 19 | 0 | 0 | 0 | 0 | 0 | 0 | 19 |
| xam | 86 | 0 | 0 | 0 | 0 | 1 | 0 | 87 |
| input | 5 | 0 | 0 | 0 | 0 | 0 | 0 | 5 |
| audio | 7 | 0 | 0 | 0 | 0 | 0 | 0 | 7 |
| video | 10 | 0 | 0 | 11 | 0 | 0 | 0 | 21 |

<details><summary>Every call</summary>

| Group | Library | Function | State |
|---|---|---|---|
| stateless | xboxkrnl | `DbgBreakPoint` | any360 |
| stateless | xboxkrnl | `DbgPrint` | any360 |
| stateless | xboxkrnl | `ExGetXConfigSetting` | any360 |
| stateless | xboxkrnl | `KeBugCheck` | any360 |
| stateless | xboxkrnl | `KeBugCheckEx` | any360 |
| stateless | xboxkrnl | `RtlCaptureContext` | any360 |
| stateless | xboxkrnl | `RtlCompareMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlCompareStringN` | any360 |
| stateless | xboxkrnl | `RtlFillMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlImageXexHeaderField` | any360 |
| stateless | xboxkrnl | `RtlInitAnsiString` | any360 |
| stateless | xboxkrnl | `RtlInitUnicodeString` | any360 |
| stateless | xboxkrnl | `RtlMultiByteToUnicodeN` | any360 |
| stateless | xboxkrnl | `RtlNtStatusToDosError` | any360 |
| stateless | xboxkrnl | `RtlRaiseException` | any360 |
| stateless | xboxkrnl | `RtlTimeFieldsToTime` | any360 |
| stateless | xboxkrnl | `RtlTimeToTimeFields` | any360 |
| stateless | xboxkrnl | `RtlUnicodeToMultiByteN` | any360 |
| stateless | xboxkrnl | `RtlUnwind` | any360 |
| stateless | xboxkrnl | `RtlUpcaseUnicodeChar` | any360 |
| stateless | xam | `XGetAVPack` | any360 |
| stateless | xam | `XGetGameRegion` | any360 |
| stateless | xam | `XGetLanguage` | any360 |
| stateless | xam | `XamGetExecutionId` | any360 |
| stateless | xam | `XamGetSystemVersion` | any360 |
| stateless | xam | `XamVoiceClose` | any360 |
| stateless | xam | `XamVoiceCreate` | any360 |
| stateless | xam | `XamVoiceHeadsetPresent` | any360 |
| stateless | xam | `XamVoiceSubmitPacket` | any360 |
| stateless | xboxkrnl | `XeCryptSha` | any360 |
| stateless | xboxkrnl | `XeKeysConsolePrivateKeySign` | any360 |
| stateless | xboxkrnl | `XeKeysConsoleSignatureVerification` | any360 |
| stateless | xboxkrnl | `__C_specific_handler` | any360 |
| stateless | xboxkrnl | `_snprintf` | any360 |
| stateless | xboxkrnl | `_vsnprintf` | any360 |
| stateless | xboxkrnl | `sprintf` | any360 |
| files | xboxkrnl | `FscSetCacheElementCount` | any360 |
| files | xboxkrnl | `IoCheckShareAccess` | any360 |
| files | xboxkrnl | `IoCompleteRequest` | any360 |
| files | xboxkrnl | `IoCreateDevice` | any360 |
| files | xboxkrnl | `IoDeleteDevice` | any360 |
| files | xboxkrnl | `IoDismountVolume` | any360 |
| files | xboxkrnl | `IoDismountVolumeByFileHandle` | any360 |
| files | xboxkrnl | `IoInvalidDeviceRequest` | any360 |
| files | xboxkrnl | `IoRemoveShareAccess` | any360 |
| files | xboxkrnl | `IoSetShareAccess` | any360 |
| files | xboxkrnl | `NtCreateFile` | any360 |
| files | xboxkrnl | `NtDeviceIoControlFile` | any360 |
| files | xboxkrnl | `NtFlushBuffersFile` | any360 |
| files | xboxkrnl | `NtOpenFile` | any360 |
| files | xboxkrnl | `NtQueryDirectoryFile` | any360 |
| files | xboxkrnl | `NtQueryFullAttributesFile` | any360 |
| files | xboxkrnl | `NtQueryInformationFile` | any360 |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | any360 |
| files | xboxkrnl | `NtReadFile` | any360 |
| files | xboxkrnl | `NtReadFileScatter` | any360 |
| files | xboxkrnl | `NtSetInformationFile` | any360 |
| files | xboxkrnl | `NtWriteFile` | any360 |
| files | xboxkrnl | `ObCreateSymbolicLink` | any360 |
| files | xboxkrnl | `ObDeleteSymbolicLink` | any360 |
| files | xboxkrnl | `StfsControlDevice` | any360 |
| files | xboxkrnl | `StfsCreateDevice` | any360 |
| objects | xboxkrnl | `KeResetEvent` | any360 |
| objects | xboxkrnl | `KeSetEvent` | any360 |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | any360 |
| objects | xboxkrnl | `KeWaitForSingleObject` | any360 |
| objects | xboxkrnl | `NtCancelTimer` | any360 |
| objects | xboxkrnl | `NtClearEvent` | any360 |
| objects | xboxkrnl | `NtClose` | any360 |
| objects | xboxkrnl | `NtCreateEvent` | any360 |
| objects | xboxkrnl | `NtCreateMutant` | any360 |
| objects | xboxkrnl | `NtCreateSemaphore` | any360 |
| objects | xboxkrnl | `NtCreateTimer` | any360 |
| objects | xboxkrnl | `NtDuplicateObject` | any360 |
| objects | xboxkrnl | `NtPulseEvent` | any360 |
| objects | xboxkrnl | `NtReleaseMutant` | any360 |
| objects | xboxkrnl | `NtReleaseSemaphore` | any360 |
| objects | xboxkrnl | `NtSetEvent` | any360 |
| objects | xboxkrnl | `NtSetTimerEx` | any360 |
| objects | xboxkrnl | `NtWaitForMultipleObjectsEx` | any360 |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | any360 |
| objects | xboxkrnl | `ObDereferenceObject` | any360 |
| objects | xboxkrnl | `ObIsTitleObject` | any360 |
| objects | xboxkrnl | `ObReferenceObject` | any360 |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | any360 |
| threads | xboxkrnl | `ExCreateThread` | any360 |
| threads | xboxkrnl | `ExTerminateThread` | any360 |
| threads | xboxkrnl | `HalReturnToFirmware` | any360 |
| threads | xboxkrnl | `KeAcquireSpinLockAtRaisedIrql` | any360 |
| threads | xboxkrnl | `KeDelayExecutionThread` | any360 |
| threads | xboxkrnl | `KeEnterCriticalRegion` | any360 |
| threads | xboxkrnl | `KeGetCurrentProcessType` | any360 |
| threads | xboxkrnl | `KeInitializeDpc` | any360 |
| threads | xboxkrnl | `KeInsertQueueDpc` | any360 |
| threads | xboxkrnl | `KeLeaveCriticalRegion` | any360 |
| threads | xboxkrnl | `KeQueryBasePriorityThread` | any360 |
| threads | xboxkrnl | `KeQueryPerformanceFrequency` | any360 |
| threads | xboxkrnl | `KeQuerySystemTime` | any360 |
| threads | xboxkrnl | `KeReleaseSpinLockFromRaisedIrql` | any360 |
| threads | xboxkrnl | `KeSetAffinityThread` | any360 |
| threads | xboxkrnl | `KeSetBasePriorityThread` | any360 |
| threads | xboxkrnl | `KeTlsAlloc` | any360 |
| threads | xboxkrnl | `KeTlsFree` | any360 |
| threads | xboxkrnl | `KeTlsGetValue` | any360 |
| threads | xboxkrnl | `KeTlsSetValue` | any360 |
| threads | xboxkrnl | `KfAcquireSpinLock` | any360 |
| threads | xboxkrnl | `KfReleaseSpinLock` | any360 |
| threads | xboxkrnl | `KiApcNormalRoutineNop` | any360 |
| threads | xboxkrnl | `NtResumeThread` | any360 |
| threads | xboxkrnl | `NtSuspendThread` | any360 |
| threads | xboxkrnl | `NtYieldExecution` | any360 |
| threads | xboxkrnl | `RtlEnterCriticalSection` | any360 |
| threads | xboxkrnl | `RtlInitializeCriticalSection` | any360 |
| threads | xboxkrnl | `RtlInitializeCriticalSectionAndSpinCount` | any360 |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | any360 |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | any360 |
| memory | xboxkrnl | `ExAllocatePool` | any360 |
| memory | xboxkrnl | `ExAllocatePoolTypeWithTag` | any360 |
| memory | xboxkrnl | `ExFreePool` | any360 |
| memory | xboxkrnl | `KeLockL2` | any360 |
| memory | xboxkrnl | `KeUnlockL2` | any360 |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | any360 |
| memory | xboxkrnl | `MmFreePhysicalMemory` | any360 |
| memory | xboxkrnl | `MmGetPhysicalAddress` | any360 |
| memory | xboxkrnl | `MmMapIoSpace` | any360 |
| memory | xboxkrnl | `MmQueryAddressProtect` | any360 |
| memory | xboxkrnl | `MmQueryStatistics` | any360 |
| memory | xboxkrnl | `MmSetAddressProtect` | any360 |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | any360 |
| memory | xboxkrnl | `NtFreeVirtualMemory` | any360 |
| memory | xboxkrnl | `NtQueryVirtualMemory` | any360 |
| memory | xboxkrnl | `RtlFreeAnsiString` | any360 |
| memory | xboxkrnl | `RtlUnicodeStringToAnsiString` | any360 |
| memory | xam | `XamAlloc` | any360 |
| memory | xam | `XamFree` | any360 |
| xam | xboxkrnl | `ExRegisterTitleTerminateNotification` | any360 |
| xam | xam | `NetDll_WSACleanup` | any360 |
| xam | xam | `NetDll_WSAGetLastError` | any360 |
| xam | xam | `NetDll_WSAStartup` | any360 |
| xam | xam | `NetDll_XNetConnect` | any360 |
| xam | xam | `NetDll_XNetGetConnectStatus` | stub |
| xam | xam | `NetDll_XNetGetEthernetLinkStatus` | any360 |
| xam | xam | `NetDll_XNetGetTitleXnAddr` | any360 |
| xam | xam | `NetDll_XNetInAddrToString` | any360 |
| xam | xam | `NetDll_XNetInAddrToXnAddr` | any360 |
| xam | xam | `NetDll_XNetQosListen` | any360 |
| xam | xam | `NetDll_XNetQosLookup` | any360 |
| xam | xam | `NetDll_XNetQosRelease` | any360 |
| xam | xam | `NetDll_XNetQosServiceLookup` | any360 |
| xam | xam | `NetDll_XNetRandom` | any360 |
| xam | xam | `NetDll_XNetServerToInAddr` | any360 |
| xam | xam | `NetDll_XNetStartup` | any360 |
| xam | xam | `NetDll_XNetUnregisterInAddr` | any360 |
| xam | xam | `NetDll_XNetXnAddrToInAddr` | any360 |
| xam | xam | `NetDll_XNetXnAddrToMachineId` | any360 |
| xam | xam | `NetDll_XnpLogonGetStatus` | any360 |
| xam | xam | `NetDll___WSAFDIsSet` | any360 |
| xam | xam | `NetDll_bind` | any360 |
| xam | xam | `NetDll_closesocket` | any360 |
| xam | xam | `NetDll_connect` | any360 |
| xam | xam | `NetDll_inet_addr` | any360 |
| xam | xam | `NetDll_ioctlsocket` | any360 |
| xam | xam | `NetDll_recv` | any360 |
| xam | xam | `NetDll_recvfrom` | any360 |
| xam | xam | `NetDll_select` | any360 |
| xam | xam | `NetDll_send` | any360 |
| xam | xam | `NetDll_sendto` | any360 |
| xam | xam | `NetDll_setsockopt` | any360 |
| xam | xam | `NetDll_socket` | any360 |
| xam | xam | `XCustomGetLastActionPress` | any360 |
| xam | xam | `XCustomSetAction` | any360 |
| xam | xam | `XMsgCancelIORequest` | any360 |
| xam | xam | `XMsgInProcessCall` | any360 |
| xam | xam | `XMsgStartIORequest` | any360 |
| xam | xam | `XMsgStartIORequestEx` | any360 |
| xam | xam | `XNetLogonGetTitleID` | any360 |
| xam | xam | `XNotifyGetNext` | any360 |
| xam | xam | `XNotifyPositionUI` | any360 |
| xam | xam | `XamContentClose` | any360 |
| xam | xam | `XamContentCreateEnumerator` | any360 |
| xam | xam | `XamContentCreateEx` | any360 |
| xam | xam | `XamContentGetDeviceData` | any360 |
| xam | xam | `XamContentGetDeviceState` | any360 |
| xam | xam | `XamCreateEnumeratorHandle` | any360 |
| xam | xam | `XamEnumerate` | any360 |
| xam | xam | `XamGetPrivateEnumStructureFromHandle` | any360 |
| xam | xam | `XamLoaderGetLaunchData` | any360 |
| xam | xam | `XamLoaderLaunchTitle` | any360 |
| xam | xam | `XamLoaderSetLaunchData` | any360 |
| xam | xam | `XamLoaderTerminateTitle` | any360 |
| xam | xam | `XamNotifyCreateListener` | any360 |
| xam | xam | `XamSessionCreateHandle` | any360 |
| xam | xam | `XamSessionRefObjByHandle` | any360 |
| xam | xam | `XamShowDeviceSelectorUI` | any360 |
| xam | xam | `XamShowDirtyDiscErrorUI` | any360 |
| xam | xam | `XamShowFriendRequestUI` | any360 |
| xam | xam | `XamShowFriendsUI` | any360 |
| xam | xam | `XamShowGamerCardUIForXUID` | any360 |
| xam | xam | `XamShowKeyboardUI` | any360 |
| xam | xam | `XamShowMarketplaceDownloadItemsUI` | any360 |
| xam | xam | `XamShowMarketplaceUI` | any360 |
| xam | xam | `XamShowMessageBoxUIEx` | any360 |
| xam | xam | `XamShowSigninUI` | any360 |
| xam | xam | `XamTaskCloseHandle` | any360 |
| xam | xam | `XamTaskSchedule` | any360 |
| xam | xam | `XamTaskShouldExit` | any360 |
| xam | xam | `XamUserAreUsersFriends` | any360 |
| xam | xam | `XamUserCheckPrivilege` | any360 |
| xam | xam | `XamUserGetMembershipTierFromXUID` | any360 |
| xam | xam | `XamUserGetName` | any360 |
| xam | xam | `XamUserGetOnlineCountryFromXUID` | any360 |
| xam | xam | `XamUserGetSigninInfo` | any360 |
| xam | xam | `XamUserGetSigninState` | any360 |
| xam | xam | `XamUserGetXUID` | any360 |
| xam | xam | `XamUserReadProfileSettings` | any360 |
| xam | xam | `XamUserWriteProfileSettings` | any360 |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | any360 |
| xam | xboxkrnl | `XexGetModuleHandle` | any360 |
| xam | xboxkrnl | `XexGetProcedureAddress` | any360 |
| xam | xboxkrnl | `XexLoadImage` | any360 |
| xam | xboxkrnl | `XexLoadImageHeaders` | any360 |
| xam | xboxkrnl | `XexUnloadImage` | any360 |
| input | xam | `XamInputGetCapabilities` | any360 |
| input | xam | `XamInputGetKeystrokeEx` | any360 |
| input | xam | `XamInputGetState` | any360 |
| input | xam | `XamInputSetState` | any360 |
| input | xam | `XamUserGetDeviceContext` | any360 |
| audio | xboxkrnl | `XAudioGetSpeakerConfig` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolume` | any360 |
| audio | xboxkrnl | `XAudioRegisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XAudioSubmitRenderDriverFrame` | any360 |
| audio | xboxkrnl | `XAudioUnregisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XMACreateContext` | any360 |
| audio | xboxkrnl | `XMAReleaseContext` | any360 |
| video | xboxkrnl | `VdCallGraphicsNotificationRoutines` | any360 |
| video | xboxkrnl | `VdEnableDisableClockGating` | unbound |
| video | xboxkrnl | `VdEnableRingBufferRPtrWriteBack` | any360 |
| video | xboxkrnl | `VdGetCurrentDisplayGamma` | unbound |
| video | xboxkrnl | `VdGetCurrentDisplayInformation` | unbound |
| video | xboxkrnl | `VdGetSystemCommandBuffer` | any360 |
| video | xboxkrnl | `VdInitializeEngines` | any360 |
| video | xboxkrnl | `VdInitializeRingBuffer` | any360 |
| video | xboxkrnl | `VdInitializeScalerCommandBuffer` | any360 |
| video | xboxkrnl | `VdIsHSIOTrainingSucceeded` | unbound |
| video | xboxkrnl | `VdPersistDisplay` | unbound |
| video | xboxkrnl | `VdQueryVideoFlags` | unbound |
| video | xboxkrnl | `VdQueryVideoMode` | unbound |
| video | xboxkrnl | `VdRetrainEDRAM` | unbound |
| video | xboxkrnl | `VdRetrainEDRAMWorker` | unbound |
| video | xboxkrnl | `VdSetDisplayMode` | unbound |
| video | xboxkrnl | `VdSetGraphicsInterruptCallback` | any360 |
| video | xboxkrnl | `VdSetSystemCommandBufferGpuIdentifierAddress` | any360 |
| video | xboxkrnl | `VdShutdownEngines` | any360 |
| video | xboxkrnl | `VdSwap` | any360 |
| video | xam | `XGetVideoMode` | unbound |

</details>

## Graphics

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: by default (`--any360_gpu=false` for ReXGlue's GPU); menus, a campaign level and Zombies drawn through `any360::gfx` at 60 FPS, 10 minutes in a level with no GPU reset since the translator's forward jumps stay in one pass.

| Family | Native | Not yet | Total |
|---|---|---|---|
| command processor | 43 | 0 | 43 |
| primitive types | 11 | 0 | 11 |
| render features | 55 | 0 | 55 |
| render target formats | 14 | 0 | 14 |
| shader ALU scalar | 50 | 0 | 50 |
| shader ALU vector | 30 | 0 | 30 |
| shader control flow | 16 | 0 | 16 |
| shader fetch | 9 | 0 | 9 |
| texture formats | 42 | 1 | 43 |
| vertex formats | 15 | 0 | 15 |

## Game code

Every function of the executable by module (named address ranges; the rest by 1 MB area until symbol recovery names them). **native**: rewritten: bound to C++. **verified**: checked against the original in the sandbox. **library**: SDK code, replaced as a unit by Any360. **middleware**: third-party engine code (physics, AI, video ...): kept or relinked, not rewritten. **recompiled**: recompiled PowerPC, still to rewrite.

| Module | Kind | Functions | Instructions | Native | Verified | Still recompiled | Native share |
|---|---|---|---|---|---|---|---|
| code 822xxxxx | game | 3,793 | 259,828 | 0 | 0 | 3,793 | 0% |
| code 823xxxxx | game | 3,985 | 253,807 | 2 | 0 | 3,983 | 0.05% |
| code 821xxxxx | game | 2,610 | 226,810 | 0 | 0 | 2,610 | 0% |
| code 825xxxxx | game | 3,270 | 226,472 | 0 | 0 | 3,270 | 0% |
| code 824xxxxx | game | 2,359 | 168,887 | 0 | 0 | 2,359 | 0% |
| XDK audio (XAudio, XMA) | library | 713 | 40,271 | 1 | 0 | 712 | 0.1% |
| XDK D3D runtime | library | 564 | 32,844 | 82 | 0 | 482 | 15% |
| XAPI (Win32 layer over the kernel and XAM) | library | 388 | 23,799 | 2 | 0 | 386 | 0.5% |
| C runtime (CRT) | library | 359 | 23,360 | 7 | 0 | 352 | 1.9% |
| Bink video | middleware | 130 | 15,759 | 0 | 0 | 130 | 0% |
| XDK D3DX and XGraphics (shader compiler) | library | 272 | 13,890 | 0 | 0 | 272 | 0% |
| XDK Xbox Live and voice (XOnline, XHV) | library | 142 | 9,356 | 0 | 0 | 142 | 0% |
| code 826xxxxx | game | 296 | 5,997 | 0 | 0 | 296 | 0% |
| zlib 1.2.3 | library | 32 | 5,091 | 0 | 0 | 32 | 0% |
| library functions among the game code | library | 2 | 292 | 0 | 0 | 2 | 0% |

<details><summary>The 94 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|
| `82332180` | code 823xxxxx | 96 | `-` | error_log.cpp |
| `823341E0` | code 823xxxxx | 253 | `-` | frame_limit.cpp |
| `824A01B8` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `824A0378` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `824A4518` | XDK D3D runtime | 35 | `D3dState` | xdk_natives.cpp |
| `824A4810` | XDK D3D runtime | 29 | `ResourceAddRefOrOriginal` | xdk_natives.cpp |
| `824A5638` | XDK D3D runtime | 32 | `ResourceReleaseOrOriginal` | xdk_natives.cpp |
| `824A7C18` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A7C38` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A7C48` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A7C68` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A7C78` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A7CA0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A7CB0` | XDK D3D runtime | 32 | `D3dState` | xdk_natives.cpp |
| `824A7D30` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A7DC0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A7E50` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A7EE0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A7F50` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8040` | XDK D3D runtime | 33 | `D3dState` | xdk_natives.cpp |
| `824A8138` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A8158` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8380` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A83A0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A83B0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A83D8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8428` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A8450` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8460` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A8480` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8490` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A84B8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A84C8` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A84F0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8500` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A8520` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8530` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A8550` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8560` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A8588` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8598` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A85C0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A85D0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A85F0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8600` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `824A8620` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `824A8640` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `824A8660` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `824A8680` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `824A86A0` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `824A8890` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A88B0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8AE8` | XDK D3D runtime | 8 | `D3dState` | xdk_natives.cpp |
| `824A8B08` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A8B30` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A8B58` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A8B80` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A8BA8` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A8BD0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `824A8BF8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A8D58` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8D68` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8D78` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8D98` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8DB8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A8E48` | XDK D3D runtime | 16 | `D3dState` | xdk_natives.cpp |
| `824A91D8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A91F8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A9208` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A9230` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A9250` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A9260` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A93D8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A93F8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A9408` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A9428` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A9438` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `824A9458` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A9468` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `824A9968` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824A9B30` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `824B20F0` | XDK D3D runtime | 48 | `D3dDirtyWords` | xdk_natives.cpp |
| `824B2D88` | XDK D3D runtime | 84 | `LinkShadersOrOriginal` | xdk_natives.cpp |
| `824B3F38` | XDK D3D runtime | 44 | `D3dGpuWaitStep` | xdk_natives.cpp |
| `824DD5D8` | XAPI (Win32 layer over the kernel and XAM) | 6 | `XapiSetLastError` | xdk_natives.cpp |
| `824DD628` | XAPI (Win32 layer over the kernel and XAM) | 8 | `XapiGetLastError` | xdk_natives.cpp |
| `8253C0B0` | XDK audio (XAudio, XMA) | 72 | `ANY360_XDK_BIND_XAUDIO_XMA_SUBMIT` | xdk_natives.cpp |
| `825F82E0` | C runtime (CRT) | 181 | `CrtFloorNative` | xdk_natives.cpp |
| `825FB0C0` | C runtime (CRT) | 22 | `CrtStrrchr` | xdk_natives.cpp |
| `825FB2D0` | C runtime (CRT) | 40 | `CrtMemset` | xdk_natives.cpp |
| `825FD3B0` | C runtime (CRT) | 21 | `CrtStricmp` | xdk_natives.cpp |
| `825FD628` | C runtime (CRT) | 9 | `CrtWcslen` | xdk_natives.cpp |
| `82600200` | C runtime (CRT) | 6 | `CrtGetExp` | xdk_natives.cpp |
| `82609B58` | C runtime (CRT) | 18 | `CrtMbtowc` | xdk_natives.cpp |

</details>

## Host

Any360's own steps towards hosting a title without ReXGlue's runtime ([Any360 README](https://github.com/GaetanVigner/Any360#state)).

| Step | What | State |
|---|---|---|
| 9 | no call reaching the runtime: every path, the raw hard drive devices, the profile defaults on `any360::sys` | done (Crackdown; the host stays ReXGlue's until step 13) |
| 10 | a second title (The Simpsons Game) on the full system binding | done (all groups, levels, saves, sound, gamepad) |
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |
