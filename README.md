RayTracerCpp
Bem-vindo ao RayTracerCpp, um ray tracer implementado em C++20, projetado para ser modular, eficiente e extensível. Este projeto suporta renderização de cenas com esferas, materiais difusos, metálicos, dielétricos (vidro) e emissivos (luzes), além de texturas sólidas e xadrez. Otimizações incluem hierarquia volumétrica de limites (BVH) e multithreading para alto desempenho.
Requisitos

Compilador C++20: GCC, Clang ou MSVC com suporte a C++20.
CMake: Versão 3.15 ou superior.
SDL2 (opcional): Para visualização interativa (preview).
Sistema Operacional: Linux, macOS ou Windows (com std::filesystem para portabilidade).

Instruções de Compilação
Para compilar o projeto, siga os passos abaixo:

Crie um diretório para a compilação e navegue até ele:
mkdir build && cd build


Configure o projeto com CMake:
cmake ..


Compile o projeto usando todos os núcleos disponíveis:
make -j


Execute o programa gerado:
./RayTracerCpp




Nota: Se desejar habilitar os testes unitários, adicione -DBUILD_TESTS=ON ao comando CMake:
cmake .. -DBUILD_TESTS=ON

Em seguida, execute os testes com:
./tests


Uso
O programa aceita argumentos de linha de comando para personalizar a renderização:
./RayTracerCpp --width <largura> --height <altura> --samples <amostras> --output <arquivo>.ppm

Exemplo:
./RayTracerCpp --width 1920 --height 1080 --samples 500 --output minha_imagem.ppm

Parâmetros:

--width <valor>: Largura da imagem em pixels (padrão: 1200).
--height <valor>: Altura da imagem em pixels (padrão: calculada com proporção 3:2).
--samples <valor>: Número de amostras por pixel para anti-aliasing (padrão: 500).
--output <nome>: Nome do arquivo de saída no formato PPM (padrão: render.ppm).

A imagem será salva no diretório output/ (criado automaticamente). Para visualizar a saída PPM, use um visualizador compatível, como GIMP, IrfanView ou ferramentas online.
Visualização com SDL2 (Opcional)
Se o SDL2 estiver instalado e detectado pelo CMake, uma janela de visualização será exibida durante a renderização. Para garantir que o SDL2 seja usado, verifique se a biblioteca está instalada:

Ubuntu/Debian:sudo apt-get install libsdl2-dev


RayTracerCpp

RayTracerCpp é um ray tracer escrito em C++20, focado em clareza, modularidade e performance. O projeto implementa
materiales físicos básicos (difuso, metal, dielétrico), texturas simples, BVH para aceleração e render multithread.

Principais recursos
- Geometria: esferas com interseção e agrupamento via BVH.
- Materiais: Lambertian (difuso), Metal, Dielectric (vidro) e DiffuseLight (emissivo).
- Texturas: cor sólida e padrão xadrez procedural.
- Otimizações: BVH + render multithread por tiles.
- Saída: arquivos PPM (P6, binário) e preview opcional com SDL2.
- Testes simples incluídos para funções vetoriais e interseções.

Requisitos
- Compilador compatível com C++20 (GCC, Clang ou MSVC).
- CMake 3.15+.
- (Opcional) SDL2 para visualização interativa.

Build e execução (guia rápido)

Observação: abaixo há instruções para Unix (Linux/macOS) e para Windows PowerShell; escolha conforme seu sistema.

Unix (Linux / macOS)

```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -- -j$(nproc)
```

Em seguida execute (exemplo):

```bash
./RayTracerCpp --width 1200 --height 800 --samples 500 --output output/render.ppm
```

Windows (PowerShell, Visual Studio generator)

```powershell
mkdir build; cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
# caminho típico do executável dependendo do gerador (ex.: Visual Studio)
.
# Se o executável ficar em build/Release
.
# Execute (exemplo):
.
# No PowerShell execute o binário gerado, por exemplo:
& "$(Join-Path (Get-Location) 'Release' 'RayTracerCpp.exe')"
# ou apenas:
& .\Release\RayTracerCpp.exe --width 400 --height 300 --samples 50 --output ..\output\quick.ppm
```

Observações de uso
- Argumentos úteis:
	- `--width <n>`: largura em pixels (padrão: 1200)
	- `--height <n>`: altura em pixels (padrão: calculada via aspect ratio 3:2)
	- `--samples <n>`: amostras por pixel (padrão: 500)
	- `--output <arquivo.ppm>`: arquivo de saída (padrão: render.ppm)
	- `--scene <random|nice>`: cena a ser renderizada
	- `--preset <fast|preview|quality>`: presets rápidos

Exemplo rápido (PowerShell):

```powershell
.
& .\Release\RayTracerCpp.exe --width 600 --height 400 --samples 100 --output ..\output\preview.ppm
```

Testes

O projeto inclui um executável de testes simples (`src/tests.cpp`). Para habilitar e rodar os testes via CMake:

```bash
cd build
cmake .. -DBUILD_TESTS=ON
cmake --build . --config Release
# então execute o binário de testes (caminho varia conforme o gerador)
./tests
```

Formato de saída
- O gravador gera PPM P6 (binário). Use visualizadores como GIMP, IrfanView, ou converta para PNG com ferramentas (ex.: ImageMagick `magick convert file.ppm file.png`).

SDL2 Preview (opcional)
- Se o SDL2 for encontrado pelo CMake e `USE_SDL2` estiver ativo, o preview será habilitado automaticamente.
- Em sistemas Debian/Ubuntu: `sudo apt-get install libsdl2-dev`
- macOS (Homebrew): `brew install sdl2`

Estrutura do repositório (resumo)

- `CMakeLists.txt` - configuração do build
- `include/` - headers públicos do projeto
- `src/` - fontes (.cpp)
- `scenes/` - exemplos de cenas (JSON)
- `output/` - imagens geradas (não comitado por padrão)

Boas práticas / dicas para portfólio
- Inclua screenshots finais em alta resolução (já existe `preview.png`).
- Documente as decisões técnicas: por que BVH, como o multithreading foi implementado, trade-offs.
- Mostre tempos de render para diferentes presets e resoluções.
- Adicione um pequeno GIF ou vídeo curto mostrando o render progredindo (preview incremental fica ótimo).
- Habilite CI (GitHub Actions) que constrói e roda testes — isso passa confiança técnica.

Melhorias recomendadas (próximos passos)
- Remover includes relativos (`#include "../include/xxx.h"`) e usar `#include "xxx.h"` com `target_include_directories` configurado (já presente no CMake).
- Adicionar um parser JSON para carregar cenas em `scenes/` (hoje as cenas são geradas em código).
- Incluir um teste de integração que gera uma imagem de baixa resolução como verificação de pipeline.

Contribuição
- Pull requests são bem-vindos. Abra uma issue para discutir mudanças maiores.

Licença
- MIT — veja o cabeçalho dos arquivos para mais detalhes.

Contato
- Se quiser, inclua no README um link para seu perfil (GitHub/LinkedIn) e imagens de destaque para facilitar avaliações.
