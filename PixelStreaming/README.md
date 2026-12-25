# Pixel Streaming — implantação futura

A implantação deve seguir a documentação correspondente à versão exata da Unreal Engine usada no projeto.

Componentes esperados:
- build empacotado da Unreal com Pixel Streaming habilitado;
- Signalling/Web Server;
- STUN/TURN quando necessário para redes restritivas;
- GPU compatível com o encoder de vídeo;
- HTTPS e domínio para acesso público;
- política de sessão, limite de jogadores e encerramento de instâncias.

O servidor de sinalização sozinho não renderiza o jogo. Cada sessão jogável precisa de uma instância do jogo executando em máquina com recursos gráficos suficientes.
