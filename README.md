# RayTracerCpp

Um **ray tracer escrito em C++20** — renderiza cenas 3D com esferas, materiais físicos (difuso, metal, vidro e emissivo), texturas e aceleração por BVH, com renderização multithread. É um projeto de estudo de computação gráfica: clareza e modularidade no código, performance onde importa (BVH + tiles paralelos).

![Render de exemplo](preview.png)

## Principais recursos

- **Geometria:** esferas com interseção analítica, agrupadas em BVH (hierarquia de volumes) para acelerar a busca de interseções.
- **Materiais:** Lambertian (difuso), Metal, Dielectric (vidro) e DiffuseLight (emissivo/luz).
- **Texturas:** cor sólida e padrão xadrez procedural.
- **Performance:** BVH + render multithread por tiles.
- **Saída:** PPM (P6, binário) e preview interativo opcional com SDL2.
- **Testes:** executável de testes simples para funções vetoriais e interseções (`-DBUILD_TESTS=ON`).

## Requisitos

- Compilador com C++20 (GCC, Clang ou MSVC)
- CMake 3.15+
- (Opcional) SDL2 para o preview interativo

## Como rodar

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j
./RayTracerCpp --width 1200 --height 800 --samples 500 --output render.ppm
```

Parâmetros:

| Parâmetro | Descrição | Padrão |
|---|---|---|
| `--width <n>` | Largura em pixels | 1200 |
| `--height <n>` | Altura em pixels | calculada (proporção 3:2) |
| `--samples <n>` | Amostras por pixel (anti-aliasing) | 500 |
| `--output <arquivo.ppm>` | Arquivo de saída | `render.ppm` |
| `--scene <random\|nice>` | Cena a renderizar | — |
| `--preset <fast\|preview\|quality>` | Presets rápidos | — |

No Windows (PowerShell, gerador Visual Studio), o executável fica em `build/Release/RayTracerCpp.exe` após `cmake --build . --config Release`.

Para visualizar o PPM, use GIMP, IrfanView ou converta para PNG (ex.: ImageMagick: `magick convert render.ppm render.png`).

### Preview com SDL2 (opcional)

Se o SDL2 for encontrado pelo CMake, uma janela de preview é exibida durante a renderização. Debian/Ubuntu: `sudo apt-get install libsdl2-dev` · macOS: `brew install sdl2`.

### Testes

```bash
cd build
cmake .. -DBUILD_TESTS=ON
cmake --build .
./tests
```

## Estrutura do repositório

- `CMakeLists.txt` — configuração do build
- `include/` — headers públicos
- `src/` — fontes (.cpp), incluindo `src/tests.cpp`
- `scenes/` — exemplos de cenas (JSON)
- `output/` — imagens geradas (não versionado por padrão)

## Verificação (dez/2026)

Build limpo com CMake e renderização real executados nesta rodada de finalização: cena renderizada em 320×180 com 8 amostras/pixel em ~3s, saída PPM válida (P6). Evidência completa no pacote de apresentação do portfólio.

## Licença

MIT — veja o cabeçalho dos arquivos.
