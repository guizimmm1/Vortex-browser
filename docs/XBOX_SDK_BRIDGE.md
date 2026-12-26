# Vortex Xbox SDK Bridge (Missão 11)

Documento de limites reais da camada de compatibilidade em
`toolchain/vortex-xbox-sdk/`. Ver também `toolchain/vortex-xbox-sdk/README.md`.

## O que foi implementado

- **Headers declarativos** em `toolchain/vortex-xbox-sdk/include/`:
  `xtl.h` (78 declarações), `d3d9.h`, `d3dx9.h`, `xaudio2.h`, `nuiapi.h`,
  `xhv2.h`, `NuiImageCamera.h` e o agregado `vortex_xbox_sdk.h` (90
  declarações no total). São apenas protótipos/tipos para APIs documentadas
  chamadas pelo Vortex; **não há corpos de função nem implementação de kernel**.
  Uso é opt-in (`compile_xbox.py --bridge-headers`), pois o layout das structs
  não foi comparado com um XEDK licenciado.
- **Ferramentas Python independentes** (rodam em Linux e Windows):
  - `verify_ppc32be.py`: valida COFF PPC32BE (machine `0x01F2`), `.lib`, PE,
    XEX2; conta símbolos definidos/não definidos; detecta hazards PPC32BE
    (`Rc=1` em op 30, `ldu`/`stdu`, VMX128 op 4 xo 34/38/72),
    `.L_MergedGlobals` e strings XBDM; confere privilégio de socket externo em
    XEX2.
  - `sdk_env.py`: relata OpenXeChain presente, XEDK ausente (ferramentas,
    headers, libs), ferramentas host e se o host consegue compilar objetos.
  - `compile_xbox.py`: executa `clang.exe` com `tools/build/xbox360-clang.cfg`
    e valida cada `.obj` gerado.
  - `prepare_windows.ps1`: preparo no Windows + sonda de compilação.
  - `check_headers.py`: garante ausência de implementações/stubs falsos.
  - `test_verify.py`: testes unitários com fixtures sintéticas.

## Ainda dependente do XEDK

| Dependência | Motivo |
|---|---|
| `xboxkrnl.lib`, `xapilib.lib`, `xmcore.lib`, `xgraphics.lib`, `d3d9.lib`, `d3dx9.lib`, `xnet.lib`, `xaudio2.lib`, `nuiapi.lib`, `st.lib`, `xhv2.lib` | Símbolos de importação proprietários; sem equivalente open source legítimo. |
| `bin/win32/link.exe` | Link PE PPC32BE Xbox 360 (`/SUBSYSTEM:XBOX`, `/XEX:NO`). |
| `bin/win32/imagexex.exe` | Empacotamento/assinatura XEX2. |
| `bin/win32/cl.exe`, `bin/win32/lib.exe` | Compilação de nativos XDK e manutenção de `.lib` nos scripts atuais. |
| Host MSVC, Windows SDK, `perl`, `ruby`, `gperf` | Necessários ao job self-hosted completo. |

`toolchain/build-msvc-clean/bin/clang.exe` é PE x86-64: não roda neste
ambiente Linux (sem Wine) e não substitui link/empacotamento.

## Testes executados

- `tools/test_verify.py`: 6 testes (objeto limpo, hazards, machine errada,
  símbolos não definidos, headers XEX2, não-XEX).
- `tools/check_headers.py`: confere todos os headers.
- `g++ -fsyntax-only` / `gcc -fsyntax-only` em `include/vortex_xbox_sdk.h` e
  `include/xtl.h`: checagem sintática em host, não substitui compilação PPC32BE.
- `tools/sdk_env.py`: confirma OpenXeChain presente e XEDK ausente.

## Próximo passo

Instalar XEDK licenciado + host MSVC/SDK + `perl`/`ruby`/`gperf` numa máquina
Windows, preparar o runner self-hosted e rodar a sequência de `docs/BUILDING.md`
para gerar `out/webcore-browser/VelaBrowser.xex`; ao final, validar com
`verify_ppc32be.py` e `tools/build/audit-ppc32be-binary.py`.

## Missão 12 — integração real (correções aplicadas)

- `xtl.h`: tipos Win32 em falta (`LONG64`, `USHORT`, `PCHAR`, `LARGE_INTEGER`, `MEMORYSTATUS`, `ANSI_STRING` não declarado de propósito para não colidir com a declaração local de `ObCreateSymbolicLink` em `xbox_media_capture.cpp`), protótipos em falta (`GetCurrentThread`, `GetThreadTimes`, `TlsAlloc/Free/GetValue/SetValue`, `VirtualProtect`, `FlushFileBuffers`, `SetEndOfFile`, `MoveFileExA`, `MultiByteToWideChar`, `WideCharToMultiByte`, `GlobalMemoryStatus`, `SuspendThread/ResumeThread`), constantes (`WAIT_*`, `TLS_OUT_OF_INDEXES`, `CP_UTF8`, `CREATE_SUSPENDED`, `ERROR_CANCELLED`, XInput/XNet), `LPVOID` corrigido para `void *`, `MAKEWORD`, `ZeroMemory/SecureZeroMemory/MemoryBarrier`, e declarações CRT MS (`_snprintf`, `sprintf_s`, `_stricmp`, `_aligned_malloc`, `_strtoi64`, ...).
- `xconfig.h`, `winsockx.h`, `ppcintrinsics.h`: novos headers declarativos para APIs usadas por `locale_api.cpp`, `xnet_sync_socket.cpp`, `xbox_curl_xnet.cpp`, `xnet_backend.cpp` e `vm_api.cpp`.
- `nuiapi.h`: `NUI_IMAGE_FRAME.pFrameTexture` (`IDirect3DTexture9 *`), `NuiInitialize(DWORD, DWORD)`, `NuiImageStreamGetNextFrame(..., const NUI_IMAGE_FRAME **)`, constantes NUI.
- `xhv2.h`: `XHV_INIT_PARAMS`, `XHV_PROCESSING_MODE`, `IXHV2Engine` com os métodos usados.
- `d3d9.h`, `xaudio2.h`: interfaces COM declarativas com os métodos usados por `shell_main.cpp`, `xbox_d3d9_webgl.cpp` e `xbox_xaudio2_sink.cpp`; `D3DPRESENT_PARAMETERS.FrontBufferFormat`, `D3DFMT_LE_X8R8G8B8`, `D3DDECL_END()`, `D3DLOCKED_RECT`, defaults de parâmetros XAudio2.
- `tools/compile_xbox.py`: adiciona `-fms-extensions -fshort-wchar` e `-isystem` para `lib/clang/20/include` e `XEDK/include/xbox`.
- CI: job hospedado valida `check_headers.py`, `test_verify.py` e compila `tools/bridge_probe.cpp` para PPC32BE; job self-hosted (gated) roda `sdk_env.py` e `compile_xbox.py --bridge-headers` em `process_api.cpp` e `xbox_d3d9_webgl.cpp` antes do build completo.

Limites: layout/ABI dos structs e das vtables COM continua **não validado** contra XEDK licenciado; os valores de `xconfig.h` e os layouts de `CRITICAL_SECTION`, `XOVERLAPPED`, `XNDNS`, `fd_set` podem diferir. O link e o XEX continuam a exigir XEDK licenciado.
