# Arquitetura — Dead Horizon

## Decisões iniciais
- Gênero: sobrevivência zumbi.
- Câmera: terceira pessoa.
- Modo: single-player.
- Direção visual: realista otimizada.
- Distribuição pretendida: navegador em PC e celular via Pixel Streaming.

## Camadas
1. Unreal Game: simulação, gameplay, IA, renderização.
2. Web Client: página responsiva, tela de conexão e controles touch.
3. Pixel Streaming: sinalização, WebRTC e sessões de jogo.
4. Backend: identidade, salvamentos e dados persistentes (adicionar quando necessário).
5. GitHub: versionamento e revisão.

## Regra de dependência
O código de gameplay não deve depender diretamente da interface web. O cliente web envia comandos; o jogo valida e executa as ações.

## Primeira fatia vertical
Um mapa pequeno, um personagem, um zumbi, vida, stamina e ataque corpo a corpo. A meta é validar o ciclo completo antes de produzir o mundo aberto.
