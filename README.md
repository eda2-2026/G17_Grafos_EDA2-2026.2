# G17_Grafos_EDA2-2026.2

## Sobre o projeto

Esse projeto é caracterizado por ser um solver de labirinto com BFS (Busca em Largura) em C, com interface gráfica baseada em [raylib](https://www.raylib.com/), você desenha as paredes, escolhe o ínicio e o fim, aí então o programa te informa o menor caminho.

## Estrutura do Repositório

## Controles

| Ação | Comando |
| --- | --- |
| Desenhar paredes | Botão esquerdo do mouse |
| Apagar paredes | Botão direito do mouse |
| Mover o início | `S` + clique esquerdo |
| Mover a saída | `E` + clique esquerdo |
| Resolver (BFS) | `ESPAÇO` |
| Gerar paredes aleatórias | `G` |
| Apagar só o caminho | `R` |
| Limpar tudo | `C` |

## Requisitos 

- Compilador C (`gcc`)
- `make`
- [raylib](https://github.com/raysan5/raylib)
- Ambiente com janela gráfica (no WSL, o WSLg do Windows 11)

## Como compilar e executar

### Windows (sem WSL)

**1.** Baixe o arquivo `labirinto.exe`, que está na raiz deste repositório
   (no GitHub: clique no arquivo e depois no botão de download).
**2.** Dê dois cliques nele para abrir.

> Na primeira execução, o Windows pode mostrar o aviso "O Windows protegeu seu
> computador" (SmartScreen), porque o executável não é assinado. Clique em
> **Mais informações** e depois em **Executar assim mesmo**.

O executável já vem com a raylib embutida, então não é necessário instalar nada.


### Linux

**1. Instale as dependências:**

```bash
sudo apt update
sudo apt install -y build-essential git cmake pkg-config unzip \
  libasound2-dev libx11-dev libxrandr-dev libxi-dev \
  libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev \
  libwayland-dev libxkbcommon-dev
```

**2. Instale o raylib.** Em algumas versões do Ubuntu o pacote `libraylib-dev` não existe. Se `sudo apt install libraylib-dev` funcionar, pule este passo. Caso contrário, compile do fonte:

```bash
cd ~
git clone --depth 1 https://github.com/raysan5/raylib.git
cd raylib
mkdir build && cd build
cmake -DBUILD_SHARED_LIBS=ON ..
make -j$(nproc)
sudo make install
sudo ldconfig
```

**3. Compile e rode o projeto** (dentro da pasta do repositório):

```bash
make
./labirinto
```

> O `Makefile` já inclui as flags de linkagem para Linux (`-lraylib -lGL -lm -lpthread -ldl -lrt -lX11`), então não é necessário passar `LDLIBS`. Depois de compilar, `make run` também executa o programa.

**Usando WSL:** no Windows 11 as janelas gráficas funcionam pelo WSLg. Se necessário, rode `wsl --update` no PowerShell e reabra o Ubuntu. Confira com `echo $DISPLAY` (deve aparecer algo como `:0`). Evite compilar dentro de `/mnt/c/...`; copie o projeto para a pasta do Linux (`~`).

**4. Problemas Comuns**

| Erro | Solução |
| --- | --- |
| `Unable to locate package libraylib-dev` | Compile o raylib do fonte (passo 2 acima). |
| `raylib.h: No such file or directory` | O raylib não está instalado; refaça o passo 2 com `sudo make install`. |
| `error while loading shared libraries: libraylib.so` | Rode `sudo ldconfig`. |
| `undefined reference to ...` na linkagem | Confirme que instalou todos os pacotes `-dev` do passo 1. |
| `cannot open display` / a janela não abre (WSL) | Atualize o WSL (`wsl --update`, depois `wsl --shutdown`) e verifique `echo $DISPLAY`. |
| Janela preta ou erro de OpenGL (WSL) | Tente `LIBGL_ALWAYS_SOFTWARE=1 ./labirinto`. |
| `make` diz que já está atualizado | Rode `make clean` e compile de novo. |

**5. Limpar**

```bash
make clean
```

## Screenshots

*   <img src="https://github.com/user-attachments/assets/f59d0f4a-3083-49cb-8621-6ef0be49d4c0" width="500">
*   <img src="https://github.com/user-attachments/assets/3e735d62-42be-451c-a9c7-d820908ab430" width="500">
*   <img src="https://github.com/user-attachments/assets/0bea88e1-e320-482e-847b-8e2a811c9f96" width="500">

## Link do Vídeo da Apresentação do Projeto

https://youtu.be/Ty2-t3GAhdc

