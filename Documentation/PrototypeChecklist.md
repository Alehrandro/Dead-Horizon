# Checklist do primeiro protótipo

## Editor
- [ ] Gerar arquivos de projeto e compilar Development Editor.
- [ ] Criar `Content/Maps/Map_Prototype`.
- [ ] Criar chão com colisão e iluminação básica.
- [ ] Adicionar Player Start.
- [ ] Adicionar NavMeshBoundsVolume e confirmar visualização com P.

## Jogador
- [ ] Criar Blueprint filho de `DHCharacter`.
- [ ] Adicionar Skeletal Mesh e Animation Blueprint.
- [ ] Adicionar Spring Arm e câmera.
- [ ] Ajustar rotação da câmera e orientação do personagem.
- [ ] Confirmar WASD, mouse, pulo, corrida, agachar e ataque.

## Zumbi
- [ ] Criar Blueprint filho de `DHZombieCharacter`.
- [ ] Atribuir mesh e animações.
- [ ] Colocar no mapa dentro da área navegável.
- [ ] Confirmar detecção, perseguição e dano.

## UI
- [ ] HUD de vida e stamina.
- [ ] Tela de morte e reinício.
- [ ] Menu principal e menu de pausa.

## Validação
- [ ] Testar em 1920x1080 e 1280x720.
- [ ] Testar perfil de desempenho em hardware-alvo.
- [ ] Confirmar que o mapa mantém 60 FPS como meta inicial no PC de referência.
