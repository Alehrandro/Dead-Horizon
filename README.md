# Dead Horizon

Protótipo inicial de sobrevivência zumbi em terceira pessoa, single-player, com foco em desempenho e futura publicação via navegador usando Unreal Engine Pixel Streaming.

## Estado do projeto

Este repositório é um **scaffold C++ inicial**, não um jogo final pronto. Ele fornece a estrutura de módulos e uma primeira implementação de:
- personagem em terceira pessoa (movimento, pulo, corrida, agachar);
- stamina e vida;
- ataque corpo a corpo em área curta;
- zumbi que detecta, persegue e ataca o jogador;
- GameMode inicial.

Os modelos, animações, mapa, HUD, menu e integração de streaming devem ser configurados no Unreal Editor.

## Requisitos

- Unreal Engine 5.x instalado (use a mesma versão em todos os computadores da equipe).
- Visual Studio 2022 com workload **Game development with C++** (Windows) ou toolchain C++ compatível.
- Git e Git LFS.

## Abrir pela primeira vez

1. Extraia o repositório.
2. Clique com o botão direito em `DeadHorizon.uproject` e escolha **Generate Visual Studio project files** (Windows).
3. Abra `DeadHorizon.sln`.
4. Compile o alvo `Development Editor`.
5. Abra `DeadHorizon.uproject` no Unreal Editor.
6. Crie um mapa em `Content/Maps/Map_Prototype`.
7. Adicione um `NavMeshBoundsVolume` cobrindo o chão do protótipo e pressione `P` para visualizar a navegação.
8. Coloque um ou mais `DHZombieCharacter` no mapa.
9. Crie um Blueprint filho de `DHCharacter` para atribuir o mesh, Animation Blueprint e câmera.
10. Defina o Blueprint do jogador como `Default Pawn Class` no GameMode ou ajuste o GameMode depois de criar o Blueprint.

> A classe C++ fornece a lógica básica, mas não inclui malha esquelética, animações, câmera Spring Arm, HUD, mapa ou assets licenciados.

## Controles iniciais

| Ação | Tecla |
|---|---|
| Andar | WASD |
| Câmera | Mouse |
| Pular | Espaço |
| Correr | Shift |
| Agachar | Ctrl |
| Ataque corpo a corpo | Botão esquerdo |

## Configuração importante do protótipo

- Para um teste rápido, crie um chão simples, iluminação e Player Start.
- Para o zumbi navegar, é obrigatório haver navegação válida: `NavMeshBoundsVolume` e colisão no chão.
- O ataque usa uma varredura curta à frente do personagem; substitua por hitboxes e animações quando os assets forem integrados.
- O movimento usa Axis/Action Mappings clássicos para facilitar o primeiro protótipo. Se o projeto for migrado para Enhanced Input, recrie as mesmas ações em Input Mapping Context.

## Estrutura

- `Source/DeadHorizon`: código C++.
- `Config`: configurações iniciais.
- `Content`: será criado pelo Unreal Editor e conterá mapas, Blueprints, materiais e assets.
- `WebClient`: futuro cliente web responsivo.
- `PixelStreaming`: futura configuração de sinalização e implantação.

## Git LFS e GitHub

Antes do primeiro push:

```bash
git lfs install
git lfs track "*.uasset" "*.umap" "*.fbx" "*.glb" "*.gltf" "*.tga" "*.exr" "*.wav"
git add .gitattributes
git add .
git commit -m "Initial Dead Horizon prototype scaffold"
git branch -M main
git remote add origin https://github.com/SEU-USUARIO/DeadHorizon.git
git push -u origin main
```

Não versionar `Binaries`, `DerivedDataCache`, `Intermediate` ou `Saved`.

## Roadmap imediato

1. Compilar e abrir o projeto na versão UE escolhida.
2. Criar Blueprint do jogador com câmera Spring Arm + Camera.
3. Criar mapa cinza de teste com Player Start e NavMesh.
4. Colocar zumbi e validar perseguição/ataque.
5. Criar HUD de vida e stamina.
6. Criar menu e pausa.
7. Integrar modelos e animações próprios.
8. Só então preparar Pixel Streaming e testes em PC/celular.

## Licenças e assets

Use apenas modelos, sons, fontes e texturas que você tenha direito de utilizar. Registre a origem e licença de cada asset em `Documentation/Assets.md`.
