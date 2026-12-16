<p align="center">
  <img src="../../assets/cover.jpg" width="300" alt="TNRP's Declassified Recomp Survival Guide, capa">
</p>

<h1 align="center">TNRP's Declassified Recomp Survival Guide</h1>

<p align="center">
  <b>Um livro-texto gratuito sobre recompilação estática, escrito a partir do código e dos registros do The Nimbus Recompilation Project.</b><br>
  Primeira edição · dezembro de 2026 · 10 capítulos · 221 páginas
</p>

<p align="center">
  <a href="https://nimbusrecomp.org/textbook/pt-br/"><b>Leia online</b></a> ·
  <a href="TNRP-Declassified-Recomp-Survival-Guide-pt-br.pdf"><b>PDF</b></a> ·
  <a href="TNRP-Declassified-Recomp-Survival-Guide-pt-br.md"><b>Markdown</b></a> ·
  <a href="https://nimbusrecomp.org/">nimbusrecomp.org</a>
</p>

<p align="center">
  <a href="../../README.md">Edição em inglês</a>
</p>

---

## O que é este livro

Este livro reúne o que o The Nimbus Recompilation Project (TNRP) aprendeu ao transformar jogos de console em programas nativos. Os jogos vêm de quatro consoles (GameCube, Game Boy Advance, PSP e PlayStation 2) e todos rodam em uma única engine compartilhada: um renderizador, um host por console e um launcher, no Linux, no Windows e no Android. O código de cada jogo é elevado antecipadamente a código nativo e emite comandos tipados diretamente para esse renderizador. Nada é emulado.

Cada capítulo foi escrito a partir do código e dos registros do projeto. Quando um capítulo dá um número, ele foi medido em um dos jogos do próprio projeto, e o capítulo diz o que foi medido e em quê. Quando um capítulo imprime código, o código está inalterado, e o arquivo e os números de linha são indicados.

## Três formas de ler

| Edição | Ideal para |
|---|---|
| **[Leitor web](https://nimbusrecomp.org/textbook/pt-br/)** | Ler no navegador: um livro de folhear, com páginas duplas no desktop, uma página por vez, deslizando, no celular, uma visualização de leitura em página única, listagens de código recolhíveis, sumário e busca no texto completo |
| **[PDF](TNRP-Declassified-Recomp-Survival-Guide-pt-br.pdf)** | Ler offline e imprimir: 221 páginas com a capa, o sumário, números de página e marcadores para cada parte e cada capítulo |
| **[Markdown](TNRP-Declassified-Recomp-Survival-Guide-pt-br.md)** | Assistentes de IA, busca e ferramentas de texto: o livro inteiro em um só arquivo, com títulos, tabelas e cada listagem de código como um bloco de código cercado |

## Sumário

### Parte I · Fundamentos
Por que recompilar, afinal, e a única regra que decide se um port é rápido: nada emulado.

1. **Por que recompilação estática: o que um jogo nativo pode ser.** O que um jogo nativo em uma engine compartilhada ganha: 24 jogos em três plataformas, cross-play online, modos multijogador que os jogos nunca tiveram, mods, pacotes de texturas feitos a partir do próprio jogo e uma velocidade que ultrapassa o emulador que, no início, rodava mais rápido que ele.
2. **Deixe a caixa para trás: por que um emulador recompilado roda lento.** Elevar a CPU é necessário, mas está longe de ser suficiente. Para onde vai o tempo de quadro quando o hardware do console é levado junto, e como o caminho direto e nativo o recupera.

### Parte II · Colocando um jogo para rodar
De um disco ou ROM a um core nativo que luta, e depois a um core rápido sem engasgos de shader.

3. **Do disco à primeira luta jogável.** A rota do Nimbus Lifter nos quatro consoles: a entrada do jogo, o executável, importações e lacunas, elevação e compilação, e a primeira luta de verdade.
4. **Acelerando um core elevado.** Meça primeiro, corrija a arquitetura, acrescente caminhos rápidos, escreva nativos à mão onde o perfil indicar e termine com PGO e BOLT, sem perder um único bit de exatidão.
5. **Zero engasgos de shader.** Todo pipeline de GPU de que um jogo pode precisar é construído antes do quadro 1: conjuntos de boot independentes de conteúdo, linhas de shader rápidas, uma passada de primeira abertura e uma coleta em quatro dispositivos.

### Parte III · Visual e som
Pacotes de texturas HD feitos a partir do próprio jogo, e o áudio e os vídeos que os acompanham.

6. **Como fazer pacotes de texturas HD.** Enumere estaticamente cada textura, capture o alfa antes do upscaling, gere masters 4x e depois cinco pacotes em formatos de GPU.
7. **Som e vídeos.** Som idêntico em um PC e em um celular: o áudio de cada console reproduzido exatamente em aritmética inteira sobre tempo virtual, o áudio como parte do determinismo e de cada save state, o decodificador certo escolhido por uma ferramenta e quadros HD substituídos nos próprios vídeos do jogo.

### Parte IV · Lançamento
Jogo online entre plataformas, lançamentos que nunca quebram jogos mais antigos e uma engine lançada como vários apps.

8. **Levando um jogo recompilado para o online.** Código nativo determinístico é tudo de que o jogo online precisa: lockstep de entradas para os jogos de console, rollback no estilo GGPO para os apps independentes de GBA, x86-64 e arm64 idênticos bit a bit, estados iniciais de Quick Match, cabos link e conexão sem fio ad hoc levados para o online, e a caça às dessincronizações que escapam.
9. **Lançando sem quebrar jogos mais antigos.** Adicionar um jogo sem mexer em nenhum já lançado: cadastre-o em um único commit, mantenha o comportamento dele atrás do seu próprio id, prove que os jogos antigos não mudaram jogando-os e rode uma cadeia de lançamento que recusa tudo o que não consegue associar ao código-fonte congelado.
10. **De um app para três.** Apps independentes a partir de uma única árvore de código-fonte: uma linha por app, um gerador, instalações lado a lado e todos os apps online na mesma infraestrutura.

## Como cada capítulo é construído

Todo capítulo tem o mesmo esqueleto, para que você encontre o mesmo tipo de material no mesmo lugar:

- um mapa do capítulo e um diagrama;
- as seções que ensinam o método;
- **Armadilhas que custaram horas de verdade**: os erros que custaram tempo ao projeto, com o lugar onde cada um aconteceu;
- **O que você pode copiar agora mesmo**: as ideias para levar ao seu próprio projeto;
- código de referência, impresso linha a linha com o caminho do arquivo e os números de linha.

## Aviso

TNRP's Declassified Recomp Survival Guide. Primeira edição, dezembro de 2026. © 2026 The Nimbus Recompilation Project.

Os títulos de jogos citados neste livro são marcas comerciais de seus respectivos proprietários. Este livro e o projeto não são afiliados a eles nem endossados por eles. Nenhum dado de jogo é incluído ou distribuído.

## Licença

Veja [LICENSE](../../LICENSE).
