# PixelEditor

Editor gráfico raster em C++ com SDL2, OpenGL e ImGui.

O projeto renderiza um canvas baseado em pixels e implementa ferramentas de desenho, seleção e recorte de primitivas 2D. A ideia central é manter a geometria das formas separada da rasterização, permitindo aplicar algoritmos diferentes sobre os mesmos dados.

## Objetivo

Este projeto funciona como um laboratório de computação gráfica 2D para:

- desenhar linhas e círculos em um canvas discreto
- comparar algoritmos clássicos de rasterização
- selecionar formas e aplicar transformações
- aplicar recorte de linhas usando uma janela de clipping
- estudar uma arquitetura simples de editor baseado em pixel buffer

## Funcionalidades atuais

- Desenho de linhas
  - `Bresenham`
  - `DDA`
- Desenho de círculos
  - `Bresenham`
- Seleção retangular de formas
- Transformações incrementais em formas selecionadas com `DeltaTransform2D`
  - translação
  - escala
  - rotação
  - reflexão em X/Y
- Janela de recorte para linhas
  - `Cohen-Sutherland`
  - `Liang-Barsky`
- Interface com ImGui para troca de ferramenta e algoritmo

## Dependências

- CMake `>= 3.16`
- compilador C++ com suporte a C++17
- SDL2
- OpenGL

Dependências embutidas no repositório:

- ImGui em `external/imgui`
- GLM em `external/glm`

## Compilação

### Via CMake

```bash
cmake -S . -B build
cmake --build build -j2
```

### Via script auxiliar

Build completo:

```bash
./build.sh clean
```

Build rápido:

```bash
./build.sh quick
```

## Execução

Após compilar, o executável gerado é:

```bash
./build/app
```

## Estrutura do projeto

```text
lib/
  algorithms/
    circle/
    clipping/
    common/
    line/
  shapes/
    circle.hpp
    line.hpp
    square.hpp
  canvas_manager.hpp
  enum_algorithm_selection.hpp
  enum_tool.hpp
  rgba.hpp
  screen_buffer.hpp
  selection.hpp
  transform2D.hpp

src/
  canvas_manager/
    canvas_manager.cpp
    canvas_manager_tool_events.cpp
  main.cpp
  opengl_utils.cpp
  rgba.cpp
```


## Arquitetura

O repositorio foi feito em uma arquitetura c++ baseada no uso do OpenGL para renderização, SDL para gerenciamento de janelas e I/O e ImGUI para conectar os dois e fazer uma interface simples.

### 5. Gerenciamento do canvas

Arquivo principal: [lib/canvas_manager.hpp](/home/gabriel/git/draw/lib/canvas_manager.hpp)


Possui a responsabilidade de gerenciar toda a logica de troca de ferramentas, inputs, armazenar as figuras, preencher e limpar o buffer, e avisar para as camadas de cima que já pode ser atualizada a textura. 

O objetivo disso era de separar o máximo possível a lógica de funcionamento do programa das bibliotecas de renderização, gerenciamento de janela e interface.


## Fluxo de desenho

É iterada sobre a lista de todas as formas, para 'colorir' os valores nos pixeis. Se uma janela de *bounding* foi colocada previamente, primeiramente haverá o recorte. O recorte so foi feito implementado atualmente para linhas. Alguma figuras especiais como a caixa de seleção e de janela de recorte também são renderizadas, se não estiverem desabilitadas. 

Por fim, o canvas marca que o buffer está 'sujo'. A interface principal, que sai da suspensão toda hora que qualquer entrada I/O é registrada e recebida pelo SDL, confere essa variável para decidir atualizar a textura do canvas.

## Interface

A interface foi dividida entre um header superior, que possui os botões para alternar entre as ferramentas, e o canvas que preenche o resto da tela. O canvas foi criado por meio de uma imagem, renderizada pelo OpenGL com uma textura 2D.

## Organização do código

### 1. Pixel buffer

O canvas real é armazenado em `pixelBufferRGBA`, definido em [lib/screen_buffer.hpp](./lib/screen_buffer.hpp).

Esse buffer:

- guarda os pixels em memória RAM
- permite pintar pixels com `paint(x, y, color)`
- depois é enviado como textura OpenGL para visualização na interface

Resumo do fluxo:

1. o `canvasManager` redesenha as formas no `pixelBufferRGBA`
2. `main.cpp` detecta que o canvas ficou sujo
3. a textura OpenGL é atualizada com o conteúdo do buffer
4. o ImGui exibe essa textura no painel principal

### 2. Formas

As formas principais ficam em `lib/shapes/`.

#### `line`


- armazena a geometria em espaço local: `p1_local`, `p2_local`
- armazena a posição rasterizada em espaço de mundo: `p1_world`, `p2_world`
- usa `Transform2D` internamente
- suporta atualização por `updateDeltaTransform(...)`

#### `circle`

- armazena centro rasterizado em `p_world`
- armazena raio rasterizado em `r_world`
- usa `CircleTransform2D`, que adapta a escala para raio uniforme

#### `square`


- representa um retângulo definido por dois cantos opostos
- usado como caixa de seleção e janela de clipping

### 3. Transformações

Arquivo: [lib/transform2D.hpp](./lib/transform2D.hpp)

Existem dois conceitos principais:

- `Transform2D`: transformação acumulada da forma
- `DeltaTransform2D`: transformação incremental aplicada sobre as formas selecionadas

`Transform2D` combina:

- translação
- escala
- rotação
- reflexão

A conversão da geometria local para coordenadas rasterizadas acontece com:

- `transform_point(...)`
- `round_transform_point(...)`

### 4. Algoritmos

Os algoritmos de rasterização e clipping estão em `lib/algorithms/`.





## Estado atual e limitações

O projeto já possui uma base funcional, mas ainda há espaço para evoluir:

- não há persistência em arquivo
- polígonos ainda estão comentados/incompletos
- a interface ainda é simples e focada em experimentação
- o fluxo de transformação da seleção ainda pode ser refinado
- o clipping atualmente é aplicado às linhas durante o redraw

## Licença

O projeto está sob a licença definida em [LICENSE](/home/gabriel/git/draw/LICENSE).
