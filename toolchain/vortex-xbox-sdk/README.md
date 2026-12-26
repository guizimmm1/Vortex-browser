# Vortex Xbox SDK Bridge

Camada de compatibilidade própria e **experimental** para reduzir a dependência
dos headers do XEDK e usar o OpenXeChain LLVM 20 já presente em
`toolchain/build-msvc-clean/`.

> Estado real: **não é um SDK completo** e **não gera `VelaBrowser.xex` sozinho**.
> O link final e o empacotamento XEX ainda exigem ferramentas licenciadas do XEDK.

## O que está aqui

| Caminho | Função |
|---|---|
| `include/*.h` | Headers **somente de declaração** (sem corpos, sem stubs de kernel): `xtl.h` (Win32/threads/TLS/memória/arquivo/XInput/XNet/CRT MS), `d3d9.h` (interfaces COM declarativas), `d3dx9.h`, `xaudio2.h` (interfaces COM declarativas), `nuiapi.h`, `NuiImageCamera.h`, `xhv2.h`, `winsockx.h`, `xconfig.h`, `ppcintrinsics.h`. |
| `tools/verify_ppc32be.py` | Verificador independente em Python: COFF PPC32BE, `.lib`, PE, XEX2; símbolos definidos/não definidos, hazards PPC (`rldicl`/`ldu`/`stdu`/VMX128), `.L_MergedGlobals`, XBDM. |
| `tools/sdk_env.py` | Diagnóstico do ambiente: OpenXeChain, XEDK ausente, ferramentas host. |
| `tools/compile_xbox.py` | Compila fontes para `.obj` PPC32BE com o `clang.exe` do OpenXeChain e roda o verificador em cada objeto. |
| `tools/prepare_windows.ps1` | Preparo no Windows + sonda de compilação/verificação. |
| `tools/check_headers.py` | Garante que os headers não têm implementações/funções falsas. |
| `tools/test_verify.py` | Testes unitários do verificador com fixtures COFF/XEX sintéticas. |
| `tools/bridge_probe.cpp` | Sonda de compilação PPC32BE (só declarações; usada no CI hospedado). |

## Limites reais (o que ainda precisa do XEDK)

O bridge **elimina apenas a dependência dos headers** durante a compilação
(opt-in com `--bridge-headers`). Continuam proprietários e necessários:

1. **Bibliotecas de importação XDK** (`xboxkrnl.lib`, `xapilib.lib`,
   `xmcore.lib`, `xgraphics.lib`, `d3d9.lib`, `d3dx9.lib`, `xnet.lib`,
   `xaudio2.lib`, `nuiapi.lib`, `st.lib`, `xhv2.lib`) — contêm os símbolos que
   os objetos gerados referenciam.
2. **Linker MSVC do XDK** (`bin/win32/link.exe`) — formato PE PPC32BE Xbox 360
   com `/SUBSYSTEM:XBOX` e `/XEX:NO`.
3. **`imagexex.exe` + `platform/xbox360/shell.xex.xml`** — empacotamento e
   assinatura do formato XEX2.
4. **`cl.exe` do XDK e `lib.exe`** — usados por `build-shell.py` e
   `link-webcore-browser.py` para compilar nativos e atualizar `.lib`.
5. **Host MSVC + Windows SDK + perl/ruby/gperf** — para o job self-hosted.

Os headers do bridge **não tiveram layout/ABI validados contra um XEDK
licenciado**. Use-os só em compilação exploratória até comparar com o SDK real.

## Alternativas legais para as bibliotecas ausentes

- **Já usados no projeto (open source):** BoringSSL, libc++/libc++abi, ICU,
  musl-math, WPE WebKit, Cairo/Pixman/FreeType/HarfBuzz, libcurl, nghttp2,
  FFmpeg demux, dav1d, libvpx, OpenH264, libsrtp2, usrsctp, wasm3, sqlite3,
  zlib, libwebp, woff2, libxml2.
- **Sem substituto aberto legítimo:** kernel/`xboxkrnl`, `xapilib`, D3D9/D3DX9,
  XAudio2, NUI, XHV2, XEX packing. Não há biblioteca open source compatível e
  redistribuível para essas APIs no Xbox 360. `nxdk` é para o Xbox original
  (não 360); Xenia é emulador, não SDK. Copiar headers/libs do XEDK ou criar
  stubs falsos é proibido neste projeto.

## Uso (Windows)

```powershell
python toolchain/vortex-xbox-sdk/tools/sdk_env.py
python toolchain/vortex-xbox-sdk/tools/test_verify.py
python toolchain/vortex-xbox-sdk/tools/check_headers.py
python toolchain/vortex-xbox-sdk/tools/compile_xbox.py --bridge-headers platform/xbox360/runtime/process_api.cpp platform/xbox360/gpu/xbox_d3d9_webgl.cpp
.\toolchain\vortex-xbox-sdk\tools\prepare_windows.ps1
```

Verificação de artefatos (Linux ou Windows):

```bash
python toolchain/vortex-xbox-sdk/tools/verify_ppc32be.py out/webcore-browser/VelaBrowser.xex
```

## Próximo passo para gerar `VelaBrowser.xex`

1. Numa máquina Windows com XEDK licenciado + host MSVC/SDK + perl/ruby/gperf,
   rodar a sequência de `docs/BUILDING.md` (o bridge não substitui link/XEX).
2. Opcional: usar `compile_xbox.py --bridge-headers` para reduzir o uso de
   headers do XEDK na compilação e validar cada `.obj` com `verify_ppc32be.py`.
3. Após o link/empacotamento, validar com
   `verify_ppc32be.py out/webcore-browser/VelaBrowser.xex` e
   `tools/build/audit-ppc32be-binary.py`.
