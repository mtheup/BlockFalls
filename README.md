# Mini Brick Hill

Protótipo 3D simples em C++17 + OpenGL 3.3, com personagem feito de cubos, câmera em terceira pessoa, movimento e pulo.

## Controles

- `W`, `A`, `S`, `D`: mover
- `Espaço`: pular
- `Esc`: sair

## Compilar localmente

É necessário ter CMake 3.20+, um compilador C++17 e Git. O CMake baixa GLFW, GLM e GLAD automaticamente na primeira configuração.

```bash
cmake -S . -B build
cmake --build build --config Release
```

Execute o binário gerado dentro de `build` (no Windows, normalmente `build/Release/MiniBrickHill.exe` ou `build/MiniBrickHill.exe`; no Linux, `build/MiniBrickHill`).

### Linux

Instale também as dependências de desenvolvimento do X11/Wayland e OpenGL. No Ubuntu, o workflow em `.github/workflows/build.yml` mostra os pacotes necessários.

## Compilação automática pelo GitHub Actions

1. Crie um repositório no GitHub.
2. Envie todos os arquivos deste projeto para a raiz do repositório.
3. Abra a aba **Actions**.
4. O workflow `Build MiniBrickHill` compila o projeto no Ubuntu e no Windows em cada `push` ou `pull request`.
5. Abra a execução para ver os logs. O workflow verifica a compilação; ele não abre uma janela gráfica no servidor do GitHub.

## Dependências

- GLFW 3.4
- GLM 1.0.1
- GLAD 2.0.8
- OpenGL 3.3 Core

As dependências são baixadas pelo CMake com FetchContent; não é necessário adicioná-las manualmente ao ZIP.
