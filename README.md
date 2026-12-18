# quokkaengine

# estrutura da engine:
a engine é separada em:

## - editor -
depende do imgui e da engine, roda runtime no modo embedded ou numa janela externa dependendo da config do projeto

## - runtime -
executa módulos/subsistemas da engine (renderingserver, physicsserver, input, atualiza scenetree, etc), depende da engine e só conhece coisas da raylib porque já foram encapsuladas pela engine

## - engine -
usado pelo runtime, pelo editor e depende da raylib (não conhece o jogo, o runtime nem o editor)

## ----------

runtime não deve depender do editor, para que assim um jogo compilado sozinho funcione fora do editor

jogo exportado = runtime + game


editor = editor + runtime + game


game é um jogo real da engine e fica fora da pasta da engine

# a fazer
por enquanto implementar um sistema que lista projetos ao abrir o editor e ao abrir um projeto isso some e aparece na tela coisas do projeto em si
