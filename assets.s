.section .idata$2,"aw"
.long 0,0,0,dkernel32-0x400000,ikernel32-0x400000
.section .idata$5,"aw"
ikernel32:
.global GetModuleHandleW
GetModuleHandleW: .long nGetModuleHandleW-0x400000,0
.global ExitProcess
ExitProcess: .long nExitProcess-0x400000,0
.global GetTickCount
GetTickCount: .long nGetTickCount-0x400000,0
.quad 0
.section .idata$6,"a"
dkernel32: .asciz "kernel32.dll"
.balign 2
nGetModuleHandleW: .short 0
.asciz "GetModuleHandleW"
.balign 2
nExitProcess: .short 0
.asciz "ExitProcess"
.balign 2
nGetTickCount: .short 0
.asciz "GetTickCount"
.section .idata$2,"aw"
.long 0,0,0,duser32-0x400000,iuser32-0x400000
.section .idata$5,"aw"
iuser32:
.global RegisterClassW
RegisterClassW: .long nRegisterClassW-0x400000,0
.global CreateWindowExW
CreateWindowExW: .long nCreateWindowExW-0x400000,0
.global DefWindowProcW
DefWindowProcW: .long nDefWindowProcW-0x400000,0
.global ShowWindow
ShowWindow: .long nShowWindow-0x400000,0
.global GetMessageW
GetMessageW: .long nGetMessageW-0x400000,0
.global TranslateMessage
TranslateMessage: .long nTranslateMessage-0x400000,0
.global DispatchMessageW
DispatchMessageW: .long nDispatchMessageW-0x400000,0
.global LoadIconW
LoadIconW: .long nLoadIconW-0x400000,0
.global LoadCursorW
LoadCursorW: .long nLoadCursorW-0x400000,0
.global PostQuitMessage
PostQuitMessage: .long nPostQuitMessage-0x400000,0
.global BeginPaint
BeginPaint: .long nBeginPaint-0x400000,0
.global EndPaint
EndPaint: .long nEndPaint-0x400000,0
.global GetClientRect
GetClientRect: .long nGetClientRect-0x400000,0
.global DrawTextW
DrawTextW: .long nDrawTextW-0x400000,0
.global FillRect
FillRect: .long nFillRect-0x400000,0
.global InvalidateRect
InvalidateRect: .long nInvalidateRect-0x400000,0
.global SetTimer
SetTimer: .long nSetTimer-0x400000,0
.global KillTimer
KillTimer: .long nKillTimer-0x400000,0
.global GetWindowRect
GetWindowRect: .long nGetWindowRect-0x400000,0
.global SetWindowPos
SetWindowPos: .long nSetWindowPos-0x400000,0
.global SetProcessDPIAware
SetProcessDPIAware: .long nSetProcessDPIAware-0x400000,0
.global MessageBoxW
MessageBoxW: .long nMessageBoxW-0x400000,0
.global GetSystemMetrics
GetSystemMetrics: .long nGetSystemMetrics-0x400000,0
.global MonitorFromWindow
MonitorFromWindow: .long nMonitorFromWindow-0x400000,0
.global GetMonitorInfoW
GetMonitorInfoW: .long nGetMonitorInfoW-0x400000,0
.global SetWindowLongW
SetWindowLongW: .long nSetWindowLongW-0x400000,0
.global GetWindowPlacement
GetWindowPlacement: .long nGetWindowPlacement-0x400000,0
.global SetWindowPlacement
SetWindowPlacement: .long nSetWindowPlacement-0x400000,0
.global SetCursor
SetCursor: .long nSetCursor-0x400000,0
.quad 0
.section .idata$6,"a"
duser32: .asciz "user32.dll"
.balign 2
nRegisterClassW: .short 0
.asciz "RegisterClassW"
.balign 2
nCreateWindowExW: .short 0
.asciz "CreateWindowExW"
.balign 2
nDefWindowProcW: .short 0
.asciz "DefWindowProcW"
.balign 2
nShowWindow: .short 0
.asciz "ShowWindow"
.balign 2
nGetMessageW: .short 0
.asciz "GetMessageW"
.balign 2
nTranslateMessage: .short 0
.asciz "TranslateMessage"
.balign 2
nDispatchMessageW: .short 0
.asciz "DispatchMessageW"
.balign 2
nLoadIconW: .short 0
.asciz "LoadIconW"
.balign 2
nLoadCursorW: .short 0
.asciz "LoadCursorW"
.balign 2
nPostQuitMessage: .short 0
.asciz "PostQuitMessage"
.balign 2
nBeginPaint: .short 0
.asciz "BeginPaint"
.balign 2
nEndPaint: .short 0
.asciz "EndPaint"
.balign 2
nGetClientRect: .short 0
.asciz "GetClientRect"
.balign 2
nDrawTextW: .short 0
.asciz "DrawTextW"
.balign 2
nFillRect: .short 0
.asciz "FillRect"
.balign 2
nInvalidateRect: .short 0
.asciz "InvalidateRect"
.balign 2
nSetTimer: .short 0
.asciz "SetTimer"
.balign 2
nKillTimer: .short 0
.asciz "KillTimer"
.balign 2
nGetWindowRect: .short 0
.asciz "GetWindowRect"
.balign 2
nSetWindowPos: .short 0
.asciz "SetWindowPos"
.balign 2
nSetProcessDPIAware: .short 0
.asciz "SetProcessDPIAware"
.balign 2
nMessageBoxW: .short 0
.asciz "MessageBoxW"
.balign 2
nGetSystemMetrics: .short 0
.asciz "GetSystemMetrics"
.balign 2
nMonitorFromWindow: .short 0
.asciz "MonitorFromWindow"
.balign 2
nGetMonitorInfoW: .short 0
.asciz "GetMonitorInfoW"
.balign 2
nSetWindowLongW: .short 0
.asciz "SetWindowLongW"
.balign 2
nGetWindowPlacement: .short 0
.asciz "GetWindowPlacement"
.balign 2
nSetWindowPlacement: .short 0
.asciz "SetWindowPlacement"
.balign 2
nSetCursor: .short 0
.asciz "SetCursor"
.section .idata$2,"aw"
.long 0,0,0,dgdi32-0x400000,igdi32-0x400000
.section .idata$5,"aw"
igdi32:
.global CreateFontW
CreateFontW: .long nCreateFontW-0x400000,0
.global SelectObject
SelectObject: .long nSelectObject-0x400000,0
.global DeleteObject
DeleteObject: .long nDeleteObject-0x400000,0
.global CreateSolidBrush
CreateSolidBrush: .long nCreateSolidBrush-0x400000,0
.global SetBkMode
SetBkMode: .long nSetBkMode-0x400000,0
.global SetTextColor
SetTextColor: .long nSetTextColor-0x400000,0
.global StretchDIBits
StretchDIBits: .long nStretchDIBits-0x400000,0
.global CreateCompatibleDC
CreateCompatibleDC: .long nCreateCompatibleDC-0x400000,0
.global CreateCompatibleBitmap
CreateCompatibleBitmap: .long nCreateCompatibleBitmap-0x400000,0
.global BitBlt
BitBlt: .long nBitBlt-0x400000,0
.global DeleteDC
DeleteDC: .long nDeleteDC-0x400000,0
.quad 0
.section .idata$6,"a"
dgdi32: .asciz "gdi32.dll"
.balign 2
nCreateFontW: .short 0
.asciz "CreateFontW"
.balign 2
nSelectObject: .short 0
.asciz "SelectObject"
.balign 2
nDeleteObject: .short 0
.asciz "DeleteObject"
.balign 2
nCreateSolidBrush: .short 0
.asciz "CreateSolidBrush"
.balign 2
nSetBkMode: .short 0
.asciz "SetBkMode"
.balign 2
nSetTextColor: .short 0
.asciz "SetTextColor"
.balign 2
nStretchDIBits: .short 0
.asciz "StretchDIBits"
.balign 2
nCreateCompatibleDC: .short 0
.asciz "CreateCompatibleDC"
.balign 2
nCreateCompatibleBitmap: .short 0
.asciz "CreateCompatibleBitmap"
.balign 2
nBitBlt: .short 0
.asciz "BitBlt"
.balign 2
nDeleteDC: .short 0
.asciz "DeleteDC"
.section .idata$2,"aw"
.long 0,0,0,dwinmm-0x400000,iwinmm-0x400000
.section .idata$5,"aw"
iwinmm:
.global PlaySoundW
PlaySoundW: .long nPlaySoundW-0x400000,0
.quad 0
.section .idata$6,"a"
dwinmm: .asciz "winmm.dll"
.balign 2
nPlaySoundW: .short 0
.asciz "PlaySoundW"
.section .idata$2,"aw"
.long 0,0,0,dmsvcrt-0x400000,imsvcrt-0x400000
.section .idata$5,"aw"
imsvcrt:
.global sprintf
sprintf: .long nsprintf-0x400000,0
.global atof
atof: .long natof-0x400000,0
.quad 0
.section .idata$6,"a"
dmsvcrt: .asciz "msvcrt.dll"
.balign 2
nsprintf: .short 0
.asciz "sprintf"
.balign 2
natof: .short 0
.asciz "atof"
.section .rsrc,"a"
.incbin "dir"
.long icon+20-0x400000,4785,0,0,icon-0x400000,20,0,0
icon: .incbin "ico"
.section .rdata,"a"
.balign 8
.global audio
audio: .incbin "sound.wav"
.balign 8
.global frames
frames: .incbin "frames"
.balign 8
.global digits
digits: .incbin "glyph"
.balign 8
.global auraSound
auraSound: .incbin "aura.wav"
.global auraFrames
auraFrames: .incbin "aura.raw"
.balign 8
.global demonSound
demonSound: .incbin "demons.wav"
.global demonFrames
demonFrames: .incbin "demons.raw"
.balign 8
.global popSound
popSound: .incbin "pop.wav"
.global popFrames
popFrames: .incbin "pop.raw"
.balign 8
.global voxSound
voxSound: .incbin "vox.wav"
.global voxFrames
voxFrames: .incbin "vox.raw"
