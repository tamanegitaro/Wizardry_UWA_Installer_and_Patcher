"""Build COFF import libraries from the actual imported functions, without a Windows SDK.
The produced import libraries do not contain DLL code; Windows resolves them from system DLLs.
"""
from pathlib import Path
import re,subprocess
source=Path('patch_manager.c').read_text()
found=re.findall(r'__declspec\(dllimport\)\s+(?:[^;(]+?\s+\*?)(\w+)\s*\(',source)
map_to={
 'kernel32':['GetProcessHeap','HeapAlloc','HeapFree','CreateFileW','ReadFile','WriteFile','GetFileSize','CloseHandle','FlushFileBuffers','CopyFileW','CreateDirectoryW','GetFileAttributesW','DeleteFileW','RemoveDirectoryW','FindFirstFileW','FindNextFileW','FindClose','MoveFileExW','GetTempFileNameW','GetModuleFileNameW','GetModuleHandleW','GetProcAddress','ExitProcess','GetLastError'],
 'user32':['EnumChildWindows','CreateWindowExW','RegisterClassW','DefWindowProcW','ShowWindow','UpdateWindow','GetMessageW','TranslateMessage','DispatchMessageW','PostQuitMessage','DestroyWindow','MoveWindow','EnableWindow','SetWindowTextW','GetWindowTextW','SendMessageW','GetClientRect','SetScrollInfo','GetScrollInfo','InvalidateRect','RedrawWindow','MessageBoxW','SetForegroundWindow','LoadCursorW','LoadIconW','SetWindowPos','GetFocus','IsChild','ScreenToClient','ClientToScreen','GetSysColorBrush','GetSysColor'],
 'gdi32':['GetStockObject','CreateFontW','DeleteObject','SetBkColor','SetTextColor'],
 'shell32':['SHBrowseForFolderW','SHGetPathFromIDListW'],
 'ole32':['CoTaskMemFree','CoInitializeEx','CoUninitialize'],
 'comctl32':['InitCommonControlsEx']
}
flat=[v for vs in map_to.values() for v in vs]
assert set(found)==set(flat), ('Missing or unexpected API prototypes',set(found)-set(flat),set(flat)-set(found))
for dll,functions in map_to.items():
  Path(f'../build/{dll}.def').write_text(f'LIBRARY {dll.upper()}.dll\nEXPORTS\n'+''.join(' '+f+'\n' for f in functions))
  subprocess.run(['lld-link','/nologo','/dll','/noentry','/machine:x64',f'/def:../build/{dll}.def',f'/out:../build/{dll}_stub.dll',f'/implib:../build/{dll}.lib'],check=True)
print(f'Generated COFF import libraries for {len(flat)} system APIs.')
