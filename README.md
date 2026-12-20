# quokkaengine

# estrutura da engine:
a engine é separada em:

## - editor -
depende do imgui e da engine, roda runtime no modo embedded ou numa janela externa dependendo da config do projeto

## - runtime -
executa módulos/subsistemas do core (renderingserver, physicsserver, input, atualiza scenetree, etc), depende da core e só conhece coisas da raylib porque já foram encapsuladas pela core

## - core -
usado pelo runtime, pelo editor e depende da raylib (não conhece o jogo, o runtime nem o editor)

# ----------

runtime não deve depender do editor, para que assim um jogo compilado sozinho funcione fora do editor

jogo exportado = runtime + game


editor = editor + runtime + game


game é um jogo real e fica fora da pasta da engine, os jogos ficam na pasta de projetos setada pelo editor


## coisas que todo jogo precisa (devem ser gerados automaticamente ao criar um projeto):
- CMakeLists.txt (dá fetch na engine para as coisas da engine aparecerem no autocomplete enquanto o usuário programa o jogo e builda o jogo/builda modulos que o editor precisa para exibir os nodes custom dos jogos no menu de adicionar node)
- README.MD (precisa ter nele explicando os comandos de compilação do jogo, etc)
- src/main.cpp
- src/register_types.cpp (registra as classes exclusivas do jogo para aparecerem também no editor)


# roadmap
- Migrar de raylib pra opengl+sdl3? (reduziria a quase nada o tamanho de um projeto e do jogo)
- Levar o runtime para dentro da pasta core?
- Fazer o editor criar o cmakelists.txt de jogo + um src/main.cpp minimo na pasta do projeto toda vez que cria um novo projeto (que nem ele cria o projects.json)
- Salvar a pasta de projetos no settings.cfg na raiz da engine
- Implementar serialização e deserialização das cenas em json (persistencia de cenas)
- Implementar na engine registry de nodes novos para o register_types.cpp do jogo usar
- Falta dar pra setar a cena inicial do jogo no editor (vem depois da serialização de cenas)
- Implementar a janela de inspetor (cada node publica suas propriedades que devem aparecer)
- Implementar a janela de cena (que nem a godot)
- Implementar um jeito de programar na engine (scripting lua/python ou c++ mesmo ou algo do tipo)
- depois vem as features (implementar node de characterbody que conhece colisões do mapa, implementar geometria mais complexa, etc)
