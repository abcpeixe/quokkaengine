# quokkaengine

# estrutura da engine:
a engine é separada em:

## - editor -
depende do imgui e da engine, roda runtime no modo embedded ou numa janela externa dependendo da config do projeto

## - runtime -
executa módulos/subsistemas do core (renderingserver, physicsserver, input, atualiza scenetree, etc), depende da core e só conhece coisas da raylib porque já foram encapsuladas pela core

## - core -
usado pelo runtime, pelo editor e depende da raylib (não conhece o jogo, o runtime nem o editor)

## ----------

runtime não deve depender do editor, para que assim um jogo compilado sozinho funcione fora do editor

jogo exportado = runtime + game


editor = editor + runtime + game


game é um jogo real do core e fica fora da pasta da core

# a fazer
por enquanto implementar um sistema que lista projetos ao abrir o editor e ao abrir um projeto isso some e aparece na tela coisas do projeto em si
