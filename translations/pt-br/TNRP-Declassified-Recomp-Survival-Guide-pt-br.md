# TNRP's Declassified Recomp Survival Guide

*The Nimbus Recompilation Project · Primeira edição, dezembro de 2026*

Um livro-texto gratuito sobre recompilação estática, escrito a partir do código e dos registros do The Nimbus Recompilation Project. Esta é a edição em Markdown para leitores de IA e ferramentas de texto. O leitor com virada de páginas está em https://nimbusrecomp.org/textbook/pt-br/ e o PDF, em https://nimbusrecomp.org/textbook/pt-br/TNRP-Declassified-Recomp-Survival-Guide-pt-br.pdf.

## Sumário

- Parte I · Fundamentos
  - Capítulo 1: Por que recompilação estática: o que um jogo nativo pode ser
  - Capítulo 2: Deixe a caixa para trás: por que um emulador recompilado roda lento
- Parte II · Colocando um jogo para rodar
  - Capítulo 3: Do disco à primeira luta jogável
  - Capítulo 4: Acelerando um core elevado
  - Capítulo 5: Zero engasgos de shader
- Parte III · Visual e som
  - Capítulo 6: Como fazer pacotes de texturas HD
  - Capítulo 7: Som e vídeos
- Parte IV · Lançamento
  - Capítulo 8: Levando um jogo recompilado para o online
  - Capítulo 9: Lançando sem quebrar jogos mais antigos
  - Capítulo 10: De um app para três

---

> **Aviso**
>
> TNRP's Declassified Recomp Survival Guide. Primeira edição, dezembro de 2026. © 2026 The Nimbus Recompilation Project.
>
> Os títulos de jogos citados neste livro são marcas registradas de seus respectivos donos. Este livro e o projeto não têm vínculo com eles nem são endossados por eles. Nenhum dado de jogo é incluído ou distribuído.
>
> As listagens de código são trechos das árvores de código-fonte do projeto, impressos sem alteração, com seus caminhos de arquivo e números de linha. As medições vêm dos próprios registros de trabalho e registros de lançamento do projeto e são apresentadas junto com o que foi medido e onde.

---

*Prefácio*

## Sobre este livro

Este livro reúne o que o Nimbus Recompilation Project aprendeu ao transformar jogos de console em programas nativos. Os jogos vêm de quatro consoles, GameCube, Game Boy Advance, PSP e PlayStation 2, e todos rodam sobre uma única engine compartilhada: um renderizador, um host por console e um launcher. O próprio código de cada jogo é elevado antecipadamente a código nativo e emite comandos tipados diretamente para esse renderizador. Nada é emulado.

Cada capítulo foi escrito a partir do código e dos registros do projeto. Quando um capítulo dá um número, ele foi medido em um dos próprios jogos do projeto, e o capítulo diz o que foi medido e em quê. Quando imprime código, o código está sem alteração e seu arquivo e números de linha são informados.

### Como o livro está organizado

**Parte I · Fundamentos.** Por que recompilar, afinal, e a única regra que decide se o resultado é rápido: deixar o hardware do console para trás.

**Parte II · Colocando um jogo para rodar.** De um disco ou ROM a um core que luta, e depois a um core rápido e a um renderizador com zero engasgos de shader.

**Parte III · Visual e som.** Pacotes de texturas HD feitos a partir de um inventário estático do jogo, e o áudio e os vídeos ao redor dele.

**Parte IV · Lançamento.** Jogo online entre plataformas, lançamentos que nunca quebram os jogos já lançados e uma engine lançada como vários apps.

### Como cada capítulo é construído

Todo capítulo tem o mesmo esqueleto, para que você encontre o mesmo tipo de material no mesmo lugar: um mapa do capítulo e um diagrama, as seções que ensinam o método, **Armadilhas que custaram horas de verdade** (os erros que custaram tempo ao projeto, com o lugar onde cada um aconteceu), **O que você pode copiar agora mesmo** (as ideias para levar ao seu próprio projeto) e código de referência impresso linha a linha.

### Convenções

Etiquetas marcam o console de que um trecho trata: [GC] [GBA] [PSP] [PS2]. “The Nimbus Lifter” é o lifter do projeto para os quatro consoles. Os caminhos são relativos à árvore de código-fonte. As taxas de quadros são sem limitador, a não ser que um trecho diga o contrário.

---

*TNRP's Declassified Recomp Survival Guide*

# Parte I · Fundamentos

Por que recompilar, afinal, e a única regra que decide se um port é rápido: nada emulado.

---

<!-- Capítulo 1: Por que recompilação estática: o que um jogo nativo pode ser -->

*Capítulo 1 · Fundamentos*

# Por que recompilação estática: o que um jogo nativo pode ser

O primeiro core estático deste projeto rodava a 57 fps, enquanto o emulador de onde ele veio rodava a 267. Quem vê esse número pergunta: por que fazer isso, afinal? Este capítulo responde com os registros do próprio projeto. Um jogo que é código nativo sobre uma engine compartilhada roda em três plataformas a partir de uma única árvore, joga online entre todas elas, ganha modos multijogador que nunca teve, aceita mods porque o código é seu, recebe pacotes de texturas feitos a partir do próprio jogo e, quando a caixa sai de cena, supera o emulador atrás do qual começou. O capítulo 2 explica como chegar lá; este explica por que a viagem vale a pena.

72 builds · Cross-play online · Multijogador acrescentado · Mods e pacotes · Dos registros do projeto · Inclui código de referência reutilizável

*Seção 01 · Primeiros princípios de engenharia*

## A pergunta: 57 contra 267

No primeiro dia em que foi medido, um core de GameCube totalmente elevado chegou a 57 fps numa cena em que o emulador original chegava a 267 no mesmo notebook. O capítulo 2 explica o motivo: os gráficos ainda passavam pelo caminho de um emulador. Mas o número levanta uma pergunta justa para quem está começando um port. Um emulador já roda o jogo. Por que reconstruí-lo como código nativo?

Porque um emulador só pode ser o console. Um jogo nativo sobre uma engine compartilhada pode ser mais do que o console jamais foi. O resto deste capítulo é a lista, com cada item tirado dos registros do projeto:

*Figura 1 — O que um jogo ganha quando se torna código nativo sobre uma engine compartilhada.*

> Rótulos do diagrama: UMA ENGINE NATIVA · O QUE CADA JOGO GANHA · ALCANCE · Linux, Windows, · Android de uma árvore; · um renderizador para · quatro consoles · ONLINE · Toda plataforma numa · só partida; salas, · Quick Match, amigos · NOVOS MODOS · 2 jogadores locais, · jogos de dois consoles · numa tela, visões em · tela cheia online · MODS · Câmeras, regras de HUD, · efeitos de energia, · tinta cel, 60 real, 16:9 · PACOTES · Enumerados a partir · do jogo, cinco níveis, · formatos de GPU, · vinculados no launcher · Nada disso precisa que o console exista em tempo de execução. Tudo isso precisa que o código do jogo seja seu.

*Seção 02 · Alcance*

## Alcance: 24 jogos, 3 plataformas, 72 builds

Um port é código nativo, então ele compila para qualquer alvo para o qual a engine compila. Uma única árvore produz pacotes Linux x86-64, Windows x64 e Android arm64 para cada jogo. O app multijogo reúne 16 jogos de quatro consoles; três apps independentes reúnem o restante. Contando como dois o cartucho que contém dois jogos, são 24 jogos em três plataformas: 72 builds de jogos a partir de uma única engine.

| Console | Jogos no app multijogo |
|---|---|
| [GameCube] | Budokai, Budokai 2, Sagas |
| [GBA] | Supersonic Warriors, Taiketsu |
| [PSP] | Tenkaichi Tag Team, Shin Budokai, Shin Budokai – Another Road, Ridge Racer 2, Gundam vs. Gundam NEXT PLUS, Bleach: Heat the Soul 7 |
| [PS2] | Infinite World, Super Dragon Ball Z, Budokai Tenkaichi 3, Ultimate Ninja 5, Yu Yu Hakusho Forever |
| [Independentes] | Três apps de GBA: A Link to the Past with Four Swords e The Minish Cap; três jogos Sonic Advance; dois jogos Kirby |

**Um renderizador, byte a byte.** A verificação de lançamento da candidata mais recente encontrou o renderizador compartilhado idêntico byte a byte em todas as 22 cópias empacotadas nas três plataformas. Quatro consoles muito diferentes desenham por meio de um único binário.

**Todas as linhas em todas as plataformas.** O registro de lançamento do app multijogo conta 48 de 48 linhas: 16 jogos vezes o pacote Linux, o pacote Android e o pacote Windows. Um jogo não é lançado numa plataforma e fica “para depois” em outra.

*Seção 03 · Online*

## Todas as plataformas jogam juntas

Todo jogo do app multijogo tem um registro de cross-play, e todas as plataformas jogam juntas online. Um celular, um portátil, um notebook Linux e um desktop Windows podem estar na mesma partida, porque cada um roda o mesmo core nativo e a camada de netplay compara o próprio estado do jogo.

| Execução registrada | Resultado |
|---|---|
| **Yu Yu Hakusho, dois portáteis Android** | 14,538 campos pela LAN e 8,605 pelo relay, 0 dessincronizações |
| **Yu Yu Hakusho, um desktop Windows contra um PC Linux** | 11,342 campos, 0 dessincronizações |
| **Yu Yu Hakusho, uma dessincronização entre notebook e portátil** | Detectada no campo 11,280, ressincronizada em 1.2 segundo, partida jogada até o K.O. |
| **Four Swords, quatro jogadores em quatro máquinas** | Duas Linux, duas Windows; cada dispositivo roda os quatro consoles: 3,070+ campos, 0 dessincronizações, 59.6 fps |

O app multijogo usa lockstep; os apps independentes usam rollback (capítulo 8). Os dois só funcionam porque cada dispositivo roda o mesmo código nativo até o mesmo estado.

*Seção 04 · Novos modos*

## Multijogador que os jogos nunca tiveram

Um emulador reproduz o console, então reproduz também os limites do console: um jogo de cabo link precisa de dois consoles, um jogo ad hoc precisa de dois portáteis e um jogo em tela dividida continua dividido. Um port nativo pode mudar isso, porque o host, o renderizador e o launcher são seus.

| Jogo | O original | O que o port acrescenta |
|---|---|---|
| **Todo jogo com modo para dois jogadores** | Dois controles num console, onde o console os tinha | LOCAL 2 PLAYERS funciona em todos os jogos; os cinco jogos de PS2 leem o segundo controle (antes, só um lia) |
| **Jogos de GBA com cabo link** | Dois GBAs e um cabo | Os dois consoles numa janela, lado a lado; online, cada jogador vê e ouve o próprio GBA |
| **Jogos ad hoc de PSP** | Dois portáteis na mesma sala | Dois consoles lado a lado num desktop; online, um console por dispositivo, no próprio modo de rede do jogo |
| **Four Swords** | 2–4 GBAs conectados, só multijogador | 2–4 jogadores numa tela, divididos em 2×2, a 59.7 fps; quatro jogadores online entre plataformas |
| **Budokai Tenkaichi 3** | Versus só em tela dividida numa TV | Online, cada dispositivo mostra o próprio lutador em tela cheia |
| **Ridge Racer 2** | Wireless Battle ad hoc para 2–8 portáteis | Salas online privadas que abrem no próprio menu Wireless Battle do jogo, além de 2 jogadores locais |

> **Como a visão em tela cheia funciona sem mudar o jogo**
>
> O lifter coloca hooks em três funções do próprio jogo: a que escolhe qual jogador a câmera favorece, a que decide se um personagem é desenhado e a que desenha a camada de ofuscamento. Quando o jogo não dá prioridade a nenhum dos lados, o hook responde com o jogador deste dispositivo. A simulação fica intocada, e os cortes de câmera mantêm a resposta do próprio jogo. Como agora as imagens diferem de propósito, a verificação de dessincronização calcula o hash do estado da luta em vez da memória de desenho, e um host recusa um core sem os hooks.

*Seção 05 · Mods*

## Mods, porque o código é seu

Num port nativo, as funções do jogo têm nomes e endereços na sua árvore, e as imagens dele passam pelo seu renderizador. Um mod vira uma linha de tabela, um hook ou uma opção de shader, feito uma vez e oferecido por jogo.

**Ridge Racer 2: uma câmera de perseguição.** O host inverte a própria palavra de preferência de câmera do jogo uma única vez, logo depois da escrita de inicialização do jogo, então a corrida abre em terceira pessoa e o botão do jogador continua alternando a câmera. Uma configuração de perseguição 1, 2 ou 3 escala a distância de perseguição que o jogo carrega a cada corrida e ajusta a inclinação e o balanço. Depois de uma mudança ao vivo, o registro do jogador e o objeto de perseguição ficaram idênticos byte a byte aos de uma corrida carregada com essa configuração.

**Ridge Racer 2: regras de HUD no renderizador.** Uma tabela por jogo identifica as texturas do HUD de corrida por endereço e por hash de texels. A cada quadro, o renderizador mantém, esconde ou move cada grupo; o jogo em si nunca é tocado. Um visual aprimorado acrescenta bloom, correção de cor e um desfoque de velocidade que começa a 120 km/h reais.

**Lutas de PSP: efeitos de energia.** O tratamento de energia de um jogo de luta (núcleo quente, faixas, borda brilhante) é aplicado a todo desenho aditivo e oferecido em todos os jogos de luta de PSP do app.

**GameCube: efeitos de anime e tinta cel.** Os desenhos de efeito são marcados no renderizador e desenhados como uma borda dura em volta de um núcleo quase branco na própria cor, com linhas de velocidade, destaques de impacto, iluminação de energia e efeitos de cenário opcionais. Sagas, o único jogo de GameCube sem cel shading, ganha tinta nos personagens na cópia para a tela. Os dois jogos que já tinham mantêm a própria.

**Lutas de GBA: um nível de cel.** Os dois jogos de luta de GBA ganham um nível de cel de 0 a 11, padrão 3, escolhido no shader de composição pelo número de faixas de cor nos sprites (listagem 1).

**60 real, widescreen, HUD nítido.** Sagas roda o laço do jogo uma vez a cada alguns quadros de vídeo, conforme um byte na memória; o host mantém esse byte em 1, e o jogo simula e desenha 60 vezes por segundo na mesma velocidade de jogo. Os jogos de GameCube mostram 16:9 quando desenham em widescreen. Os HUDs de doze jogos são desenhados na resolução interna, conferidos por um gate.

*Seção 06 · Pacotes de texturas*

## Pacotes de texturas feitos a partir do jogo

Um pacote de substituição sob um emulador costuma ser feito a partir do que alguém fez dump enquanto jogava. Um port nativo pode fazer melhor, porque os próprios decodificadores do jogo estão na sua árvore: enumere toda textura de forma estática e depois faça upscale. A regra atual: primeiro enumere e eleve todo gráfico do disco ou da ROM, capture o alfa antes de qualquer upscaling e depois construa os masters 4x e os pacotes. Uma jogatina nunca é o inventário, e uma cobertura abaixo de 96.5% de todo o inventário estático reprova.

### Exemplo resolvido: Ridge Racer 2

| Etapa | Resultado |
|---|---|
| **Decodificação estática** | O arquivo de dados do jogo decodificado com a própria rotina de compressão do jogo: 5,445 chaves, mais 7,130 pinturas derivadas, 12,265 chaves no total |
| **Chaves que o renderizador pede** | As próprias funções de chave e de decodificação do renderizador reproduzem todas as 5,445; um log de chaves de uma corrida real resolveu 334 de 334 |
| **Contra um dump de jogatina** | 540 texturas em dump feito durante o jogo: 341 exatas, 125 recortes, 73 paletas de tempo de execução, 1 paleta e 0 encontradas só no dump |
| **Alfa** | Mantido por imagem a partir dos dados do jogo; 4,856 chaves totalmente opacas |

**Cinco pacotes, formatos de GPU.** PC 2x, 3x e 4x em BC7; um pacote Android 2x-lite; um pacote Android completo em ASTC. Cada um é DDS com cadeias de mips pré-geradas; um payload PNG ou WebP reprova no gate. Os portáteis recebem só o pacote 2x-lite.

**Pré-carregamento do pacote inteiro, onde essa é a regra.** Os três jogos mais novos (Ultimate Ninja 5, Gundam vs. Gundam, Bleach) carregam o pacote comprimido inteiro antes de jogar. Em Gundam vs. Gundam: um payload de 624.6 MiB, pico de 1.31 GiB de memória de GPU contra 9.76 GiB sem compressão, e zero leituras ou uploads HD durante o jogo.

**Carregamento escolhido por jogo.** Como o carregador é seu, cada jogo recebe o carregamento que lhe convém: um nível inteiro pré-carregado com fallback sob demanda acima do orçamento, um upload assíncrono sob um orçamento de bytes por quadro, ou a criação logo antes do primeiro uso.

**Vinculado no launcher, distribuído em pastas no disco.** Um pacote só carrega quando está vinculado no launcher; o bootstrap limpa qualquer substituição por variável de ambiente. Os arquivos são distribuídos em 256 pastas, nunca mais de 1,000 por pasta: no armazenamento de um portátil, 12,000 arquivos numa única pasta levaram 23.7 s para ser gravados, e os mesmos arquivos a 250 por pasta, 0.78 s.

*Seção 07 · Velocidade*

## Mais rápido do que no ponto de partida

A resposta a “57 contra 267” é o fim da mesma história. Depois que a caixa saiu de cena (capítulo 2), o core final de GameCube rodou a mesma cena no mesmo notebook a 301–317 fps em 1x e 172 em 5x, contra 297–305 e 135–136 do emulador original. Na disputa de lançamento anterior: 297.0 contra 263.8 em 1x e 165.7 contra 86.8 em 5x, quase o dobro da velocidade.

| Comparação | Nosso | Deles |
|---|---|---|
| **GameCube, core final vs emulador original, 1x / 5x** | 301–317 / 172 fps | 297–305 / 135–136 fps |
| **Luta de PS2 vs um port nativo público, desktop, 2x** | 215.2 fps de mediana | 144.3 fps de mediana |
| **O mesmo, num portátil Android, 2x, limitado a 30** | 29.97 fps | 27.6–28.8 fps (16.4–17.2 em 3x) |

Em 4x no desktop, os dois ports ficaram limitados pela GPU e terminaram empatados (74.4 contra 73.4). Os registros não têm nenhuma comparação medida contra um emulador no Android, e este capítulo não afirma nenhuma.

*Seção 08 · O preço*

## O que é preciso

Nada disso sai de graça. Eis o que um projeto deve prever:

**Trabalho por jogo.** Cada jogo precisa da sua elevação, das configurações do host, de estados iniciais, de um inventário de texturas, de linhas de shader coletadas e dos seus gates. A engine é compartilhada; o conhecimento de cada jogo, não.

**Cada jogo paga pelo próximo.** Um método comprovado num jogo é o ponto de partida para o próximo: a pré-compilação de shaders no boot, os estados iniciais, os inventários estáticos de texturas e o rollback começaram todos num jogo e viraram ferramentas para todos os jogos seguintes.

**Prova em dispositivos reais.** Toda afirmação aqui vem de uma execução em hardware real, pelo app real: partidas entre plataformas, taxas de quadros em portáteis, carregamento de pacotes. Esses testes fazem parte do custo de cada lançamento.

**Comece certo ou comece de novo.** Cores otimizados antes de receberem os hooks de online tiveram de ser descartados junto com a candidata construída sobre eles (capítulo 2). Defina o que um jogo precisa do seu core no início do port.

*Seção 09 · Manual de sobrevivência*

## Armadilhas que custaram horas de verdade

- **1. Julgar o método pelo primeiro dia** *(GameCube, primeiro core)* 57 contra 267 parecia um método fracassado. Era um port inacabado, ainda dentro do caminho gráfico de um emulador. Julgue pelo resultado lançado.

- **2. Interpolação chamada de “60 fps”** *(Luta de PS2)* Imagens intermediárias foram oferecidas onde se pediu 60 real. Não são o mesmo recurso; diga qual dos dois você construiu.

- **3. Hooks que mentem para o jogo** *(Tela cheia online)* As primeiras tentativas fizeram o jogo acreditar que não estava em tela dividida e dessincronizaram desde o primeiro segundo. Mude o que é desenhado, nunca o que é simulado.

- **4. Um pacote a partir de uma jogatina** *(Pacotes de texturas)* Um dump só contém o que foi jogado. Enumere de forma estática e conte a cobertura em relação ao inventário inteiro.

- **5. Uma pasta com todos os arquivos** *(Armazenamento Android)* Criar arquivos numa pasta lotada ficou linearmente mais lento num portátil. Distribua os pacotes em pastas pequenas.

*Seção 10 · Traga o seu próprio jogo*

## O que você pode copiar agora mesmo

**Compile todas as plataformas a partir de uma árvore.** Código nativo mais um único renderizador dão a cada jogo todas as plataformas; confira se o renderizador é idêntico byte a byte entre os pacotes.

**Acrescente modos no host, não no jogo.** Consoles lado a lado, visões por dispositivo e salas online ficam no host e no launcher; a simulação do jogo continua como era.

**Mods como linhas e hooks.** Uma palavra de câmera invertida uma vez, uma tabela de HUD, uma marca de efeito: dados por jogo sobre código compartilhado.

**Pacotes a partir de um inventário estático.** Decodifique com as próprias rotinas do jogo, confira contra as chaves do renderizador e depois faça upscale e comprima para formatos de GPU.

*Seção 11 · Código completo e reutilizável do kit de ferramentas Nimbus*

## Código de referência reutilizável (linha a linha)

Dois trechos da cópia do renderizador compartilhado na árvore independente, marcados com os números de linha. Nenhuma linha de código foi alterada. Os caminhos são relativos à árvore de código-fonte.

**Listagem — 1. renderer/base/native/sagas/game_visuals.hpp lines 29–40 — Um nível de cel para jogos que nunca tiveram um** (C++ · 12 linhas)

```cpp
// Cel level profile for the AGB host-cel titles (settings key "cel_level"):
// 0 = off, 1..11 strength, default 3. The level selects the compose shader's
// OBJ colour-band count; fewer bands = stronger cel. The legacy boolean "cel"
// key migrates without changing the picture: 1 used 12 bands (level 3) and
// any value >= 2 used 8 bands (level 7).
inline constexpr int cel_level_default=3;
inline constexpr int cel_level_max=11;
constexpr int resolve_cel_level(bool has_level,int level,bool has_legacy,int legacy,bool default_on=true) noexcept {
  if(has_level) return level<0?0:(level>cel_level_max?cel_level_max:level);
  if(has_legacy) return legacy<=0?0:(legacy==1?cel_level_default:7);
  return default_on?cel_level_default:0;
}
```

**Listagem — 2. renderer/base/native/sagas/settings_menu.hpp lines 486–497 — Efeitos oferecidos por jogo** (C++ · 12 linhas)

```cpp
  if(movie_pack)check("HD movies","hd_movies",1,"Upscaled movies; Classic graphics show the original ones",kIcFilm);   // every console with a linked movie pack (Sagas, Ridge Racer 2: live_graphics.cpp update_movie_override)
  if(gc){
   head("EFFECTS");
   if(native_cel)note("This game's own cel shading is kept as it is.");
   else check("Cel shading","cel",0,"Sculpted shadows and selective ink on the characters",kIcPen);   // was unreachable in the 1.x page (a dead else); the GFX button sets the same key
   check("Anime effects","afx",0,"Coloured energy, see-through auras and soft smoke",kIcSpark);
   combo("Shadows","lfx_shadows",{{0,"Original"},{1,"Hard-edged"},{2,"Sharper - characters redrawn into the shadow"}},0,"How the game's shadows are drawn",kIcDrop);
   check("Speed lines","afx_lines",0,"Bursts on energetic effects (with Anime effects)",kIcBolt,kNow,!anime_fx());
   check("Impact accents","afx_impact",0,"Short flashes on hits (with Anime effects)",kIcBolt,kNow,!anime_fx());
   slider("Impact brightness","afx_flash_max",0,40,25,"%d%%","0 switches the flash off",kIcSun);
   check("Energy lighting","lfx_kilight",0,"Coloured light from energy effects on the surroundings",kIcSun);
   check("World effects","wfx",0,"Stylised sky, water, haze and light for the surroundings",kIcLayers);
```

---

<!-- Capítulo 2: Deixe a caixa para trás: por que um emulador recompilado roda lento -->

*Capítulo 2 · Arquitetura*

# Deixe a caixa para trás: por que um emulador recompilado roda lento

Muitos projetos de recompilação elevam a CPU e depois levam junto o resto do console: um decodificador para os comandos gráficos dele, uma cópia da memória de vídeo, um rasterizador por software, shaders interpretadores e um fallback para cada falha. O resultado é um emulador numa caixa nova. Ele roda como um emulador, ou pior, porque o custo nunca esteve na CPU. Este capítulo mostra para onde vai o tempo de quadro quando a caixa vem junto, com medições feitas nos nossos próprios jogos, e como o caminho direto e nativo recupera esse tempo. Um core elevado é o começo de um port, não o port.

Nada emulado · Comandos tipados diretos · Um só renderizador compartilhado · Sem caminho de fallback · Medido em jogos lançados · Inclui código de referência reutilizável

*Seção 01 · Primeiros princípios de engenharia*

## A caixa: o que é levado junto

A recompilação estática transforma o código de máquina de um jogo em código nativo antes da execução. Isso elimina o interpretador da CPU, e é aí que a maioria dos projetos para de pensar. O jogo continua falando com um chip gráfico, um chip de som, unidades vetoriais e registradores mapeados em memória. Se o port responde a eles do jeito que o console respondia (decodificando os mesmos bytes de comando, mantendo o mesmo layout de memória e rodando o mesmo pipeline em software), o hardware do console foi apenas reconstruído em software em volta de código de CPU nativo. A CPU é rápida; tudo em volta dela é um emulador.

A regra sobre a qual este projeto se apoia: **o core de um jogo é o próprio jogo, recompilado para código nativo, emitindo comandos gráficos tipados diretos para um único renderizador compartilhado. Não há emulação, nem interpretador, nem hardware simulado por baixo, nem caminho de fallback.** Se você se pegar construindo algo que finge ser o console, você entendeu o trabalho errado.

*Figura 1 — O core elevado é o mesmo nas duas linhas. Tudo o que fica à direita dele decide se o port é rápido.*

> Rótulos do diagrama: MESMO CORE ELEVADO · DUAS FORMAS DE DESENHAR UM QUADRO · A CAIXA · Código de CPU elevado · (nativo) · Bytes de comando crus · num decodificador · Cópia da memória de vídeo, · registradores, relógio · Raster por software, · readback, interpretador · GPU, tardia e · subutilizada · O CAMINHO DIRETO · Código de CPU elevado · Chamadas tipadas: desenhos, estado, · uploads; geradas nos pontos de chamada · Um renderizador compartilhado: alvos · por endereço, blend como estado da GPU · GPU faz o trabalho

*Seção 02 · As evidências*

## Para onde vai o tempo de quadro

Cada valor abaixo foi medido em um dos nossos próprios jogos e vem do registro de trabalho dele. Leia todos juntos e um padrão se destaca: depois que o código de CPU é elevado, ele é uma parte pequena do quadro, e as partes levadas junto do console são a maior parte.

| Jogo e parte | O que foi medido |
|---|---|
| [GC] **Primeiro core estático, ainda dentro de um backend gráfico derivado de um emulador** | 57 fps sem limitador a 1x, enquanto o emulador original desenhava 267 fps no mesmo notebook. Uma thread do host estava saturada; 14.5% das amostras dela eram processamento do FIFO de comandos. A conclusão do perfil: compilar antes da execução, por si só, “não transforma aquele código em nível de instrução em algoritmos nativos e eficientes de matriz/renderização”. |
| [GC] **O mesmo jogo, pronto: core nativo, registros tipados, renderizador compartilhado** | O core final rodou a mesma cena no mesmo notebook a 301–317 fps a 1x e 172 fps a 5x, contra 297–305 e 135–136 do emulador original. Na corrida de lançamento anterior: 297.0 contra 263.8 fps a 1x (+12.6%) e 165.7 contra 86.8 a 5x (+90.9%). |
| [PS2] **Unidade vetorial executada por um modelo exato** | Tempo ocupado do worker em 300 quadros de luta: 5,619 ms. Com programas vetoriais nativos: 1,087 ms, cerca de 3.6 ms por quadro. O veredito do registro: “o modelo exato era o quadro”. |
| [PS2] **Leituras do framebuffer por um rasterizador por software** | 1.3 a 2.2 segundos por leitura, e 192 segundos de renderização por software em uma única execução. A reescrita direta lê o próprio alvo da GPU: cerca de 10 a 13 ms por leitura, medidos na GPU de um notebook. |
| [GC] **Um shader interpretador para o combinador de cores do console** | Correto para todas as 824 configurações coletadas, e de 9.55 vezes (variante enxuta, média geométrica) a 29–34 vezes (variante completa) o custo de preenchimento de shaders por programa na GPU de um portátil, num teste sintético de preenchimento. O custo “é o próprio interpretador”. |
| [PS2] **Um fallback na CPU para os lotes que o caminho rápido não pegou** | 6 de 10 lotes do cenário iam para o programa de vértices na CPU: 5 MB de vértices expandidos pela CPU num quadro de 8–10 MB. Enviados para a GPU: 215.4 contra 193.8 fps a 2x usando 1.87 contra 2.69 cores, e 449 KB contra 2,326 KB de dados de quadro por campo. |
| [PS2] **Shading genérico num portátil** | Toda passada rodava variantes genéricas, com 13.6 cópias de snapshot por quadro para o teste de alfa de destino do console. Com framebuffer fetch: de 24.99 a 28.56 fps. Com linhas nativas também para as passadas do jogo: 41.70, e depois 46.50, com cerca de 45 passadas por quadro. |
| [PS2] **O próprio código de CPU elevado** | No perfil de uma luta num desktop, todo o código elevado do jogo somava 7.83% do processo. A thread do renderizador usava 65% de um core e o coletor de gráficos, 59%. Um C ajustado à mão para as funções mais quentes poderia ter afetado no máximo 1.87%. |

> **O que os números dizem**
>
> Elevar a CPU é necessário e está longe de ser suficiente. O primeiro core acima estava totalmente elevado e rodava a cerca de um quinto da velocidade do emulador de onde veio, porque os gráficos ainda eram tratados do jeito do emulador. O port pronto do mesmo jogo, sem a caixa, supera esse emulador, por 91% a 5x. Todo grande ganho desta tabela veio de remover uma peça do hardware do console que tinha sido reconstruída em software.

*Seção 03 · Anatomia*

## As partes da caixa e o que substitui cada uma

Uma caixa raramente é construída de propósito. Cada parte chega como o jeito mais rápido de pôr imagens na tela, e cada uma fica porque removê-la significa reescrever o caminho. Aprenda a reconhecê-las:

| Parte da caixa | Como reconhecê-la | O que a substitui |
|---|---|---|
| **Decodificador do fluxo de comandos** | O core escreve os bytes de comando crus do console (um FIFO gráfico, display lists, pacotes de DMA) e algo os analisa a cada quadro | Chamadas tipadas colocadas nos próprios pontos de chamada gráfica do jogo; zero bytes crus analisados em tempo de execução |
| **Espelho de memória** | Uma cópia, do lado da CPU, da memória de vídeo do console, com rastreamento de páginas e swizzling | Uploads imutáveis e alvos de renderização mantidos como texturas da GPU, indexados pelo endereço do guest |
| **Raster por software e readback** | Pixels calculados na CPU para que o jogo possa lê-los de volta, ou para que uma imagem bata com a do console | Passadas na GPU; leituras atendidas a partir do próprio alvo da GPU |
| **Interpretador** | Um laço, ou um uber shader, que lê os programas do console e os executa em tempo de execução | Programas compilados antes da execução; um programa ausente é uma parada ruidosa, encontrada e compilada antes do lançamento |
| **Caminho de fallback** | “Se o caminho rápido falhar, use o lento”, e ninguém conta as falhas | Nenhum fallback numa build de produto; uma falha é um erro que se identifica |
| **Exatidão em relação a um emulador** | O critério de lançamento é “os mesmos pixels do emulador”, então a construção do console é mantida em todo lugar | Uma lei por jogo escolhida de propósito (Seção 06); emuladores são referências apenas durante o desenvolvimento |

O teste a aplicar a qualquer trecho de código antes de otimizá-lo: **ele está emulando hardware do console?** Espelhos de memória, swizzle e rastreamento de páginas, e gates de exatidão contra um oráculo são os sinais. Se estiver, não o otimize. Encaminhe o trabalho dele para o renderizador compartilhado, do jeito que os outros consoles fazem.

*Seção 04 · Arquitetura*

## O caminho direto, console por console

Quatro consoles com quatro chips gráficos muito diferentes passam por um único renderizador compartilhado, e a regra é a mesma para cada um: as próprias chamadas do jogo viram trabalho nativo de GPU, sem nenhum chip de console reconstruído no meio. É assim que cada front end faz isso, ou é obrigado a fazer:

**GameCube: registros tipados no lugar de bytes de FIFO.** No console, a biblioteca gráfica escreve bytes de comando num gather pipe e o chip os analisa. Aqui, geradores de código dão a cada ponto de escrita gráfica do core elevado um desvio direto: escritas de registrador, cargas de matriz, configuração de arrays e desenhos viram registros tipados de 32 bytes num único fluxo ordenado que só a thread da CPU escreve. Cada registro é o equivalente exato do comando que representa, então as posições dos tokens e das apresentações de quadro ficam onde o FIFO as teria colocado. O renderizador de lançamento não tem nenhum decodificador de FIFO; as display lists são convertidas uma vez por versão.

**GBA: o host captura, nunca desenha.** No início de cada linha visível, o host verifica se a memória de vídeo, a paleta, a tabela de sprites ou os registradores de vídeo mudaram desde o começo do trecho atual. Se mudaram, ele fecha o trecho e entrega ao renderizador um snapshot imutável com a primeira linha e o número de linhas. O renderizador monta o quadro em passadas na GPU: uma resolução do fundo, os materiais dos sprites, a janela de sprites e uma passada de composição que aplica os efeitos de cor do console a partir dos registradores dele. A regra de fronteira está impressa na Seção 11: nenhuma imagem rasterizada pela CPU é aceita.

**PS2: sem memória gráfica, sem rasterizador.** A reescrita direta removeu o espelho de 4 MB da memória de vídeo, o rasterizador por software, a máquina de readback e o código de swizzle. Cada upload é mantido imutável, e uma lista por bloco de 256 bytes registra quais uploads o contêm. Os alvos de renderização são texturas da GPU indexadas pelo endereço. Uma leitura de que o jogo precise é atendida a partir do alvo da GPU por meio de um quadro oculto. Blending, clamping e testes são mapeados para o estado do pipeline da GPU. Os programas da unidade vetorial são compilados para código nativo antes da execução.

**PSP: a mesma regra, escrita como um gate.** Um port de PSP segue a mesma regra que os outros: nenhuma decodificação de display list compilada numa build de lançamento e, para cada jogo, um registro que mostre zero bytes de comando analisados e pelo menos um desenho tipado. A Seção 07 mostra como o gate verifica isso no código-fonte e nos binários prontos.

O padrão é o mesmo para todo console: **as próprias chamadas do jogo viram trabalho tipado no ponto de chamada, e a GPU faz o que o chip do console fazia.** Nenhum console ganha um renderizador próprio e nenhum console é exceção. Um console novo é o quinto do mesmo tipo.

*Seção 05 · Resultados*

## O que deixar a caixa para trás rendeu

Remover a caixa não deixa um jogo rápido por si só. Ela torna o quadro ajustável, porque agora o tempo está em passadas nativas e em código nativo que você pode medir um por um.

### GameCube: de um quinto da velocidade do emulador para à frente dele

| Build | Nosso core, 1x / 5x | Emulador original, 1x / 5x |
|---|---|---|
| **C estático num backend derivado de um emulador** | 57 / 57 fps | 267 / 106 fps |
| **Ajuste do core em andamento** | cerca de 185 / cerca de 98 | 220–300 / 87 |
| **Corrida de lançamento, core guiado por perfil** | 297.0 / 165.7 | 263.8 / 86.8 |
| **Registros tipados diretos, sem decodificador de FIFO** | 346 / 185 | 297–305 / 136 |
| **Core final** | 301–317 / 172 | 297–305 / 135–136 |

Fps sem limitador em uma cena, num notebook. As linhas vêm de dias, builds, versões do emulador e scripts diferentes, e cada uma é lida com o seu próprio registro. A direção não deixa dúvida: o port começou a um quinto da velocidade do emulador enquanto carregava o caminho gráfico do emulador, e terminou à frente em todas as escalas, quase duas vezes mais rápido a 5x.

O caminho do GBA mostra a mesma sequência, passada por passada.

| Etapa | Resultado num portátil a 8x de resolução interna |
|---|---|
| **A imagem na CPU** | O primeiro projeto de alta resolução desenhava a imagem N vezes maior em threads da CPU, exata em relação ao console em todas as escalas. A 4x com um pacote HD, essa imagem, e não o core da CPU, era a maior parte do tempo de quadro. |
| **Snapshots e um compositor na GPU** | O host entrega snapshots; o renderizador compõe. Os timers por passada mostraram então a passada de fundo percorrendo de novo os mapas de tiles para cada um dos 64 subpixels de cada pixel original: 25 ms de um quadro de 30 ms. |
| **Resolver uma vez por pixel original** | O material de cada fundo calculado uma vez a 1x e depois apenas amostrado a 8x: um menu passou de 32 para 109–118 fps sem limitador. |
| **Seis etapas nas lutas** | Um trecho por quadro com registradores por linha, caches indexados por versões de página, captura fora da thread do host: as lutas passaram de 47–50 para 133–162 fps sem limitador. |

Nenhuma dessas etapas podia ser dada enquanto uma imagem na CPU estivesse no caminho. O mesmo vale para o PS2: sem o modelo exato, o worker da unidade vetorial caiu para cerca de 3.6 ms por quadro e a thread da CPU elevada virou o gargalo. É ali que um port deve estar: o custo que resta é o do próprio código do jogo, e as próximas ferramentas são as do capítulo 4, “Acelerando um core elevado”.

*Seção 06 · Lei por jogo*

## O console é uma referência, não um juiz

Uma caixa sobrevive por causa de um argumento: “tem que bater com o console”. Bater é uma escolha, e ela é feita por jogo. Nossos jogos lançados têm imagem idêntica porque essa lei foi escolhida para eles. Um jogo de luta posterior recebeu outra lei (velocidade em relação aos outros ports, julgada a olho em lutas reais) quando ficou claro que a construção exata do console estava custando a corrida. Ports públicos tinham nos vencido em tempo de GPU desenhando contornos, brilho e efeitos de profundidade de forma nativa, em vez de reconstruir a construção em várias passadas do console.

**O que continua exato.** A lógica do jogo. Os dois jogadores numa partida online rodam as mesmas entradas até o mesmo estado, e toda plataforma calcula os mesmos resultados. Onde o comportamento do console é indefinido, por exemplo o resultado de uma divisão por zero, o port dá a resposta do hardware original, de forma idêntica em toda plataforma.

**O que pode mudar.** O jeito como uma imagem é montada. Efeitos nativos, passadas mescladas e passadas do layout do console descartadas são permitidos por jogo, como opções por jogo sobre código compartilhado, enquanto os outros jogos ficam inalterados e isso é provado.

> **Emuladores ficam no laboratório**
>
> Um emulador é uma ótima referência: mostra como uma cena deveria ficar e dá digests para comparar durante o desenvolvimento. Ele nunca vai para um lançamento, nunca vira o runtime, e “os mesmos pixels do emulador” nunca é, por padrão, o critério de lançamento.

*Seção 07 · Fiscalização*

## Gates que mantêm a caixa do lado de fora

Uma regra que não é verificada é quebrada no próximo prazo. O gate de lançamento verifica a regra duas vezes, uma no código-fonte e outra nos pacotes prontos, e os decodificadores e o interpretador são removidos da compilação em vez de desligados.

| Verificação | O que reprova o lançamento |
|---|---|
| **Código-fonte, GameCube** | O código-fonte do renderizador deve ter o caminho de build sem FIFO, e toda build de lançamento do renderizador deve ativar a opção sem FIFO |
| **Código-fonte, GBA** | A interface de cena por snapshot deve existir |
| **Código-fonte, PSP e PS2** | As flags de build sem decodificador devem estar ativadas; nenhuma chamada ativa para um analisador de display list, de DMA ou de pacotes; cada jogo precisa de um registro com zero bytes analisados |
| **Binários prontos** | Cada renderizador e host empacotado é vasculhado em busca do marcador de build e de strings de decodificador, no pacote de cada plataforma |
| **Sem interpretador** | O caminho de produção da unidade vetorial nunca pode chegar ao interpretador, a um fallback rápido ou a um modo de verificação; uma tabela nativa ausente ou rejeitada para o jogo |
| **Cobertura** | Um programa vetorial ausente é uma parada definitiva, nunca um fallback. A varredura de cobertura deve mostrar 0 falhas, 100% de cobertura e 0 traps |

As builds de desenvolvimento ainda podem executar um programa ausente para que uma coleta o encontre e o registre, mas esse código fica dentro de um bloco que uma build de lançamento nunca compila. O gate retira esse bloco antes de ler o corpo das funções (listagem 2).

*Seção 08 · Disciplina*

## Por que o trabalho é puxado de volta

Cada etapa de um port oferece um atalho de volta para a caixa, e as frentes deste projeto pegaram esses atalhos muitas e muitas vezes. A cada vez, o dono do projeto puxou o trabalho de volta. As correções nunca foram questão de estilo. Cada uma tinha um motivo, e o motivo é a lição:

**Porque uma caixa roda muito mal.** Um core totalmente elevado a 57 fps contra os 267 do emulador não é um port que alguém queira. Ninguém joga uma recompilação mais lenta que o emulador que ela substitui. A velocidade é o motivo de recompilar, para começo de conversa.

**Porque existe uma só engine.** Todo jogo roda no mesmo renderizador, no mesmo host e no mesmo launcher. Um atalho tomado para um jogo vira um defeito na engine que todos os jogos compartilham, e uma mudança na engine é provada contra cada jogo que ela afeta. Tudo o que é específico de um jogo fica atrás das flags e das tabelas desse jogo.

**Porque paridade significa construído do mesmo jeito.** Uma checklist certa vez chamou as unidades de som e de vídeo de “modeladas” e chamou isso de paridade. Paridade é, antes de tudo, arquitetura: o mesmo renderizador compartilhado, o mesmo runtime compartilhado, nativo, nada emulado. O que um jogo tem, todo jogo tem, e uma correção entra uma vez para todos eles.

**Porque o critério é definido lá fora.** Os ports públicos dos mesmos jogos, e os emuladores que os jogadores já têm, são a medida de um lançamento: “todos os olhos estarão nele”. Um artigo de pesquisa ou o projeto de um emulador é um ponto de partida, nunca a especificação.

**Porque um fallback esconde a verdade.** Um fallback transforma cada falha numa lentidão silenciosa que ninguém conta: nem o desenvolvedor, nem o revisor, nem o jogador. Uma mudança envolta em fallbacks em 78,585 acessos à memória aumentou o código em 6% e cortou cerca de 1% das instruções; o dono do projeto queria o corte estrutural.

**Porque arquitetura pulada no início custa tudo depois.** Os cores de um jogo foram otimizados, registrados e assinados antes de terem os hooks de sessão de que o modo online precisava. Os cores finais e a candidata construída sobre eles foram jogados fora e refeitos. Defina o que o jogo precisa do core no início do port e depois faça a passada final no core uma única vez.

*Seção 09 · Manual de sobrevivência*

## Armadilhas que custaram horas de verdade

- **1. Uma CPU rápida dentro de uma caixa lenta** *(GameCube, primeiro core)* Um core totalmente elevado rodava a 57 fps enquanto o emulador de onde ele veio rodava a 267, porque os gráficos dele ainda eram tratados do jeito do emulador. Sem a caixa, o core pronto superou esse emulador em todas as escalas. Eleve a CPU e depois deixe a caixa.

- **2. Zero emulação só para a CPU** *(Renderizador do PS2)* A CPU e as unidades vetoriais viraram nativas enquanto o renderizador manteve um emulador do chip gráfico. Aplique a regra a todas as partes do console.

- **3. Otimizar a caixa** *(Renderizador do PS2)* Horas de otimização foram para um caminho em software que depois foi apagado. Pergunte “isto está emulando hardware?” antes de otimizar qualquer coisa.

- **4. Um fallback que esconde as próprias falhas** *(Lotes do cenário no PS2)* Seis de dez lotes do cenário iam em silêncio pelo caminho da CPU. Conte cada falha, e faça de uma falha um erro numa build de produto.

- **5. Um shader genérico para cada passada** *(PS2 num portátil)* Um jogo sem linhas nativas rodava o quadro inteiro em variantes genéricas. Um desenho sem a sua linha tem que ser visível, não lento em silêncio.

- **6. Um interpretador correto** *(Combinador do GameCube)* Um shader interpretador batia com todas as configurações e custava de 10 a 30 vezes o preenchimento. Correto não é o mesmo que aceitável.

- **7. Um marcador de gate que o binário de lançamento não tem** *(Gate de binário)* Uma verificação de binário procurava uma mensagem de estatísticas que um renderizador final não imprime. Escolha um marcador que o binário de lançamento carregue, e teste o gate numa build de lançamento.

- **8. Exatidão como padrão** *(Jogo de luta)* A igualdade de pixels com um emulador prendeu um jogo à construção do console enquanto outros ports o desenhavam de forma nativa. Escolha a lei por jogo, de propósito.

*Seção 10 · Traga o seu próprio jogo*

## O que você pode copiar agora mesmo

**Faça profiling antes de acreditar na elevação.** Meça para onde vai o quadro depois que a CPU é elevada. Se o código elevado for uma parte pequena, o trabalho está no que o cerca.

**Chamadas tipadas no ponto de chamada.** Intercepte as próprias chamadas gráficas do jogo com código gerado e emita registros tipados; nunca junte bytes de comando crus para um decodificador.

**Memória do lado da GPU, indexada pelo endereço.** Mantenha os uploads imutáveis e os alvos na GPU; atenda as leituras a partir do alvo da GPU, nunca de um espelho na CPU.

**Uma falha é um erro.** Nenhum interpretador e nenhum fallback numa build de produto; um programa ausente para de forma ruidosa e é compilado antes do lançamento.

**Submeta o código-fonte e o binário a um gate.** Remova os decodificadores da compilação e depois procure-os nos pacotes prontos, em todas as plataformas.

**Um renderizador para todos os consoles.** Um console novo é mais um front end para o mesmo renderizador, construído do mesmo jeito que os outros.

*Seção 11 · Código completo e reutilizável do kit de ferramentas Nimbus*

## Código de referência reutilizável (linha a linha)

Dois trechos marcados com os números de linha. Nenhuma linha de código foi alterada. Os caminhos são relativos à árvore de código-fonte.

**Listagem — 1. renderer/base/native/sagas/agb_graphics.h lines 9–25 — O snapshot que o host entrega** (C · 17 linhas)

```c
// The machine captures these immutable bytes before entering the next visible
// scanline. Submit spans in increasing scanline order when registers/memory change.
// IO BG2/BG3 references are signed28.8 screen-line-zero origins. A machine
// capturing internal references must subtract PB/PD times the effective screen
// line (first_line, rounded down to its BG mosaic group when enabled).
// No CPU raster image is accepted at this boundary.
typedef struct NimbusAgbGraphicsSnapshot {
 const uint8_t *vram, *palette, *oam, *io;
 size_t vram_bytes, palette_bytes, oam_bytes, io_bytes;
 uint64_t machine_tick;
 uint16_t first_line, line_count;
} NimbusAgbGraphicsSnapshot;
enum NimbusAgbGraphicsUnsupported {
 NAGB_INVALID=1, NAGB_BITMAP=2, NAGB_AFFINE_BG=4, NAGB_WINDOW=8,
 NAGB_BLEND=16, NAGB_MOSAIC=32, NAGB_AFFINE_SINGULAR=64,
 NAGB_ARENA_FULL=128, NAGB_OBJ_WINDOW=256
};
```

**Listagem — 2. tools/releases/2.3/gate23.py lines 778–795 — Nenhum fallback de interpretador numa build de produto** (Python 3 · 18 linhas)

```python
def no_interpreter(tree):
    # owner 2026-11-08: any build with an interpreter fallback fails
    src = (tree / 'runtime/nimbus-ps2-hle/src/ps2_vu1.c').read_text(errors='replace')
    live = re.sub(r'#ifndef NIMBUS_PS2_RELEASE.*?#endif', '', src, flags=re.S)
    def body(sig):
        i = live.find(sig)
        if i < 0: need(False, f'VU1 host has {sig}'); return ''
        j = live.index('{', i); d = 0; k = j
        while True:
            d += (live[k] == '{') - (live[k] == '}')
            if d == 0: return live[j:k + 1]
            k += 1
    run = body('static void vu1_run_main(Ps2Machine* m, uint32_t start) {')
    need(not re.search(r'\bvu1_run_fast(_from)?\s*\(', run), 'no VU1 interpreter fallback: the production VU1 path never enters the fast path / interpreter')
    top = body('void ps2_vu1_run(Ps2Machine* m, uint32_t start) {')
    need(not re.search(r'\bvu1_run_(interp|fast)\s*\(|\bvu1_verify_run\s*\(', top), 'no VU1 interpreter fallback: no interpreter or verify mode can be selected in a product build')
    aot = body('void ps2_vu1_set_aot(')
    need('refused' not in aot and 'fast path' not in aot, 'no VU1 interpreter fallback: a missing or rejected native VU1 table stops the game')
```

---

*TNRP's Declassified Recomp Survival Guide*

# Parte II · Colocando um jogo para rodar

De um disco ou ROM a um core nativo que luta, e depois a um core rápido sem engasgos de shader.

---

<!-- Capítulo 3: Do disco à primeira luta jogável -->

*Capítulo 3 · Nimbus Lifter*

# Do disco à primeira luta jogável

Como um jogo totalmente novo vai de uma imagem de disco ou de um dump de cartucho a um core nativo que sustenta uma luta de verdade com o Nimbus Lifter — um lifter, quatro front ends de console: triagem, o executável, a lista de importações e lacunas, uma elevação estrita, uma build com gate, o ciclo de boot e fechamento de lacunas, rotas de controle determinísticas e saves da primeira execução. Cada passo nomeia a ferramenta que o executa e o jogo lançado que o ensinou, em quatro consoles e 24 ports nativos.

GameCube · PowerPC · Direct GX · Game Boy Advance · ARM/Thumb · PPU · PSP · Allegrex · GE · PlayStation 2 · EE + VU · GS · Exemplos resolvidos de ports lançados · Inclui código de referência reutilizável

*Seção 01 · Primeiros princípios de engenharia*

## A rota e as regras que nunca se dobram

Um jogo novo quase nunca é um projeto de pesquisa. Ele é a rota que o último jogo do mesmo console seguiu, executada em ordem, com as ferramentas que já existem. A ordem é a mesma em todo console; só as ferramentas mudam. Quando a ordem foi pulada, um jogo que deu boot em noventa minutos passou as nove horas seguintes sem produzir nada que um jogador pudesse abrir.

Toda a elevação é feita pelo **Nimbus Lifter**: um lifter com um front end por console, cada um em sua própria pasta — `tools/nimbus-lifter-gc` (PowerPC), `tools/nimbus-lifter-gba` (ARM/Thumb), `tools/nimbus-lifter-psp` (Allegrex) e `tools/nimbus-lifter-ps2` (EE, unidades vetoriais e processador de I/O). Os front ends compartilham as regras abaixo e um único contrato de runtime; eles diferem apenas no que o executável e o hardware de cada console exigem.

Escolha primeiro o seu **jogo modelo**: o jogo lançado mais recente do mesmo console. O arquivo de triagem, o comando de elevação e o log de boot dele são o seu modelo. Cada seção abaixo nomeia o modelo que usamos.

*Figura 1 — Os oito passos para colocar um jogo para rodar. Os passos 1–4 só leem o disco; nada é elevado até que a lista de lacunas e as questões de mídia sejam respondidas por ferramentas.*

> Rótulos do diagrama: A ROTA PARA RODAR UM JOGO · MESMA ORDEM EM TODO CONSOLE · 01 · TRIAGEM · Identidade, arquivos, contêineres, · código fora do executável · 02 · EXECUTÁVEL · A forma exata que o lifter · recebe; tamanhos e hashes · 03 · IMPORTAÇÕES E LACUNAS · O que o jogo chama e que o · host ainda não responde · 04 · NECESSIDADE DE MÍDIA · Codecs decididos por ferramentas · que leem código e dados, não nomes · 05 · ELEVAÇÃO ESTRITA · Não suportado = elevação falha; · duas elevações iguais byte a byte · 06 · BUILD COM GATE · Core de dev; gate antes e · depois; procedência registrada · 07 · BOOT E FECHAR LACUNAS · Leia a linha de parada, feche-a, · repita; só paradas explícitas · 08 · PRIMEIRA LUTA + SAVES · Mantida por minutos, zero traps; · cartão vazio salva e recarrega · Cadastro, linhas de shader, pacotes HD, jogo online e velocidade vêm depois da primeira luta, nessa ordem. São outros capítulos.

> **Regras que nunca se dobram**
>
> 1. **Nativo, sem emulação, sem interpretador.** O código do jogo é elevado antecipadamente a C e compilado. Nunca existe fallback de interpretador numa build de produto. Um emulador pode ser executado como *oráculo de referência* para comparação; o código dele nunca é lançado.
> 2. **Uma instrução não suportada é uma elevação que falhou, não um aviso.** O lifter se recusa a emitir C quando qualquer coisa alcançada é desconhecida, e duas elevações das mesmas entradas precisam ser idênticas byte a byte.
> 3. **Nunca invente sucesso.** Uma chamada, um código de erro, um layout de struct ou um comportamento que você não observou é uma parada explícita no código. Modos tolerantes existem para levantamentos e nunca são lançados.
> 4. **Uma chamada que só o jogo novo faz vive na tabela própria do jogo novo**, ativada pelo ID do jogo, para que os jogos lançados nunca passem por ela.
> 5. **Os nomes vêm só de headers permissivos e das strings do próprio executável** — nunca de tabelas GPL, e nenhum código-fonte GPL jamais é copiado para dentro.
> 6. **Os fatos são medidos por ferramentas, não lidos a olho.** Um codec, um contêiner, um tamanho de save ou uma base de overlay é decidido pela ferramenta que lê código e dados, nunca por um nome de arquivo ou por uma contagem.
> 7. **Os dados do jogo nunca entram na árvore de código-fonte.** Discos, executáveis, C elevado, cores, saves e imagens ficam numa pasta de trabalho por jogo; só relatórios e tabelas entram em commits.

### O mapa de ferramentas

| Passo | Nimbus Lifter · GC | Nimbus Lifter · GBA | Nimbus Lifter · PSP | Nimbus Lifter · PS2 |
|---|---|---|---|---|
| **Triagem** | `new_port.sh` | `agb_intake.py` | `psp_intake.py` | `isomap.py` + o `intake.py` do jogo |
| **Executável** | `main.dol` (+ RELs); funções via `recomp discover` | A própria ROM; cópias na RAM via `agb_ram_copies.py` | `reference_boot.py` (BOOT zerado) ou `prx_reloc.py` | ELF + `islands.py`, `mwo3.py`, `irxsplit.py` |
| **Lista de lacunas** | Hardware, handler 0xC00, microcódigo do DSP, `dgx_game.py` | Serviços da BIOS, linhas de dispositivo | `imports_report.py` → `HLE-GAPS.tsv` | Stubs de syscall vs. switch do kernel, servidores do IOP |
| **Elevação** | `python3 -m recomp` emit + estágios da cadeia | `build_native_core.sh` | `nimbus-lifter-psp/lift.py` | `nimbus-lifter-ps2/lift.py --strict` |
| **Build + gate** | `build_c19_game.sh`, `dgx_gate.sh` | mesmo script (todas as plataformas) | `build_lifted.sh` | `build_lifted.sh` + `core_gate.py` |
| **Ciclo de lacunas** | Boot headless, switches de trace, `stage_ee.py` | `relift_native.sh` | `relift_loop.sh` + linhas `sys_ext` | Seeds + nova elevação, `vu1native.py` |
| **Saves** | Imagem de cartão de 16-Mbit | Linha EEPROM / SRAM / Flash | Pasta `SAVEDATA` | Cartão em pasta `port0/` |

*Seção 02 · GameCube*

## GameCube: do DOL ao Direct GX

No GameCube, o SDK — OS, DVD, áudio, controles, GX — é *recompilado junto com o jogo*, não importado. Por isso a “lista de lacunas” não é uma lista de chamadas de sistema: é o hardware que o host precisa responder, o handler de chamadas de sistema 0xC00 e o microcódigo do DSP que o jogo carrega por upload. O front end de GameCube do Nimbus Lifter descobre as funções, emite C e faz a build do core, e os estágios da cadeia dele reescrevem o acesso ao hardware, fazem o hook do Direct GX e tratam as interrupções. Ele foi provado equivalente nos nossos três ports de GameCube lançados; Budokai 2 foi o jogo que tornou a cadeia independente de jogo, e Budokai 1 foi o terceiro a passar por ela.

**1 · Triagem.** ```bash
bash tools/nimbus-lifter-gc/bin/new_port.sh GAMEID DISC.iso
```

Lê o disco e não altera nada. Escreve `INTAKE.txt` (id, título, número de arquivos, tamanho e hash do DOL, strings do SDK, middleware, pistas da engine), `FILES.tsv`, `orig/main.dol` e um `GAME_PROFILE.md` a partir do modelo. **Você preenche** o perfil: RELs, mapa de símbolos, data do SDK, as palavras do handler 0xC00, o microcódigo do DSP, o PC do loop ocioso.

**2 · Descubra as funções.** ```bash
python3 -m recomp discover --game GAMEID --dol orig/main.dol --out DISCOVERY [--truth MAP]
```

Lê o código do DOL e identifica cada intervalo de função; com um mapa conhecido como `--truth`, informa até onde a descoberta concorda com ele. Os nomes do SDK são copiados por assinatura (`sig_name.py`) e o middleware é nomeado a partir das próprias strings de erro (`strref_name.py`). Os módulos REL são elevados com `--rel FILE --rel-base N`.

**3 · A lista de lacunas do GameCube.** ```bash
python3 tools/nimbus-lifter-gc/chain/dgx/dgx_game.py --dol MAIN.dol --symbols SYMBOLS.txt --out dgx.json
```

Prova palavra por palavra que a biblioteca GX do jogo é igual à que o Direct GX já intercepta com hooks, ou para. Depois, case o handler 0xC00 (7 palavras em um SDK, 9 com dois nops em outros) e tire a impressão digital do microcódigo do DSP. **Você escreve** `host.conf` (loop ocioso, byte de quadro) e `chain.json` (os pontos de yield da troca de threads).

**4 · Emit e build.** ```bash
python3 -m recomp emit --game GAMEID --dol orig/main.dol --ranges RANGES --out TREE
python3 -m recomp build --tree TREE --out CORE --game GAMEID
```

O emit eleva o DOL (ou um REL vinculado) a C compilável; o build o compila com o runtime de CPU próprio e registra cada entrada. Os estágios da cadeia em `tools/nimbus-lifter-gc/chain` aplicam então a reescrita MMIO-first guiada por um perfil de falhas, os hooks do Direct GX e as saídas de interrupção, e `build_c19_game.sh GAME OUT` produz a forma de lançamento.

> **Direct GX: nenhum FIFO em tempo de execução**
>
> A camada GX do jogo entrega ao renderizador compartilhado **registros tipados de 32 bytes** num anel; cada registro é um equivalente exato do que o FIFO teria transportado. O renderizador de lançamento é compilado sem o decodificador de FIFO. Antes desta passada, a decodificação do FIFO custava 14.5% da thread da CPU. O gate é `bash tools/dgx/dgx_gate.sh RENDERER.so LABEL=CORE.so`; o `replay_gate.sh` do próprio jogo confere o hash da RAM, cada checkpoint, o digest de quadro e **zero bytes de FIFO**.

### Dê boot e feche as lacunas

Dê boot headless por um minuto com o rastreamento de DVD ligado. A fase 1 termina quando não resta nenhuma linha “no native code at”; a fase 2, quando boot a frio, título, menus, gameplay com entrada e um save e load no cartão rodam sem nenhuma linha “unimplemented instruction”. Os eventos são agendados em ciclos do guest (CPU de 486 MHz, razão de timebase 12); as interrupções só são atendidas em fronteiras de despacho, e as threads do guest rodam em fibras. O áudio continua sendo código do guest recompilado; a caixa de correio do DSP no host tira a impressão digital do microcódigo carregado e o serve a partir de uma implementação compartilhada.

### Exemplo resolvido: os jogos Budokai

| Dado | Budokai 2 (GZ3E70) | Budokai (GD7E70) |
|---|---|---|
| Arquivos do disco · `main.dol` | 6,642 · 3,035,872 B | 5,272 · 2,307,104 B |
| Funções encontradas / no core | 6,800 / 6,821 | 5,186 / 5,207 |
| Pontos de chamada · thunks | 55,882 · 3,281 | 46,668 · 2,392 |
| O que ensinou | Um scanner heurístico deixou 111 funções como 29 intervalos de lacuna → os intervalos de função são descobertos e conferidos com um mapa de verdade | 21,265,451 falhas de registrador no boot → estágio MMIO-first, 0 falhas; livelock de interrupção dentro de loop → estágio EE |
| Marco | Um primeiro core rápido chegou a uma batalha sem modificações em 2026-10-22; o port foi encomendado em 2026-10-28 e lançado em 2026-11-01 | Terceiro jogo a passar pela cadeia; 437 nomes do SDK copiados por assinatura |

*Seção 03 · Game Boy Advance*

## Game Boy Advance: do cartucho ao core nativo

A rota do GBA se apoia num **oráculo**: um emulador com licença MIT, fixado em um commit, executado offline para registrar cada instrução que o jogo executa e para comparar a RAM região por região. Ele nunca é lançado. Os ports de GBA mais novos — os apps independentes de Sonic e Kirby — são o modelo; Sonic Advance tem o registro mais limpo do cartucho ao gameplay.

**1 · Triagem.** ```bash
python3 tools/nimbus-lifter-gba/agb_intake.py ARCHIVE ROOT
```

Trata o arquivo compactado como não confiável, lê a ROM na memória e escreve uma cópia somente leitura mais `INTAKE.txt`: hashes, cabeçalho e checksum, id e cada string de biblioteca de save (`EEPROM_V`, `SRAM_V`, `FLASH*_V`) e de biblioteca de link com o seu offset. **Ele não decide nada**: o chip de save é medido no oráculo.

**2 · Grave as rotas no oráculo.** ```bash
agb_step ROM SAVE SCRIPT OUTDIR --to FRAME [--from STATE] [--input2 SCRIPT2]
```

Comece pelo estado de passagem de controle capturado da BIOS real, nunca pelo estado de pular a introdução de um emulador. `cov_trace` registra o início de cada instrução; `agb_input_walk.py OUT.in --seed N` escreve entradas aleatórias, parecidas com as de um jogador, para alcançar código que as rotas roteirizadas não alcançam. **Você escreve** os scripts de rota.

**3 · Elevação e build, em todas as plataformas.** ```bash
bash tools/nimbus-lifter-gba/build_native_core.sh CONF OUTDIR [linux|windows|android]
```

Descoberta a partir de traces, a lista aceita, o recompilador ARM/Thumb, uma divisão em unidades de compilação e uma única biblioteca compartilhada. Uma instrução não suportada faz a build falhar. **Você escreve** o CONF do jogo: hash da ROM, traces, entradas, cópias na RAM e chaves como `LZ77_IMAGES` quando o jogo desempacota um segundo programa na RAM.

**4 · Feche as lacunas automaticamente.** ```bash
bash tools/nimbus-lifter-gba/relift_native.sh CONF HOST WORK [ROUNDS] [FRAMES]
```

Cada rodada faz a build do core, executa-o headless com os scripts do CONF e transforma cada parada “missing translation at ADDR” numa entrada. Ele para em código na RAM que nenhuma linha de cópia cobre, numa falha ou depois de ROUNDS — nunca adivinha.

> **Dispositivos, BIOS e saves**
>
> Todos os dispositivos — relógio, LCD, barramento, DMA, timers, IRQ, link, EEPROM, backup — vivem num único runtime, cada um com um teste de contrato; um jogo novo normalmente não escreve código de dispositivo. A BIOS nunca é executada: os serviços dela são reimplementados, com tempo cobrado a partir de uma tabela ajustada no oráculo, e podem ser interrompidos. O host captura a imagem a cada linha como trechos imutáveis, e o renderizador compartilhado os compõe uma única vez. O chip de save é escolhido por uma linha por jogo; meça primeiro com `agb_backup_trace`, que registra cada acesso à janela de save e quais IDs de Flash a biblioteca do jogo aceita.

### Exemplo resolvido: Sonic Advance (ASOE78)

| Etapa | O que aconteceu |
|---|---|
| **Triagem** | 8,388,608 B, checksum do cabeçalho OK; `FLASH_V126` e uma biblioteca de link multijogador encontradas por offset |
| **Chip de save** | A biblioteca aceita três IDs de Flash e recusa três; o ID decide o caminho de apagamento, então a linha responde com o que o oráculo apresenta |
| **Rota** | Um script da seleção de idioma até o primeiro ato, executado até o quadro 7,000 (35,564 registros de trace) |
| **Primeiro core** | 59,171 registros, 0 não suportados; a primeira parada, no campo 7, foi uma “missing translation” num host sem dispositivo Flash |
| **Exatidão** | 7,000 quadros executados nativamente com 0 bytes de diferença de RAM em relação ao oráculo a cada 500 quadros, e um save idêntico |
| **Pelo app** | Gameplay da primeira zona a partir da Library; save idêntico byte a byte ao do oráculo e lido de volta numa segunda inicialização — cerca de 50 minutos depois da triagem, pelos timestamps dos arquivos |
| **Crescimento** | 103,688 registros no quarto core, depois que o Chao Garden desempacotado na RAM e seis traces de passeio aleatório foram adicionados |

*Seção 04 · PSP*

## PSP: ISO, importações e a tabela própria do jogo

A rota do PSP é a mais completa, com um comando para cada passo. O modelo é o port de PSP lançado mais recente, Bleach: Heat the Soul 7, que foi da triagem a uma execução que chegou a uma luta em cerca de 66 minutos.

**1 · Triagem.** ```bash
python3 -I tools/psp-intake/psp_intake.py GAME.iso OUTDIR
```

Escreve os descritores de volume, a árvore de arquivos, `PARAM.SFO`, `UMD_DATA`, os cabeçalhos de módulo e uma verificação de BOOT zerado, mais `FILES.tsv` com hashes. **Você escreve** `INTAKE.md`: confira se os ids do UMD e do disco batem e registre a forma do executável, os contêineres, a mídia e os overlays.

**2 · O executável.** ```bash
python3 tools/nimbus-lifter-psp/prx_reloc.py IN.prx OUT.elf --base 0x08804000
```

Um `BOOT.BIN` comum é realocado. Quando ele é todo zerado, uma captura de referência produz o executável decifrado — execute-a duas vezes e exija dumps idênticos byte a byte. **Você escreve** uma linha na tabela de triagem de executáveis do host: os tamanhos e os dois hashes. Uma linha com hash todo zerado é recusada.

**3 · Importações e a lista de lacunas.** ```bash
python3 -I tools/nimbus-lifter-psp/imports_report.py EBOOT.bin OUTDIR PSPSDK_ROOT UOFW_ROOT
```

Escreve `IMPORTS.tsv` (biblioteca, NID, nome, stub, pontos de chamada). **Você escreve** `HLE-GAPS.tsv`: cada NID é procurado na camada de sistema e classificado como “não faz parte de um port nativo” (respondido com “não disponível”) ou “necessário para jogar”.

**4 · Necessidade de mídia, depois a elevação.** Uma ferramenta de necessidade de mídia decide se o jogo precisa do componente de áudio compilado à parte. Um “sim” exige evidência no código *e* evidência nos dados, e a ferramenta examina o interior dos arquivos compactados. Depois, registre o jogo em `games.py`, comece um arquivo de seeds vazio e faça a elevação com `lift.py --main ... --imports-tsv ... --game-id ID --seeds ...`. Um `unsupported.json` não vazio significa nenhum C.

```bash
NIMBUS_PSP_INCLUDE=runtime/nimbus-cpu-psp/include GAME_ID=ID tools/nimbus-lifter-psp/build_lifted.sh LIFT/split -O1 CORE
GAME_ID=ID LIFT_ARGS="--main ... --imports-tsv ..." tools/nimbus-lifter-psp/relift_loop.sh WORKDIR
```

> **A tabela própria do jogo**
>
> As chamadas que só o jogo novo importa vão numa nova tabela `sys_ext<version>.c`, registrada atrás de uma verificação do ID do jogo numa única linha, para que os jogos mais antigos nunca cheguem a ela. Bleach precisou de 15 linhas; a tabela inteira está impressa na Seção 10. Toda mudança em código compartilhado é listada com o arquivo, o que mudou e por que os jogos lançados continuam no mesmo caminho — e depois os jogos lançados são jogados pelo launcher para mostrar isso.

### Exemplo resolvido: Bleach (NPHG00087)

| Dado | Valor |
|---|---|
| Disco | 559,153,152 B, 1,012 arquivos; `BOOT.BIN` todo zerado → duas capturas de referência de 25 segundos deram o mesmo executável de 2,314,320 B |
| Importações | 39 bibliotecas, 348 funções (310 com nome, 38 desconhecidas); 254 respondidas, 94 ausentes |
| Primeira elevação | 7,724 funções, nada não suportado, nenhuma seed necessária |
| Necessidade de mídia | “Não”: todos os 47 streams de música usam o formato mais antigo e simples |
| Cronologia | Triagem 16:22 · primeiro boot nativo até os logos 16:38 · título e menus 16:54 · execução chegando à luta 17:28 |
| Prova da luta | 18,000 campos (300.3 s de tempo de jogo), 0 importações não implementadas, 25,272,318 desenhos com 0 não suportados |

*Seção 05 · PlayStation 2*

## PlayStation 2: ELF, ilhas, VU1 e o gate do core

O PS2 tem o maior número de peças móveis: a CPU principal, duas unidades vetoriais, o sintetizador gráfico e um processador de I/O que roda os próprios módulos. Todo programa de unidade vetorial vira C nativo antecipadamente, e um gate se recusa a compilar um core que não siga os jogos lançados. O modelo é Yu Yu Hakusho Forever, o port de PS2 mais novo.

**1 · Triagem: disco, ELF, ilhas, módulos.** ```bash
python3 -I tools/un5/isomap.py GAME.iso OUT/iso --extract OUT/files
python3 -I tools/nimbus-lifter-ps2/islands.py ELF --text LO:HI
```

Mapeie cada setor e depois classifique o código fora do intervalo de texto: as ilhas executadas no lugar são elevadas com `--code`; o código que o jogo copia para outro lugar não é. Os overlays passam por `mwo3.py`, e os módulos de I/O empacotados por `irxsplit.py`.

**2 · Syscalls e a lista de lacunas.** Liste os stubs de syscall e confira-os com o switch do kernel e com os servidores de I/O que o host responde. O I/O em modo kernel aparece como pontos `lui 0xB000`, que significam `--io-kseg1`. **Você escreve** as notas de lacunas e quaisquer linhas opcionais só para este jogo.

**3 · Elevação estrita.** ```bash
python3 -I tools/nimbus-lifter-ps2/lift.py --elf ELF --seeds SEEDS.tsv --out LIFT --game-id ID --code LO:HI --strict [--io-kseg1] [--overlay FILE:BASE:END]
```

`--strict` transforma qualquer instrução desconhecida em código alcançado numa elevação que falhou; o lifter se reexecuta com uma seed de hash fixa para que duas elevações sejam idênticas byte a byte. Cada trap “no entry” em tempo de execução significa: adicione uma seed e eleve de novo.

**4 · Build com gate.** ```bash
NIMBUS_PS2_INCLUDE=runtime/nimbus-cpu-ps2/include SONAME=libID.so bash tools/nimbus-lifter-ps2/build_lifted.sh LIFT -O2 OUT
```

O gate do core roda antes da compilação (todo bloco de upload de unidade vetorial coberto, o caminho GIF bruto presente, nenhum `vu1_aot.c`, `-ffp-contract=off`) e depois da ligação (nenhum símbolo de interpretador; o core dispara programas VU1 nativos). Em caso de falha, o core é apagado.

> **Programas de unidade vetorial: C nativo, descoberto estaticamente**
>
> Encontre as cadeias de upload no ELF (`elfmpg.py`), monte a cobertura estática (`mkstatic_entries.py`) e gere C com `vu1native.py --dump DIR --out LIFT --efu-zero --own-entries --carry` (o modo micro da VU0 acrescenta `--vu0`). Os alvos de salto vêm de `vu1jrscan.sh`, nunca de trabalho manual. Um programa não compilado é um trap explícito em tempo de execução. `vu1diff.sh` compara com o modelo exato; acrescentar rótulos de entrada a um programa já provado certa vez segmentou de novo o timing dele, daí o `--baseline`.

### Exemplo resolvido: Yu Yu Hakusho Forever (SLPS-25499)

| Dado | Valor |
|---|---|
| Disco | 98 arquivos; ELF principal de 2,213,936 B, sem overlays; 15 módulos de I/O, cinco deles idênticos byte a byte aos do Ultimate Ninja 5 |
| Censo | 442,660 instruções, 0 desconhecidas; 7,013 funções; 168 stubs de syscall; duas ilhas — um patch de kernel (não elevado) e uma tabela de inicializadores estáticos com 159 entradas (elevada) |
| Primeira elevação | 8,013 funções, 461,694 instruções, 45,231 entradas de despacho, 0 não suportadas; segunda elevação idêntica byte a byte |
| Unidades vetoriais | 20 cadeias de upload; na candidata final, 1,590 de 1,590 programas VU1 e 3 de 3 programas VU0 vinculados, 0 ausentes |
| Hardware novo | O FIFO de memória do controlador de DMA; a VU0 executada no modo float da VU como linha por jogo |
| Manhã da colocação em funcionamento | Um core de dev carregou o estado da seleção de personagens com 0 traps às 08:30; a primeira partida online pelo launcher foi por volta das 12:17 do mesmo dia |

*Seção 06 · Execuções repetíveis*

## Rotas de controle, save states e determinismo

Colocar um jogo para rodar é um ciclo da mesma execução, muitas vezes. Uma **rota de controle** joga o jogo do boot até a luta sem mãos; um **save state** pula os minutos anteriores a ela; um **digest** prova que duas execuções fizeram a mesma coisa. Cada host lê um formato de script simples.

| Console | Formato do script | Exemplo |
|---|---|---|
| [PS2] | `<frame> <buttons hex, active-low> [LX LY RX RY]`; uma linha vale a partir do seu quadro; analógico 80 é o centro | `900 ffbf` (Cross) · `906 ffff` (soltar) |
| [PSP] | `FIELD BUTTONS [FIELDS_HELD=6] [LX LY]`; nomes ou hex; `+N` é relativo | `1200 START` |
| [GameCube] | `--input "9:A,12:A,25:START"` em linha, em segundos emulados; intervalos como `a-b:BTN` | `--input "9:A,25:START"` |
| [GBA] | `FROM TO KEYS`, quadros inclusivos, teclas unidas por `+` | `1000 1005 START` |

Um botão de PS2 pressionado é um bit 0: START `0800`, CROSS `0040`, CIRCLE `0020`, DOWN `4000`. As rotas podem ser gravadas a partir de jogo ao vivo numa build de desenvolvimento e reproduzidas campo a campo desde o boot. Depois de carregar um estado, o host pula as linhas já aplicadas, então um único script serve tanto para uma execução a partir do boot quanto para uma execução a partir de um estado.

### Os quatro comandos de toda colocação em funcionamento

```bash
# boot headless for N frames with a route, a fresh card and digests
nimbushost-ps2 --iso GAME.iso --core libGAME.so --memcard run1/mc --pad-script route.pad --no-live-pad --frames 6300 --digest-every 1500

# save a state at frame 6000 (only at a main-loop boundary; it retries for up to 600 frames, then fails loudly)
nimbushost-ps2 ... --save-state f6000.nps2 --save-state-at 6000

# load it and run to an absolute frame
nimbushost-ps2 ... --load-state f6000.nps2 --frames 6120

# determinism: two runs, each with its own empty card, must print the same frame lines
diff <(grep '^frame ' a/out.txt | sed -E 's/ t=[0-9.]+s//') <(grep '^frame ' b/out.txt | sed -E 's/ t=[0-9.]+s//')
```

Uma linha de quadro traz o hash da RAM, o scratchpad, o estado das unidades vetoriais, as contagens de desenhos e de transferências e a contagem de traps. O host de PSP imprime um digest final e precisa de `--rtc-base fixed`, porque o relógio padrão dele é o relógio de parede. Os hosts de lançamento rejeitam de imediato as opções de teste.

> **Estados antigos carregam bugs antigos**
>
> Um estado capturado com um core anterior reproduz a memória daquele core. Na verificação final, gere de novo cada estado a partir do boot com o host e o core exatos que estão sendo provados, e diga no relatório se uma execução começou do boot ou de um estado.

*Seção 07 · Prova*

## O que conta como primeira luta e saves da primeira execução

**Uma primeira luta é.** - uma luta de verdade, não um menu, logo ou demo de atração;
- mantida por minutos e encerrada de forma limpa;
- zero importações não implementadas e zero desenhos não suportados no relatório;
- vista por alguém: uma pessoa confirma que a imagem é uma luta 3D de verdade antes que o gate a registre;
- por fim, iniciada pelo launcher real na build real — execuções headless são apenas verificações de desenvolvimento.

**Saves da primeira execução.** 1. Comece com um cartão vazio.
2. Jogue até o jogo gravar o save.
3. Uma segunda inicialização precisa carregá-lo.
4. Só então teste um save fornecido — e meça-o primeiro.

Um serviço de save copia o que cabe e retorna sucesso, então um arquivo errado parece um carregamento. O save fornecido de Bleach tinha 147,472 B com 7.999 bits por byte: um save de console criptografado. O save do próprio jogo tinha 147,456 B e foi recarregado.

| Console | Meio de save que o host dá ao jogo |
|---|---|
| [GameCube] | Uma imagem bruta de cartão de 16-Mbit no nível de bytes da interface do cartão; um cartão por jogo |
| [GBA] | O save com bateria do chip e do tamanho exatos, escolhido por uma linha por jogo (EEPROM, SRAM ou Flash com o seu ID) |
| [PSP] | Uma pasta `SAVEDATA/<ID>/<slot>/`; uma pasta que contenha só um arquivo de parâmetros criptografado é recusada |
| [PS2] | Um cartão em pasta com `port0/`; uma pasta semente com exatamente o mesmo nome do save real é copiada para dentro, a menos que o cartão já a contenha |

O gate de luta do PS2 amarra tudo isso a um único core: ele registra o hash do core, recusa uma execução com qualquer trap ou parada explícita, recusa uma pasta de save que não seja a real do jogo e exige um `fight.ok` escrito só depois que alguém viu a luta. Ele está impresso na Seção 10.

*Seção 08 · Manual de sobrevivência*

## Armadilhas que custaram horas de verdade

Cada linha abaixo aconteceu num port lançado. A correção é a regra que seguimos agora.

- **1. Um codec decidido por uma contagem de arquivos** *(PSP · Bleach)* 47 streams de música foram lidos como o formato de áudio mais novo e uma decisão foi tomada com base nisso; a ferramenta de necessidade indicou o formato simples 45 minutos depois. Pergunte à ferramenta, que lê o código e os dados.

- **2. A ferramenta de necessidade nunca olhava dentro dos arquivos compactados** *(PSP · Gundam)* Os vídeos ficavam dentro de um arquivo compactado, então o jogo foi lançado sem o seu componente de som, e as builds de desktop paravam quando um vídeo começava. Agora a ferramenta examina todos os arquivos.

- **3. Um save criptografado contado como carregado** *(PSP · Bleach)* O serviço copiou o que cabia e retornou sucesso. Meça primeiro o tamanho e a entropia; faça o save fornecido jogando.

- **4. Uma regra compartilhada quebrou quatro jogos mais antigos** *(PSP · Gundam)* Uma barreira de pré-carregamento do pacote inteiro fechava os jogos de PSP mais antigos quando os pacotes deles eram vinculados. Todo comportamento novo é selecionado num único lugar pelo ID do jogo, e os jogos lançados são jogados depois de cada mudança compartilhada.

- **5. A elevação ficou sem memória** *(PSP · Gundam)* 56,771 funções não couberam em cerca de 8 GB. `lift.py --stream-emit` escreve o C por meio de um spool em disco; a saída continua idêntica byte a byte.

- **6. Uma interrupção habilitada dentro de um loop nunca era atendida** *(GameCube · Budokai)* O loop de áudio reabilitava as interrupções no meio da fatia, toda fatia terminava com elas desligadas, e o jogo entrava em livelock. O estágio EE sai para o dispatcher quando há uma interrupção pendente.

- **7. Vinte e um milhões de falhas de registrador no boot** *(GameCube · Budokai)* Os registradores de hardware eram alcançados pelo caminho de falha. Um perfil de falhas guia o estágio MMIO-first, até chegar a zero falhas.

- **8. Intervalos de lacuna que nenhuma passada conseguia atingir** *(GameCube · Budokai 2)* Um scanner heurístico juntou 111 funções em 29 blocos. Agora a descoberta encontra cada intervalo e informa a concordância com um mapa de verdade.

- **9. Um layout de save state deslocado em 0x60 bytes** *(GameCube · os três)* Uma definição provisória moveu uma seção; as reproduções divergiram em 870 de 6,912 quadros e o gate não percebeu porque testava o binário antigo. Agora roda uma verificação de layout, e o gate aponta para o binário em teste.

- **10. Boot a partir do estado de pular a introdução de um emulador** *(GBA · Supersonic Warriors)* Um registrador de DMA ficou ativo, a tabela de interrupções ainda estava vazia no primeiro VBlank e o jogo saltou para o endereço 0. Capture o estado real de passagem de controle.

- **11. Um segundo programa desempacotado na RAM** *(GBA · Sonic Advance)* O Tiny Chao Garden é descomprimido na RAM e reutiliza os endereços do jogo principal, então a descoberta o interpretou errado. Declare-o com `LZ77_IMAGES` e confira a seed.

- **12. Rotas roteirizadas deixam código de fora** *(GBA · Kirby)* Código de menu alcançado só jogando à mão parou o core. Seeds de passeio aleatório de `agb_input_walk.py` o encontram antes dos jogadores.

- **13. O tamanho de save do briefing estava errado** *(GBA · Supersonic Warriors)* A EEPROM tinha 512 bytes, não 8 KB, e cada bloco é armazenado invertido. Meça o chip no oráculo.

- **14. Tela preta: as escritas no timer iam para a RAM** *(PS2 · Ultimate Ninja 5)* O timer 2 era escrito pelo espelho do segmento do kernel, então o escalonador ficava ocioso para sempre. `--io-kseg1`; o jogo seguinte o reaproveitou desde a triagem.

- **15. Alvos de salto redescobertos ao longo de seis rebuilds** *(PS2 · Yu Yu Hakusho)* Uma tentativa durante a madrugada depurou travamentos das unidades vetoriais um de cada vez e foi revertida. `vu1jrscan.sh` encontra todos numa única passada, e as flags de timing do jogo modelo vêm primeiro.

- **16. “Zero traps” numa execução que nunca chegou a uma luta** *(PS2 · 1.8)* A pasta de save tinha o nome errado, então a rota nunca saiu dos menus. Agora o gate de luta recusa qualquer pasta que não seja o save real do jogo.

*Seção 09 · Traga o seu próprio lifter*

## O que você pode copiar agora mesmo

Os scripts de triagem, as reproduções determinísticas de scripts de controle, os ciclos automáticos de nova elevação, as tabelas de isolamento de HLE por jogo e os gates binários (`core_gate.py` / `fight_gate.py`) não se importam com qual lifter emitiu o C. Você poderia envolver um lifter de código aberto como PS2Recomp, N64Recomp ou XenonRecomp exatamente nessas mesmas proteções e evitar de imediato 90% das dores de cabeça habituais para colocar um jogo para rodar.

**Triagem antes de elevar qualquer coisa.** `new_port.sh`, `agb_intake.py`, `psp_intake.py` e o padrão de triagem do PS2 leem o disco ou o cartucho, calculam o hash, listam cada arquivo e contêiner e não decidem nada. Aponte-os primeiro para o seu jogo; eles só leem.

**Reproduções determinísticas de scripts de controle.** Um arquivo de rota, um save state num quadro fixo e um digest por quadro. Duas execuções em cartões novos precisam imprimir as mesmas linhas de quadro; quando não imprimem, o seu lifter ou runtime tem um bug não determinístico, e você sabe o quadro em que ele começou.

**Ciclos automáticos de nova elevação.** `relift_native.sh` e `relift_loop.sh` transformam cada parada “missing translation” ou “no entry” numa nova seed e elevam de novo, e param diante de qualquer coisa que não conseguem explicar. Qualquer lifter que aceite pontos de entrada extras se encaixa nesse ciclo.

**Tabelas de isolamento de HLE por jogo.** As chamadas que só o jogo novo faz vão na tabela própria dele, registrada atrás do ID do jogo numa única linha (`sys_ext23.c` e o seu registro). Os seus jogos lançados nunca passam pelas respostas de um jogo novo.

**Gates binários.** `core_gate.py` se recusa a compilar um core que quebre as regras antes e depois da ligação: todo bloco de unidade vetorial coberto, nenhum símbolo de interpretador. `fight_gate.py` vincula uma prova de luta — zero traps, o save real do jogo, uma luta que alguém viu — ao hash exato do core.

**O que você ainda precisa trazer.** O próprio lifter, um runtime que responda ao hardware do seu console e o caminho do renderizador. As proteções acima dizem a você, cedo e de forma explícita, onde cada um deles está errado.

*Seção 10 · Código completo e reutilizável do kit de ferramentas Nimbus*

## Código de referência reutilizável (linha a linha, na ordem da rota)

Cada listagem é um arquivo completo do Nimbus Lifter tal como os ports lançados o usam, exceto o trecho do script de controle, que são três funções inteiras do host de PS2. Comentários que nomeavam revisores internos ou pastas de trabalho foram encurtados; nenhuma linha de código foi alterada. Os caminhos são relativos à pasta da ferramenta ou à árvore de código-fonte.

**Listagem — 1. tools/nimbus-lifter-gc/recomp/frontend/rel.py — O leitor de módulos REL** (Python 3 · 131 linhas)

```python
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""REL versions 1..3, based on the public WiiBrew-linked REL format.

Parsing and linking are separate. Relocation is transactional: an invalid import
or patch leaves every input module untouched.
"""
from dataclasses import dataclass
import struct
from .dol import Image,Section

def align(value,boundary):
    if boundary<=0 or boundary&(boundary-1):raise ValueError('REL alignment must be a power of two')
    return (value+boundary-1)&-boundary

@dataclass(frozen=True)
class Module:
    identifier: int
    version: int
    sections: tuple[Section,...]
    imports: tuple[tuple[int,tuple],...]
    prolog: int
    epilog: int
    unresolved: int
    base: int
    end: int

    def image(self):return Image(tuple(s for s in self.sections if s.data),self.prolog)

def load(data,base):
    if len(data)<0x40:raise ValueError('truncated REL header')
    identifier,_,_,count,table,_,_,version,bss_size,rel_offset,imports,import_size=struct.unpack_from('>12I',data)
    header={1:0x40,2:0x48,3:0x4C}.get(version)
    if header is None or len(data)<header or not identifier:raise ValueError('invalid REL version or module id')
    alignment,bss_align=struct.unpack_from('>2I',data,0x40) if version>=2 else (32,32)
    if align(base,alignment)!=base or base<0 or base+len(data)>1<<32:raise ValueError('invalid REL base')
    if table<header or table+8*count>len(data):raise ValueError('invalid REL section table')
    if import_size%8 or imports+import_size>len(data) or import_size and imports<header:raise ValueError('invalid REL import table')
    sections=[];extent=base+len(data);bss_total=0;file_intervals=[]
    for index in range(count):
        packed,size=struct.unpack_from('>2I',data,table+index*8)
        offset=packed&~1;executable=bool(packed&1)
        if not size:sections.append(Section(index,0,b'',executable,offset));continue
        if offset:
            if offset<header or offset+size>len(data):raise ValueError('REL section outside file')
            if any(offset<b and a<offset+size for a,b in file_intervals):raise ValueError('overlapping REL sections')
            file_intervals.append((offset,offset+size));address=base+offset;body=data[offset:offset+size]
        else:
            bss_total+=size
            if bss_total>bss_size:raise ValueError('REL BSS sections exceed header size')
            address=align(extent,bss_align);extent=address+size
            if extent>1<<32:raise ValueError('REL BSS address overflow')
            body=bytes(size)
        if executable and (address|size)&3:raise ValueError('unaligned REL code')
        sections.append(Section(index,address,body,executable,offset))
    if bss_total!=bss_size:raise ValueError('REL BSS size mismatch')
    entry=[]
    for j in range(3):
        index=data[0x30+j];offset=struct.unpack_from('>I',data,0x34+j*4)[0]
        if not index:entry.append(0);continue
        if index>=count or offset>=len(sections[index].data):raise ValueError('invalid REL entry point')
        entry.append(sections[index].address+offset)
    streams=[];seen=set()
    for position in range(imports,imports+import_size,8):
        module,stream=struct.unpack_from('>2I',data,position)
        if module in seen:raise ValueError('duplicate REL import')
        seen.add(module)
        if stream<rel_offset or stream<header:raise ValueError('invalid REL relocation stream')
        rows=[]
        while True:
            if stream+8>len(data):raise ValueError('unterminated REL relocations')
            row=struct.unpack_from('>HBBI',data,stream);stream+=8
            rows.append(row)
            if row[1]==203:break
        streams.append((module,tuple(rows)))
    return Module(identifier,version,tuple(sections),tuple(streams),*entry,base,extent)

def patch(buffer,offset,kind,target,place):
    if not 0<=target<1<<32:raise ValueError('REL target address overflow')
    width=2 if kind in (3,4,5,6) else 4
    if offset<0 or offset+width>len(buffer) or offset&(width-1):raise ValueError('REL patch out of bounds or unaligned')
    if kind==1:value=target
    elif kind in (3,4,5,6):
        if kind==3 and target>65535:raise ValueError('ADDR16 overflow')
        value=(target if kind in (3,4) else target>>16 if kind==5 else (target+0x8000)>>16)&65535
    elif kind in (2,7,8,9,10,11,12,13):
        relative=kind>=10
        displacement=target-place if relative else target
        displacement=(displacement+(1<<31))%(1<<32)-(1<<31)
        bits=26 if kind in (2,10) else 16
        if displacement&3 or not -(1<<(bits-1))<=displacement<(1<<(bits-1)):
            raise ValueError('REL branch relocation overflow or misalignment')
        mask=((1<<bits)-1)&~3
        previous=int.from_bytes(buffer[offset:offset+4],'big')
        value=(previous&~mask)|(displacement&mask)
        if kind in (8,9,12,13):
            prediction=(kind in (8,12)) != (displacement<0)
            value=(value&~0x200000)|(0x200000 if prediction else 0)
    else:raise ValueError(f'unsupported REL relocation {kind}')
    buffer[offset:offset+width]=value.to_bytes(width,'big')

def link(module,modules=()):
    peers={module.identifier:module}
    for other in modules:
        if other.identifier in peers:raise ValueError('duplicate REL module identifier')
        peers[other.identifier]=other
    bodies=[bytearray(s.data) for s in module.sections]
    for identifier,rows in module.imports:
        if identifier and identifier not in peers:raise ValueError(f'unresolved REL import {identifier}')
        section=None;offset=0
        for delta,kind,index,addend in rows:
            if kind==203:break
            if kind==202:
                if index>=len(bodies) or not bodies[index]:raise ValueError('invalid REL patch section')
                section=index;offset=0;continue
            offset+=delta
            if kind in (0,201):continue
            if section is None:raise ValueError('REL patch before SECTION')
            target=addend
            if identifier:
                sections=peers[identifier].sections
                if index>=len(sections) or not sections[index].data or addend>len(sections[index].data):
                    raise ValueError('invalid REL symbol section or offset')
                target+=sections[index].address
            patch(bodies[section],offset,kind,target,module.sections[section].address+offset)
    sections=tuple(Section(s.index,s.address,bytes(bodies[s.index]),s.executable,s.offset) for s in module.sections)
    return Module(module.identifier,module.version,sections,module.imports,module.prolog,module.epilog,module.unresolved,module.base,module.end)
```

**Listagem — 2. tools/nimbus-lifter-gc/recomp/frontend/dol.py — O leitor de DOL** (Python 3 · 67 linhas)

```python
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""DOL container, from the public WiiBrew format description (DL-1)."""
from dataclasses import dataclass
import struct

@dataclass(frozen=True)
class Section:
    index: int
    address: int
    data: bytes
    executable: bool
    offset: int = 0

    @property
    def end(self):
        return self.address + len(self.data)

@dataclass(frozen=True)
class Image:
    sections: tuple[Section, ...]
    entry: int
    bss_address: int = 0
    bss_size: int = 0

    def read(self, address, size):
        for section in self.sections:
            if section.address <= address and address + size <= section.end:
                start = address - section.address
                return section.data[start:start + size]
        raise ValueError(f"unmapped image range {address:08X}+{size:X}")

    @property
    def text(self):
        return tuple(s for s in self.sections if s.executable)

def load(data: bytes) -> Image:
    if len(data) < 256:
        raise ValueError("truncated DOL header")
    fields = struct.unpack_from(">57I", data)
    sections = []
    intervals = []
    for index in range(18):
        offset, address, size = fields[index], fields[18 + index], fields[36 + index]
        if not size:
            continue
        if offset < 256 or offset + size > len(data):
            raise ValueError(f"DOL section {index}: invalid file bounds")
        if address + size > 1 << 32:
            raise ValueError(f"DOL section {index}: address overflow")
        if index < 7 and (address | size) & 3:
            raise ValueError(f"DOL text {index}: unaligned code")
        if any(address < s.end and s.address < address + size for s in sections):
            raise ValueError("overlapping DOL virtual sections")
        if any(offset < b and a < offset + size for a, b in intervals):
            raise ValueError("overlapping DOL file sections")
        intervals.append((offset, offset + size))
        sections.append(Section(index, address, data[offset:offset + size], index < 7, offset))
    bss, bss_size, entry = fields[54:57]
    if bss + bss_size > 1 << 32:
        raise ValueError("DOL BSS address overflow")
    # BSS can cover holes between initialised sections; do not reject that layout.
    if not any(s.executable and s.address <= entry < s.end and not entry & 3 for s in sections):
        raise ValueError("DOL entry is outside executable sections")
    return Image(tuple(sorted(sections, key=lambda s: s.address)), entry, bss, bss_size)
```

**Listagem — 3. tools/nimbus-lifter-gc/chain/stage_ee.py — Saia para o dispatcher quando houver uma interrupção pendente** (Python 3 · 68 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""stage_ee.py SRC_TREE DST_TREE PLAN_IN PLAN_OUT: kit/chain's interrupt-enable step, for every game built from now on
(owner 2026-10-29: game-agnostic, no band-aids; existing cores - Sagas C19B, Budokai 2 c19r1-bolt - stay as they are).

On hardware an mtmsr that sets MSR[EE] while an external or decrementer interrupt is pending takes it at once. The
host (host-n6/nimbus-host-ee) only checks between dispatches, so a loop whose slices always end with EE off (Budokai 1's
audio middleware's ARAM ring: OSDisableInterrupts / count / OSRestoreInterrupts) never took it. Cores built with this step export
`nimbus_irq_pending`, which the host keeps = (PI cause & mask) || decrementer pending, and leave to the dispatcher right
after such an mtmsr (ctx->pc = the next instruction), where the host takes the interrupt.

Per function file with an mtmsr (`// ADDR: mtmsr` then `ctx->msr = ...;`):
  - the plain body (func_X_orig, no register caching, ctx->downcount live) gets after each mtmsr
      if (nimbus_irq_pending && (ctx->msr & 0x8000u)) { ctx->pc = NEXT; return; }
  - the optimised wrapper (func_X: cached registers, local downcount) runs func_X_orig instead, so no cached value is
    lost on that exit (these are the SDK's interrupt enable/disable/restore functions and exception paths: small).
  - callers see a call that did not return straight and leave to the dispatcher by their own existing path.
DST_TREE is a copy of SRC_TREE with its own paths; PLAN_OUT is PLAN_IN on DST_TREE. Exit 1 on any site it cannot place."""
import json, re, shutil, sys
from pathlib import Path

src, dst, plan_in, plan_out = (Path(a).resolve() for a in sys.argv[1:5])
if dst.exists():
    sys.exit(f'{dst} exists')
shutil.copytree(src, dst, symlinks=True)
S, D = str(src) + '/', str(dst) + '/'
for p in dst.rglob('*'):  # the copy's own paths (unity batches include funcs/ by absolute path)
    if p.is_file() and not p.is_symlink() and p.suffix in ('.c', '.h', '.json', '.tsv', '.txt'):
        t = p.read_text(errors='surrogateescape')
        if S in t:
            p.write_text(t.replace(S, D), errors='surrogateescape')

MT = re.compile(r'^\s*// ([0-9A-F]{8}): mtmsr\b')
SET = re.compile(r'^(\s*)ctx->msr = [^;]+;\s*$')
LABEL = re.compile(r'^label_([0-9A-F]{8}):')
files = sorted(f for f in (dst / 'funcs').glob('func_*.c') if 'ctx->msr = ' in f.read_text())
sites = 0; defined = False; report = []
for f in files:
    name = f.stem; L = f.read_text().split('\n')
    o0 = next((i for i, l in enumerate(L) if re.match(rf'static .*void {name}_orig\(CPUState\* ctx\) {{$', l)), None)
    w0 = next((i for i, l in enumerate(L) if l == f'void {name}(CPUState* ctx) {{'), None)
    if o0 is None or w0 is None or not o0 < w0:
        sys.exit(f'{f.name}: no {name}_orig before {name}: layout not handled')
    out = []; n = 0
    for i, l in enumerate(L):
        out.append(l)
        if o0 < i < w0 and SET.match(l) and i > 0 and MT.match(L[i - 1]):
            nxt = next((LABEL.match(x).group(1) for x in L[i + 1:w0] if LABEL.match(x)), None)
            if nxt is None:
                sys.exit(f'{f.name}:{i + 1}: no instruction after the mtmsr')
            out.append(f'{SET.match(l).group(1)}if (nimbus_irq_pending && (ctx->msr & 0x8000u)) {{ ctx->pc = 0x{nxt}u; return; }}   /* ee */')
            n += 1
        if i == w0:
            out.append(f'    {{ {name}_orig(ctx); return; }}   /* ee: this function has an mtmsr - the plain body, which can leave there */')
    mt_total = sum(1 for i, l in enumerate(L) if o0 < i < w0 and SET.match(l))
    if n == 0 or n != mt_total:
        sys.exit(f'{f.name}: {n} of {mt_total} mtmsr sites placed')
    inc = max(i for i, l in enumerate(out[:20]) if l.startswith('#include'))
    decl = 'volatile int nimbus_irq_pending = 0;   /* ee: kept by the host (nimbus-host-ee) */' if not defined else 'extern volatile int nimbus_irq_pending;'
    defined = True
    out.insert(inc + 1, decl)
    f.write_text('\n'.join(out)); sites += n; report.append(f'{name}\t{n}')

plan = json.loads(plan_in.read_text()); t = json.dumps(plan).replace(S, D).replace('"' + str(src) + '"', '"' + str(dst) + '"')
plan = json.loads(t); plan['tree_id'] = plan.get('tree_id', '') + '-ee'
plan_out.parent.mkdir(parents=True, exist_ok=True); plan_out.write_text(json.dumps(plan, indent=1) + '\n')
(dst / 'EE_SITES.tsv').write_text('function\tmtmsr sites\n' + '\n'.join(report) + '\n')
print(f'stage_ee: {len(files)} functions, {sites} mtmsr sites -> {dst}; plan {plan_out}')
```

**Listagem — 4. tools/nimbus-lifter-gba/agb_intake.py — Triagem de cartucho não confiável** (Python 3 · 166 linhas)

```python
#!/usr/bin/env python3
"""GBA cartridge intake: the INTAKE.txt facts of a new game, from the ROM itself.

  agb_intake.py ARCHIVE ROOT [--by NAME] [--note TEXT]   write ROOT/<ID>/intake/{ARCHIVE copy, x/rom.gba, INTAKE.txt}
  agb_intake.py ARCHIVE --print                           the same facts on stdout, nothing written

ARCHIVE is a .zip holding exactly one .gba, or a bare .gba. The archive is untrusted: member names are checked (no folders, no
'..', one .gba only, at most 32 MiB), the ROM is read into memory and written by this tool into a fresh x/ folder; nothing is
extracted by the zip library. 7z and rar are refused (unpack them by hand into an empty folder and pass the .gba).

Facts, and only facts: size, sha256, sha1, crc32; the header (title, game code, maker, version, the fixed 0x96 byte, the header
checksum against the computed one); the destination letter of the game code (4th character) as printed, with the usual letter table;
every save-library string (EEPROM_V, SRAM_V, SRAM_F_V, FLASH_V, FLASH512_V, FLASH1M_V) and link-library string (MultiSio*,
MultiBoot*, RFU*; an RFU match without 'RFU_' is printed as possibly data) with its offset; every embedded cartridge header (a copy of the ROM's own
logo bytes at +4 of a 4-aligned offset other than 0: its game code, maker and the word at +0xC0, which is the multiboot entry of a
single-pak download image; the review on B8KE01). No save size, link mode or region decision is made here: the chip size is measured on the oracle
(consoles/gba.md 13.2) and the game decides its link modes. Nimbus id = game code + maker (AZLE + 01 -> AZLE01).

Taught by AZLE01 and BZME01 (hand intakes, 2026-11-28); written for the GBA sweep (SABA, KirBA), 2026-12-01.
"""
import argparse, datetime, hashlib, pathlib, re, shutil, sys, zipfile, zlib

MAX_ROM = 32 * 1024 * 1024
SAVE_LIBS = (rb'EEPROM_V\d{3}', rb'SRAM_F_V\d{3}', rb'SRAM_V\d{3}', rb'FLASH1M_V\d{3}', rb'FLASH512_V\d{3}', rb'FLASH_V\d{3}')
LINK_LIBS = (rb'MultiSio[0-9A-Za-z_]*', rb'Multi[Bb]oot[0-9A-Za-z_]*', rb'RFU[0-9A-Za-z_]*')
# The destination letter of a GBA game code, as it is printed in the Nintendo code convention. Printed beside the letter, never used to decide.
DEST = {'E': 'USA', 'P': 'Europe', 'J': 'Japan', 'D': 'Germany', 'F': 'France', 'I': 'Italy', 'S': 'Spain', 'X': 'Europe (other)',
        'Y': 'Europe (other)', 'K': 'Korea', 'C': 'China', 'U': 'Australia'}

def fail(msg):
    sys.exit(f'agb_intake: {msg}')

def read_rom(archive):
    """(member name or None, rom bytes); refuses anything but one plain .gba."""
    suffix = archive.suffix.lower()
    if suffix == '.gba':
        if archive.stat().st_size > MAX_ROM:
            fail(f'{archive}: larger than 32 MiB')
        return None, archive.read_bytes()
    if suffix in ('.7z', '.rar'):
        fail(f'{archive}: {suffix} is not read here; unpack it by hand into an empty folder and pass the .gba')
    if suffix != '.zip':
        fail(f'{archive}: not a .zip or .gba')
    with zipfile.ZipFile(archive) as z:
        infos = z.infolist()
        for i in infos:
            n = i.filename
            if n.startswith('/') or '\\' in n or '..' in n.split('/'):
                fail(f'{archive}: unsafe member name {n!r}')
        gba = [i for i in infos if not i.is_dir() and i.filename.lower().endswith('.gba')]
        if len(gba) != 1:
            fail(f'{archive}: {len(gba)} .gba members ({[i.filename for i in gba]}); exactly one is taken')
        g = gba[0]
        if '/' in g.filename:
            fail(f'{archive}: the .gba sits in a folder inside the zip ({g.filename!r}); unpack by hand')
        if g.file_size > MAX_ROM:
            fail(f'{archive}: {g.filename} declares {g.file_size} bytes, over 32 MiB')
        with z.open(g) as f:
            data = f.read(MAX_ROM + 1)
        if len(data) > MAX_ROM or len(data) != g.file_size:
            fail(f'{archive}: {g.filename} read {len(data)} bytes, declared {g.file_size}')
        return g.filename, data

def strings(data, patterns):
    out = []
    for pat in patterns:
        for m in re.finditer(pat, data):
            out.append((m.start(), m.group(0).decode('ascii')))
    return sorted(set(out))

def embedded_headers(d):
    """(offset, code, maker, word at +0xC0) for every 4-aligned copy of this ROM's own logo block (0x04-0x9F) past offset 0."""
    logo, out, at = d[0x04:0xA0], [], 1
    if len(set(logo)) < 16:
        return None   # a blank or filler logo block would match every run of filler: not scanned
    while True:
        at = d.find(logo, at)
        if at < 0:
            return out
        h = at - 4
        if h > 0 and h % 4 == 0 and h + 0xC4 <= len(d):
            out.append((h, d[h + 0xAC:h + 0xB0].decode('ascii', 'replace'), d[h + 0xB0:h + 0xB2].decode('ascii', 'replace'),
                        int.from_bytes(d[h + 0xC0:h + 0xC4], 'little')))
        at += 1

def facts(archive):
    member, d = read_rom(archive)
    if len(d) < 0xC0:
        fail(f'{archive}: {len(d)} bytes is too short for a GBA header')
    title = d[0xA0:0xAC].rstrip(b'\0').decode('ascii', 'replace')
    code = d[0xAC:0xB0].decode('ascii', 'replace')
    maker = d[0xB0:0xB2].decode('ascii', 'replace')
    if not re.fullmatch(r'[0-9A-Z]{4}', code) or not re.fullmatch(r'[0-9A-Z]{2}', maker):
        fail(f'{archive}: header code {code!r} maker {maker!r} are not a game code; no id is made up')
    computed = (-(sum(d[0xA0:0xBD]) + 0x19)) & 0xFF
    return {
        'archive': archive, 'member': member, 'rom': d,
        'archive_sha256': hashlib.sha256(archive.read_bytes()).hexdigest(),
        'size': len(d), 'sha256': hashlib.sha256(d).hexdigest(), 'sha1': hashlib.sha1(d).hexdigest(),
        'crc32': '%08x' % zlib.crc32(d),
        'title': title, 'code': code, 'maker': maker, 'version': d[0xBC],
        'fixed96': d[0xB2], 'hdr_chk': d[0xBD], 'hdr_computed': computed,
        'save': strings(d, SAVE_LIBS), 'link': strings(d, LINK_LIBS),
        'embedded': embedded_headers(d), 'id': code + maker,
    }

def lines(f, by, note, stored_archive=None):
    dest = f['code'][3]
    hdr_ok = 'ok' if f['hdr_chk'] == f['hdr_computed'] else 'MISMATCH'
    fixed_ok = 'ok' if f['fixed96'] == 0x96 else f'MISMATCH (0x{f["fixed96"]:02x})'
    src = f'source: {f["archive"]}' + (f' (copied to {stored_archive})' if stored_archive else '')
    out = [f'{f["id"]} - GBA cartridge intake by {by}, {datetime.date.today().isoformat()}, tools/nimbus-lifter-gba/agb_intake.py.',
           f'{src}; archive sha256 {f["archive_sha256"]}',
           f'member: {f["member"]!r}, one .gba, read in memory and written to x/rom.gba' if f['member'] else 'member: a bare .gba, copied to x/rom.gba',
           f'rom: {f["size"]:,} B  sha256 {f["sha256"]}  sha1 {f["sha1"]}  crc32 {f["crc32"]}',
           f'header: title {f["title"]!r}, game code {f["code"]}, maker {f["maker"]}, version {f["version"]}, fixed 0x96 {fixed_ok}, '
           f'header checksum 0x{f["hdr_chk"]:02x} computed 0x{f["hdr_computed"]:02x} {hdr_ok} -> Nimbus id {f["id"]}',
           f'destination letter: {dest!r} ({DEST.get(dest, "not in the letter table")}, by the code convention only)']
    out.append('save library: ' + (', '.join(f'{s} at 0x{o:x}' for o, s in f['save']) if f['save'] else 'NONE FOUND (no save, or a library this tool does not know: look)'))
    out.append('  (the chip size is measured on the oracle, never taken from the string: consoles/gba.md 13.2)')
    link = [f'{s} at 0x{o:x}' + ('' if s.startswith('RFU_') else ' (possibly data)' if s.startswith('RFU') else '') for o, s in f['link']]
    out.append('link library: ' + (', '.join(link) if link else 'none found'))
    emb = f['embedded']
    if emb is None:
        out.append('embedded cartridge headers: not scanned (the logo block at 0x04 is blank or filler)')
    else:
        out.append(f'embedded cartridge headers: {len(emb)}' + (': ' + ', '.join(f'0x{o:x} {c}{m} +0xC0={w:08x}' for o, c, m, w in emb) if emb else ''))
    if note:
        out.append(f'note: {note}')
    return out

def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('archive', type=pathlib.Path)
    ap.add_argument('root', type=pathlib.Path, nargs='?', help='games root, e.g. ~/Games/GBA; the tool makes ROOT/<ID>/intake')
    ap.add_argument('--print', action='store_true', help='print the facts, write nothing')
    ap.add_argument('--by', default='agb_intake.py')
    ap.add_argument('--note', default='')
    a = ap.parse_args()
    f = facts(a.archive)
    if a.print or a.root is None:
        print('\n'.join(lines(f, a.by, a.note)))
        return
    intake = a.root.expanduser() / f['id'] / 'intake'
    if intake.exists() and any(intake.iterdir()):
        fail(f'{intake} exists and is not empty; an intake is written once (move it aside to redo)')
    (intake / 'x').mkdir(parents=True, exist_ok=True)
    stored = intake / a.archive.name
    shutil.copyfile(a.archive, stored)
    (intake / 'x' / 'rom.gba').write_bytes(f['rom'])
    (intake / 'x' / 'rom.gba').chmod(0o444)
    text = '\n'.join(lines(f, a.by, a.note, stored)) + '\n'
    (intake / 'INTAKE.txt').write_text(text)
    sys.stdout.write(text)
    print(f'written: {intake}/INTAKE.txt, {intake}/x/rom.gba (read only)')

if __name__ == '__main__':
    main()
```

**Listagem — 5. tools/nimbus-lifter-gba/build_native_core.sh — Core nativo a partir de entradas gravadas** (Bash · 69 linhas)

```bash
#!/usr/bin/env bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# build_native_core.sh CONF OUTDIR [linux|windows|android]: a GBA game's native core (agb-native-r1) from its recorded inputs, every step in
# one place, so a standalone port (AZLE01 first) or a shipped game rebuilds the same core from the same inputs.
# The recipe is the one the shipped natives were built with (Taiketsu's phase-2 core build for BDBE70, the AZLE01 relift):
#   agb_discover (trace + entries + RAM copies, no pointer scan) -> accepted list (discovered records + the trace's RAM records, BIOS records
#   dropped) -> agb_native_recomp --pipeline-development (phase model 2) -> agb_native_split_tu -> compile the split units, the CPU runtime
#   (runtime/nimbus-cpu-agb/src, hidden) and runtime/nimbus-agb/core/agb_native_module.c -> one shared library exporting the core module.
# CONF is a bash file of plain assignments:
#   GAME=AZLE01  ROM=/path/rom.gba  ROM_SHA256=<64 hex>  TRACE="/path/cov_trace.txt [more ...]"  [ENTRIES=/path/entries.txt]  [RAM_COPIES="ROMADDR:RAMADDR:LEN:THUMB ..."]
#   [ACCEPTED=/path/accepted.txt: skip discovery and emit this list as it is]  [BLOCK_SIZE=64]  [CORE_VERSION=agb-native-r1]  [OPT=-O1]
#   [LZ77_IMAGES="ROMADDR:RAMADDR ...": BIOS LZ77 streams the game unpacks into RAM and runs; a RAM_COPIES source may then lie in RAM]
#   [RAM_SEED_CHECK=1: a copy variant is seeded only with trace entries whose recorded opcode matches it (two programs at one RAM address)]
#   (both unset: discovery runs exactly as before; ASOE78 taught them: its Tiny Chao Garden is an LZ77 program entered by SoftReset)
#   [LITERAL_ENTRIES=1: agb_discover --literal-entries: stored callbacks (odd ROM literals on a Thumb push-lr) seeded to a fixed point; unset: as before.
#    B8KE01 taught it: object-state functions reached only through pointers the code stores from literal pools]
#   [RULE_SEEDS="callbacks,tables,switches,lr-returns": agb_discover --rule-seeds: the TriBA recipe for code no branch reaches (stored callbacks,
#    Thumb function-pointer tables, compiler switch tables, ARM lr-call return sites), to a fixed point; unset: as before]
# TRACE may name several cov_trace files (e.g. one per mode): they are concatenated. Relative paths in CONF are relative to the CONF file. Runtime sources: NIMBUS_SOURCE_ROOT (default: the product checkout above this mirror).
# Output in OUTDIR: the core (linux libnimbus-agb-core-GAME.so, windows nimbus-agb-core-GAME.dll, android libnimbus-agb-core-GAME-arm64.so),
# accepted.txt, native.c, unsupported.json, SOURCE.txt (sha256 of every input, tool and output, the compiler). An unsupported record stops the
# build: nothing falls back to an interpreter. Discovery needs Python with Capstone 5.0.9 (PYTHON, default python3).
set -euo pipefail
(( $# >= 2 )) || { echo 'usage: build_native_core.sh CONF OUTDIR [linux|windows|android]' >&2; exit 2; }
here=$(cd "$(dirname "$0")" && pwd); conf=$(realpath "$1"); O=$2; T=${3:-linux}; cd_conf=$(dirname "$conf")
GAME= ROM= ROM_SHA256= TRACE= ENTRIES= RAM_COPIES= LZ77_IMAGES= RAM_SEED_CHECK= LITERAL_ENTRIES= RULE_SEEDS= ACCEPTED= BLOCK_SIZE=64 CORE_VERSION=agb-native-r1 OPT=-O1
source "$conf"
abs() { [ -z "$1" ] && return 0; case $1 in /*) echo "$1";; *) echo "$cd_conf/$1";; esac; }
ROM=$(abs "$ROM"); TR=(); for t in $TRACE; do TR+=("$(abs "$t")"); done; ENTRIES=$(abs "$ENTRIES"); ACCEPTED=$(abs "$ACCEPTED")
[ -n "$GAME" ] && [ -s "$ROM" ] || { echo "CONF needs GAME and an existing ROM" >&2; exit 2; }
got=$(sha256sum "$ROM" | cut -d' ' -f1); [ "$got" = "$ROM_SHA256" ] || { echo "ROM sha256 $got is not the CONF's $ROM_SHA256" >&2; exit 1; }
S=${NIMBUS_SOURCE_ROOT:-$here/../../..}; S=$(realpath "$S"); PY=${PYTHON:-python3}
[ -d "$S/runtime/nimbus-cpu-agb/src" ] && [ -f "$S/runtime/nimbus-agb/core/agb_native_module.c" ] || { echo "no GBA runtime under $S (set NIMBUS_SOURCE_ROOT)" >&2; exit 2; }
case $T in
  linux)   CC=${CC:-clang-20}; LIB=libnimbus-agb-core-$GAME.so; LDF=(-shared) ;;
  windows) MW=${LLVM_MINGW:-$HOME/nimbus-toolchains/llvm-mingw-20250709-ucrt}; CC=$MW/bin/x86_64-w64-mingw32-clang; LIB=nimbus-agb-core-$GAME.dll
           LDF=(-shared -static -Wl,--no-insert-timestamp) ;;   # no build time in the PE header: the same inputs give the same DLL
  android) NDK=${ANDROID_NDK:-$HOME/nimbus-toolchains/android-ndk-r29}; CC=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android33-clang
           LIB=libnimbus-agb-core-$GAME-arm64.so; LDF=(-shared -Wl,-z,max-page-size=16384) ;;
  *) echo "platform $T: linux|windows|android" >&2; exit 2 ;;
esac
command -v "$CC" > /dev/null || [ -x "$CC" ] || { echo "no compiler $CC for $T" >&2; exit 2; }
mkdir -p "$O"; O=$(realpath "$O"); W=$(mktemp -d "${TMPDIR:-/tmp}/agb-core-$GAME.XXXXXX"); trap 'rm -rf "$W"' EXIT
if [ -n "$ACCEPTED" ]; then cp "$ACCEPTED" "$O/accepted.txt"
else
  (( ${#TR[@]} )) || { echo "CONF needs TRACE (cov_trace output) or ACCEPTED" >&2; exit 2; }
  for t in "${TR[@]}"; do [ -s "$t" ] || { echo "no trace $t" >&2; exit 2; }; done; cat "${TR[@]}" > "$W/trace.txt"
  maps=(); for m in $RAM_COPIES; do maps+=(--ram-copy "$m"); done; for m in $LZ77_IMAGES; do maps+=(--lz77 "$m"); done; [ "$RAM_SEED_CHECK" = 1 ] && maps+=(--ram-seed-check); [ "$LITERAL_ENTRIES" = 1 ] && maps+=(--literal-entries); [ -n "$RULE_SEEDS" ] && maps+=(--rule-seeds "$RULE_SEEDS")
  ents=(); [ -n "$ENTRIES" ] && while read -r e _; do [ -n "$e" ] && [ "${e:0:1}" != "#" ] && ents+=(--entry "$e"); done < "$ENTRIES"
  "$PY" -I "$here/agb_discover.py" "$ROM" "$W/disc.cov" --audit "$W/disc.json" --trace "$W/trace.txt" --no-pointer-scan "${maps[@]}" "${ents[@]}" > "$W/discover.log"
  { echo "# $GAME accepted (build_native_core.sh: discovery + the trace's RAM records, no BIOS records)"
    awk '!/^#/ && substr($1,1,2) != "00" {print $1, $2, $3}' "$W/disc.cov" "$W/trace.txt" | LC_ALL=C sort -u; } > "$O/accepted.txt"
fi
python3 -I "$here/agb_native_recomp.py" "$O/accepted.txt" "$O/native.c" --unsupported "$O/unsupported.json" --game-id "$GAME" --rom "$ROM" \
  --block-size "$BLOCK_SIZE" --pipeline-development > "$W/recomp.log" || { echo "emit failed: $(head -c 400 "$O/unsupported.json")" >&2; exit 1; }
python3 -I "$here/agb_native_split_tu.py" "$O/native.c" "$W/split" > /dev/null
R=$S/runtime/nimbus-cpu-agb; CF=(-std=c11 "$OPT" -fPIC -fvisibility=hidden -w -I "$R/include" -ffile-prefix-map="$W"=. -ffile-prefix-map="$S"=.)
mkdir "$W/obj"; export CC W; export CFS="${CF[*]}"
sed "s|^|$W/split/|" "$W/split/MANIFEST.txt" | xargs -P"${JOBS:-$(nproc)}" -I{} sh -c '"$CC" $CFS -I "$W/split" -c "{}" -o "$W/obj/$(basename "{}" .c).o"'
for f in "$R"/src/*.c; do "$CC" "${CF[@]}" -c "$f" -o "$W/obj/rt_$(basename "$f" .c).o"; done   # the CPU helpers the generated code calls, hidden in the core
"$CC" "${CF[@]}" -DNIMBUS_AGB_CORE_GAME="\"$GAME\"" -DNIMBUS_AGB_CORE_VERSION="\"$CORE_VERSION\"" -c "$S/runtime/nimbus-agb/core/agb_native_module.c" -o "$W/obj/module.o"
"$CC" "${LDF[@]}" -o "$O/$LIB" $(ls "$W"/obj/*.o | LC_ALL=C sort)
{ echo "game $GAME core_version $CORE_VERSION platform $T opt $OPT block_size $BLOCK_SIZE"
  echo "compiler $("$CC" --version | head -1)"
  echo "records $(grep -vc '^#' "$O/accepted.txt")"
  cd "$here"; sha256sum agb_discover.py agb_native_recomp.py agb_native_split_tu.py build_native_core.sh
  cd "$S"; find runtime/nimbus-cpu-agb runtime/nimbus-agb/core -type f \( -name '*.c' -o -name '*.h' \) | LC_ALL=C sort | xargs sha256sum
  sha256sum "$conf" "$ROM" "${TR[@]}" ${ENTRIES:+"$ENTRIES"} "$O/accepted.txt" "$O/native.c" "$O/$LIB"; } > "$O/SOURCE.txt"
echo "built $O/$LIB ($T, $(grep -vc '^#' "$O/accepted.txt") records) $(sha256sum "$O/$LIB" | cut -c1-16)"
```

**Listagem — 6. tools/nimbus-lifter-gba/relift_native.sh — O ciclo de nova elevação** (Bash · 38 linhas)

```bash
#!/usr/bin/env bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# relift_native.sh CONF HOST WORK [ROUNDS] [FRAMES] [-- HOST ARGS...]: the relift loop over build_native_core.sh (2.4; the AZLE01 relift
# loop made generic, BZME01 first). Each round builds the core from CONF, runs the native dev host headless on the CONF's scripts, and
# turns the stop "missing translation at ADDR" into a discovery entry (appended to the CONF's ENTRIES file); it ends on a run with no stop,
# a stop that is not a ROM translation (RAM code outside every RAM_COPIES line needs a copy line, a fault needs a person), or after ROUNDS.
# RAM code inside a RAM_COPIES line (e.g. an LZ77_IMAGES program) becomes an entry like ROM code.
#   CONF   build_native_core.sh conf; ENTRIES must name a file (created when missing). INPUT=script [INPUT2=script for a --link 2 run].
#   HOST   a dev nimbushost-agb-native (DEV_TOOLS=1). WORK: output folder (core/, run/, relift.log). FRAMES default 6000.
# The ARM/Thumb mode of a new entry is the one the stop line reports; a link stop line has none, so it is inferred from the code (ARM when at
# least 8 of 16 words carry the always condition), as the AZLE01 relift loop did.
set -uo pipefail
(( $# >= 3 )) || { echo 'usage: relift_native.sh CONF HOST WORK [ROUNDS] [FRAMES] [-- HOST ARGS...]' >&2; exit 2; }
here=$(cd "$(dirname "$0")" && pwd); conf=$(realpath "$1"); host=$(realpath "$2"); W=$3; R=${4:-6}; F=${5:-6000}; shift $(( $# >= 5 ? 5 : $# ))
[ "${1:-}" = "--" ] && shift; extra=("$@")
cd_conf=$(dirname "$conf"); GAME= ROM= ENTRIES= INPUT= INPUT2= RAM_COPIES=; source "$conf"
abs() { [ -z "$1" ] && return 0; case $1 in /*) echo "$1";; *) echo "$cd_conf/$1";; esac; }
ROM=$(abs "$ROM"); ENTRIES=$(abs "$ENTRIES"); INPUT=$(abs "$INPUT"); INPUT2=$(abs "$INPUT2")
[ -n "$ENTRIES" ] && [ -n "$INPUT" ] || { echo "CONF needs ENTRIES and INPUT for a relift" >&2; exit 2; }
touch "$ENTRIES"; mkdir -p "$W"; W=$(realpath "$W")
mode_of() { python3 -I -c 'import sys; r=open(sys.argv[1],"rb").read(); o=int(sys.argv[2],16)&0x1ffffff; w=[int.from_bytes(r[o+i:o+i+4],"little") for i in range(0,64,4)]; print(0 if sum((x>>28)==0xE for x in w)>=8 else 1)' "$ROM" "$1"; }
for i in $(seq 1 "$R"); do
  if ! bash "$here/build_native_core.sh" "$conf" "$W/core" linux > "$W/build.log" 2>&1; then echo "round $i: build failed: $(tail -1 "$W/build.log")" | tee -a "$W/relift.log"; exit 1; fi
  core=$(ls "$W"/core/libnimbus-agb-core-*.so); rm -rf "$W/run"; mkdir -p "$W/run"
  args=(--rom "$ROM" --core "$core" --out "$W/run" --headless --input "$INPUT" --frames "$F"); [ -n "$INPUT2" ] && args+=(--link --input2 "$INPUT2")
  timeout 1800 "$host" "${args[@]}" "${extra[@]}" > "$W/run/out.txt" 2> "$W/run/err.txt"
  stop=$(grep -m1 "pair stopped\|machine stopped" "$W/run/err.txt")
  echo "round $i: $(grep -vc '^#' "$W/core/accepted.txt") records, core $(sha256sum "$core" | cut -c1-16); ${stop:-no stop in $F frames}" | tee -a "$W/relift.log"
  a=$(echo "$stop" | grep -o "missing translation at [0-9a-f]*" | head -1 | awk '{print $4}')
  [ -z "$a" ] && break
  t=$(echo "$stop" | grep -o "missing translation at $a (thumb [01])" | grep -o "[01])" | tr -d ')'); [ -z "$t" ] && t=$(mode_of "$a")
  case $a in 08*|09*|0a*|0b*|0c*|0d*) printf '%x\n' $(( 0x$a | t )) >> "$ENTRIES";;
    *) # RAM code: an entry when a RAM_COPIES line already maps that address (its bytes are known, e.g. inside an LZ77_IMAGES program);
       # otherwise the copy itself is missing and a person adds it (ASOE78 Tiny Chao Garden taught the first case).
       if python3 -I -c 'import sys; a=int(sys.argv[1],16); sys.exit(0 if any(int(d,16)<=a<int(d,16)+int(n,16) for _,d,n,_ in (c.split(":") for c in sys.argv[2].split())) else 1)' "$a" "$RAM_COPIES"; then
         printf '%x\n' $(( 0x$a | t )) >> "$ENTRIES"
       else echo "RAM code at $a (thumb $t): add its ROM -> RAM copy to RAM_COPIES" | tee -a "$W/relift.log"; break; fi;; esac
done
```

**Listagem — 7. tools/nimbus-lifter-psp/imports_report.py — Relatório de importações** (Python 3 · 62 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Census of a PSP ELF: IMPORTS.tsv + IMPORT-SUMMARY.md.
usage: imports_report.py ELF OUTDIR PSPSDK_ROOT UOFW_ROOT"""
import sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import elf_psp, nid

def main(elf, out, pspsdk, uofw):
    data = open(elf, 'rb').read()
    e = elf_psp.PspElf(data).parse()
    table = nid.build_table(pspsdk, uofw, data)
    e.count_call_sites()
    mi = e.modinfo
    rows = []
    for im in e.all_imports():
        name = table.get(im.nid, 'UNKNOWN')
        im.name = name
        rows.append(im)
    with open(os.path.join(out, 'IMPORTS.tsv'), 'w') as f:
        f.write('library\tnid\tresolved_name\tstub_addr\tcall_site_count\n')
        for im in rows:
            f.write('%s\t0x%08x\t%s\t%s\t%d\n' % (
                im.lib, im.nid, im.name,
                '0x%08x' % im.stub_addr if im.stub_addr else 'VAR', im.calls))
    bylib = collections.OrderedDict()
    for im in rows:
        bylib.setdefault(im.lib, []).append(im)
    L = []
    L.append('# Import summary\n')
    L.append('Libraries: %d. Imports: %d (functions %d, variables %d). Resolved %d, unknown %d.\n' % (
        len(bylib), len(rows), sum(1 for i in rows if not i.is_var), sum(1 for i in rows if i.is_var),
        sum(1 for i in rows if i.name != 'UNKNOWN'), sum(1 for i in rows if i.name == 'UNKNOWN')))
    L.append('## Module info\n')
    if mi:
        L.append('name `%s`, attr 0x%04x, version 0x%04x, gp 0x%08x, modinfo at 0x%08x, ent %#x-%#x, stub %#x-%#x\n' % (
            mi.name, mi.attr, mi.version, mi.gp, mi.addr, mi.ent_top, mi.ent_end, mi.stub_top, mi.stub_end))
    L.append('entry 0x%08x\n' % e.entry)
    L.append('## Libraries (resolved/unknown/total, call sites)\n')
    L.append('| library | ver | attr | funcs | vars | resolved | unknown | call sites |\n|---|---|---|---|---|---|---|---|')
    libs = {l.name: l for l in e.import_libs}
    for n, ims in bylib.items():
        l = libs[n]
        r = sum(1 for i in ims if i.name != 'UNKNOWN')
        L.append('| %s | %d | 0x%04x | %d | %d | %d | %d | %d |' % (
            n, l.version, l.attr, l.nfuncs, l.nvars, r, len(ims) - r, sum(i.calls for i in ims)))
    L.append('\n## Exports\n')
    for x in e.export_libs:
        L.append('- lib `%s` ver %d attr 0x%04x: %d funcs, %d vars' % (x.name, x.version, x.attr, x.nfuncs, x.nvars))
        for n, a in x.funcs + x.vars:
            L.append('  - 0x%08x -> 0x%08x %s' % (n, a, table.get(n, 'UNKNOWN')))
    L.append('\n## Unknown NIDs by call_site_count\n')
    L.append('| library | nid | stub | calls |\n|---|---|---|---|')
    for im in sorted((i for i in rows if i.name == 'UNKNOWN'), key=lambda i: -i.calls):
        L.append('| %s | 0x%08x | 0x%08x | %d |' % (im.lib, im.nid, im.stub_addr, im.calls))
    open(os.path.join(out, 'IMPORT-SUMMARY.md'), 'w').write('\n'.join(L) + '\n')
    print('\n'.join(L[:6]))

if __name__ == '__main__':
    main(*sys.argv[1:5])
```

**Listagem — 8. tools/nimbus-lifter-psp/games.py — Campos do lifter por jogo** (Python 3 · 31 linhas)

```python
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Per-game lifter configuration (Nimbus 1.7: the Nimbus Lifter PSP front end serves more than one PSP game).

overlay_region: (lo, hi) guest range whose static jal/j targets are dynamic overlay calls, or None (no code overlays).
pack_extent:    start sector of the overlay container file in the ISO (None: no overlay container).
prx_base:       load base of a relocatable main module (ELF 0xFFA0); the lifter and the host get the image relocated
                to it by prx_reloc.py (None: fixed-address ET_EXEC).
seeds / soname: default seeds file (relative to this directory) and core file name.
"""
GAMES = {
    "NPJH50107": {"title": "Gundam vs. Gundam NEXT PLUS", "overlay_region": (0x09BCF800, 0x09C46C00),
                  "pack_extent": 361568, "prx_base": None, "seeds": "seeds/NPJH50107.tsv", "soname": "libpsp_npjh50107.so",
                  "overlay_format": "mwo3", "overlay_bank_bytes": 0x13e00, "overlay_members": 480},
    "ULUS10537": {"title": "Dragon Ball Z: Tenkaichi Tag Team", "overlay_region": (0x08A814A0, 0x08AEFB70),
                  "pack_extent": 57104, "prx_base": None, "seeds": "seeds/ULUS10537.tsv", "soname": "libpsp_ulus10537.so"},
    "ULUS10234": {"title": "Dragon Ball Z: Shin Budokai - Another Road", "overlay_region": None,
                  "pack_extent": None, "prx_base": 0x08804000, "seeds": "seeds/ULUS10234.tsv", "soname": "libpsp_ulus10234.so"},
    "ULUS10081": {"title": "Dragon Ball Z: Shin Budokai", "overlay_region": None,
                  "pack_extent": None, "prx_base": 0x08804000, "seeds": "seeds/ULUS10081.tsv", "soname": "libpsp_ulus10081.so"},
    "UCES00422": {"title": "Ridge Racer 2", "overlay_region": None,
                  "pack_extent": None, "prx_base": 0x08804000, "seeds": "seeds/UCES00422.tsv", "soname": "libpsp_uces00422.so"},
    # 2.3: fixed-address ET_EXEC at 0x08804000 (one segment, file 0x234980, memory 0x447000), no code overlays (games/NPHG00087/INTAKE.md)
    "NPHG00087": {"title": "Bleach: Heat the Soul 7", "overlay_region": None,
                  "pack_extent": None, "prx_base": None, "seeds": "seeds/NPHG00087.tsv", "soname": "libpsp_nphg00087.so"},
}

def get(game_id):
    if game_id not in GAMES:
        raise SystemExit("unknown game id %r (tools/nimbus-lifter-psp/games.py knows %s)" % (game_id, ", ".join(sorted(GAMES))))
    return GAMES[game_id]
```

**Listagem — 9. runtime/nimbus-psp-hle/src/sys/sys_ext23.c — A tabela de sistema própria de um jogo** (C · 45 linhas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// Nimbus 2.3 (NPHG00087, Bleach: Heat the Soul 7) sys additions, in their own HLE table (nimbus_psp_sys_ext23_hle, registered by the host
// after the 2.0 table) so the bindings of the five earlier PSP games stay exactly as they were (none of them imports these NIDs):
//   sceImposeGetLanguageMode (sys_power.c), the scePower battery and clock queries (sys_power.c),
//   sceDisplayWaitVblank and sceDisplayGetFramePerSec (sys_display.c),
//   sceFontGetNumFontList, sceFontGetFontList, sceFontGetCharGlyphImage_Clip (sys_font17.c),
//   sceNpDrmSetLicenseeKey, sceKernelGetGPI (below).
// No row here returns success without doing the call's work; anything not modelled is a loud stop.
#include "sys_internal.h"
int sys_font23_get_glyph_clip(NimbusPspCtx*); int sys_font23_get_num_list(NimbusPspCtx*); int sys_font23_get_list(NimbusPspCtx*);   /* sys_font17.c */

/* int sceNpDrmSetLicenseeKey(const u8 key[16]), scePspNpDrm_user 0xa1336091. The game hands over the key its protected data files (the optional
 * data install on the memory stick) would be opened with. Nimbus reads the game's data from the disc only and has no protected-file reader:
 * the two calls that would consume the key (sceNpDrmEdataSetupKey 0x08d98894, sceNpDrmEdataGetDataSize 0x219ef5cc) are not bound and stop
 * loudly. So the whole effect of this call is its argument check: 0 for a readable 16-byte key. */
static int npdrm_set_licensee_key(NimbusPspCtx* c) {
  NimbusPspSys* s = sys_of(c);
  if (!sys_ptr(c, SYS_A0(c), 16)) return sys_stop(c, s, 0, "sceNpDrmSetLicenseeKey", "bad key pointer 0x%08x", SYS_A0(c));
  SYS_RET(c, 0);
  return NIMBUS_PSP_RUN;
}

/* u32 sceKernelGetGPI(void), UtilsForUser 0x37fb5c42 (uOFW sysmem exports.exp): the eight GPI switches of a development kit. A retail console
 * has none and reads 0, which is what a game's debug-option check expects. */
static int utils_get_gpi(NimbusPspCtx* c) { SYS_RET(c, 0); return NIMBUS_PSP_RUN; }

static const NimbusPspHleFn k_ext23[] = {   /* sorted by NID */
  { 0x0afd0d8bu, "scePower", "scePowerIsBatteryExist", sys_power_is_battery_exist, 0, 100 },
  { 0x2085d15du, "scePower", "scePowerGetBatteryLifePercent", sys_power_battery_percent, 0, 100 },
  { 0x24fd7bcfu, "sceImpose", "sceImposeGetLanguageMode", sys_impose_get_language, NIMBUS_PSP_HLE_F_TRACE, 200 },
  { 0x27f6e642u, "sceLibFont", "sceFontGetNumFontList", sys_font23_get_num_list, NIMBUS_PSP_HLE_F_TRACE, 500 },
  { 0x34f9c463u, "scePower", "scePowerGetPllClockFrequencyInt", sys_power_get_pll_int, 0, 100 },
  { 0x36cdfadeu, "sceDisplay", "sceDisplayWaitVblank", sys_display_wait_vblank_any, NIMBUS_PSP_HLE_F_BLOCKS, 300 },
  { 0x37fb5c42u, "UtilsForUser", "sceKernelGetGPI", utils_get_gpi, NIMBUS_PSP_HLE_F_TRACE, 100 },
  { 0x87440f5eu, "scePower", "scePowerIsPowerOnline", sys_power_is_online, 0, 100 },
  { 0xa1336091u, "scePspNpDrm_user", "sceNpDrmSetLicenseeKey", npdrm_set_licensee_key, NIMBUS_PSP_HLE_F_TRACE, 200 },
  { 0xbc75d85bu, "sceLibFont", "sceFontGetFontList", sys_font23_get_list, NIMBUS_PSP_HLE_F_TRACE, 1000 },
  { 0xbd681969u, "scePower", "scePowerGetBusClockFrequencyInt", sys_power_get_bus_int, 0, 100 },
  { 0xca1e6945u, "sceLibFont", "sceFontGetCharGlyphImage_Clip", sys_font23_get_glyph_clip, 0, 4000 },
  { 0xd3075926u, "scePower", "scePowerIsLowBattery", sys_power_is_low_battery, 0, 100 },
  { 0xdba6c4c4u, "sceDisplay", "sceDisplayGetFramePerSec", sys_display_get_fps, 0, 100 },
  { 0xfdb5bfe9u, "scePower", "scePowerGetCpuClockFrequencyInt", sys_power_get_cpu_int, 0, 100 },
};
static const NimbusPspHle k_ext23_hle = { NIMBUS_PSP_HLE_ABI, sizeof(NimbusPspHle), k_ext23, (uint32_t)(sizeof k_ext23 / sizeof k_ext23[0]) };
const NimbusPspHle* nimbus_psp_sys_ext23_hle(void) { return &k_ext23_hle; }
```

**Listagem — 10. host-n6/nimbushost_psp_machine.c line 700 — Registro atrás do ID do jogo** (C · 1 linhas)

```c
  if (is_bleach) { m->tables[n] = nimbus_psp_sys_ext23_hle(); m->table_names[n++] = "sys-ext(2.3)"; }   /* 2.3: NIDs only NPHG00087 imports */
```

**Listagem — 11. tools/product/games/SLUS21678/tools/intake.py — Padrão de triagem de disco** (Python 3 · 121 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""intake.py --iso DISC.iso --out DIR   (Nimbus 2.1, SLUS-21678)

Read-only disc intake for Dragon Ball Z: Budokai Tenkaichi 3 (USA). Walks the ISO9660 tree, records every file with
its disc position (LBA) and size, extracts the boot files (SYSTEM.CNF, the boot program, BIN/*, every *.IRX) into DIR,
hashes them, parses each IRX (module name and version from .iopmod, import and export tables) and writes
DIR/INTAKE-FACTS.json and DIR/FILES.tsv. DIR is game data: it must be outside ~/nimbus (refused otherwise).
Large files (AFS, PSS) are hashed in place and not extracted: the host reads them from the disc."""
import argparse, hashlib, json, os, struct, sys

SEC = 2048

def die(m): sys.exit('intake.py: ' + m)

def walk(f, lba, size, path, out):
    f.seek(lba * SEC); d = f.read(size); o = 0
    while o < len(d):
        n = d[o]
        if n == 0:
            o = (o // SEC + 1) * SEC; continue
        e_lba, e_size = struct.unpack_from('<I', d, o + 2)[0], struct.unpack_from('<I', d, o + 10)[0]
        flags, nl = d[o + 25], d[o + 32]; name = d[o + 33:o + 33 + nl]
        o += n
        if name in (b'\0', b'\1'): continue
        nm = name.decode('latin-1')
        if flags & 2: walk(f, e_lba, e_size, path + nm + '/', out)
        else: out.append((path + nm.split(';')[0], e_lba, e_size, nm))

def sha_range(f, lba, size):
    h = hashlib.sha256(); f.seek(lba * SEC); left = size
    while left:
        b = f.read(min(left, 1 << 22))
        if not b: die('short read')
        h.update(b); left -= len(b)
    return h.hexdigest()

def irx_facts(b):
    r = {'size': len(b), 'sha256': hashlib.sha256(b).hexdigest()}
    if b[:4] != b'\x7fELF': r['error'] = 'not ELF'; return r
    e_type = struct.unpack_from('<H', b, 16)[0]; shoff = struct.unpack_from('<I', b, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 0x2E)
    r['e_type'] = '0x%04x' % e_type
    secs = [struct.unpack_from('<10I', b, shoff + shentsize * i) for i in range(shnum)]
    text = None
    for s in secs:
        if s[1] == 0x70000080:   # .iopmod
            p = s[4]; mi = struct.unpack_from('<6I', b, p); ver = struct.unpack_from('<H', b, p + 24)[0]
            nm = b[p + 26:b.index(b'\0', p + 26)].decode('latin-1')
            r.update(module=nm, version='%d.%d' % (ver >> 8, ver & 0xFF), start='0x%x' % mi[1], text_size=mi[3], data_size=mi[4], bss_size=mi[5])
        if s[1] == 1 and (s[2] & 4) and text is None: text = (s[4], s[5])
    imps, exps = [], []
    if text:
        t0, tn = text; i = t0
        while i + 20 <= t0 + tn:
            w0, w1 = struct.unpack_from('<II', b, i)
            if w0 == 0x41E00000 and w1 == 0:
                ver = struct.unpack_from('<I', b, i + 8)[0]; lib = b[i + 12:i + 20].rstrip(b'\0').decode('latin-1'); j = i + 20; ords = []
                while j + 8 <= t0 + tn:
                    a, c = struct.unpack_from('<II', b, j)
                    if a == 0 and c == 0: break
                    if a == 0x03E00008 and (c >> 16) == 0x2400: ords.append(c & 0xFFFF)
                    else: break
                    j += 8
                imps.append({'lib': lib, 'version': '%d.%d' % ((ver >> 8) & 0xFF, ver & 0xFF), 'ordinals': ords}); i = j; continue
            if w0 == 0x41C00000 and w1 == 0:
                ver = struct.unpack_from('<I', b, i + 8)[0]; lib = b[i + 12:i + 20].rstrip(b'\0').decode('latin-1'); j = i + 20; n = 0
                while j + 4 <= t0 + tn and struct.unpack_from('<I', b, j)[0] != 0: n += 1; j += 4
                exps.append({'lib': lib, 'version': '%d.%d' % ((ver >> 8) & 0xFF, ver & 0xFF), 'count': n}); i = j; continue
            i += 4
    r['imports'] = imps; r['exports'] = exps
    return r

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--iso', required=True); ap.add_argument('--out', required=True)
    ap.add_argument('--hash-all', action='store_true', help='also sha256 every file on the disc (slow: reads the whole disc)')
    a = ap.parse_args()
    if os.path.realpath(a.out).startswith(os.path.realpath(os.path.expanduser('~/nimbus')) + os.sep): die('refusing to extract game data under ~/nimbus')
    os.makedirs(a.out, exist_ok=True)
    facts = {'iso': os.path.basename(a.iso), 'iso_size': os.path.getsize(a.iso)}
    h = hashlib.sha256()
    with open(a.iso, 'rb') as f:
        while True:
            b = f.read(1 << 22)
            if not b: break
            h.update(b)
        facts['iso_sha256'] = h.hexdigest()
        f.seek(16 * SEC); pvd = f.read(SEC)
        if pvd[0] != 1 or pvd[1:6] != b'CD001': die('no ISO9660 primary volume descriptor at sector 16')
        facts['pvd'] = {'system_id': pvd[8:40].decode('latin-1').rstrip(), 'volume_id': pvd[40:72].decode('latin-1').rstrip(),
                        'volume_sectors': struct.unpack_from('<I', pvd, 80)[0], 'logical_block': struct.unpack_from('<H', pvd, 128)[0],
                        'volume_set_id': pvd[190:318].decode('latin-1').rstrip(), 'publisher': pvd[318:446].decode('latin-1').rstrip(),
                        'preparer': pvd[446:574].decode('latin-1').rstrip(), 'application': pvd[574:702].decode('latin-1').rstrip(),
                        'created': pvd[813:829].decode('latin-1'), 'root_lba': struct.unpack_from('<I', pvd, 158)[0], 'root_size': struct.unpack_from('<I', pvd, 166)[0]}
        files = []; walk(f, facts['pvd']['root_lba'], facts['pvd']['root_size'], '', files); files.sort(key=lambda x: x[1])
        rows = []; ext = {}
        for path, lba, size, raw in files:
            up = path.upper(); sha = ''
            small = up == 'SYSTEM.CNF' or up.startswith('SLUS_') or up.endswith('.IRX') or up.startswith('BIN/') or up.endswith('.IMG') or size <= (8 << 20)
            if small:
                f.seek(lba * SEC); b = f.read(size); sha = hashlib.sha256(b).hexdigest()
                if up == 'SYSTEM.CNF' or up.startswith('SLUS_') or up.endswith('.IRX') or up.startswith('BIN/') or up.endswith('.IMG'):
                    p = os.path.join(a.out, path); os.makedirs(os.path.dirname(p) or a.out, exist_ok=True); open(p, 'wb').write(b); ext[path] = b
            elif a.hash_all: sha = sha_range(f, lba, size)
            rows.append((path, lba, size, lba * SEC, sha))
        facts['file_count'] = len(rows)
        facts['files'] = [{'path': p, 'lba': l, 'size': s, 'byte_offset': o, 'sha256': x} for p, l, s, o, x in rows]
        with open(os.path.join(a.out, 'FILES.tsv'), 'w') as o:
            o.write('path\tlba\tsize\tbyte_offset\tend_byte\tsha256\n')
            for p, l, s, off, x in rows: o.write('%s\t%d\t%d\t%d\t%d\t%s\n' % (p, l, s, off, off + s, x))
    cnf = ext.get('SYSTEM.CNF', b'').decode('latin-1'); facts['system_cnf'] = cnf
    boot = None
    for ln in cnf.splitlines():
        if ln.upper().replace(' ', '').startswith('BOOT2='): boot = ln.split('\\')[-1].split(';')[0].strip()
    facts['boot_program'] = boot
    facts['irx'] = {p: irx_facts(b) for p, b in sorted(ext.items()) if p.upper().endswith('.IRX')}
    json.dump(facts, open(os.path.join(a.out, 'INTAKE-FACTS.json'), 'w'), indent=1, sort_keys=True)
    print('intake: %s, %d bytes, sha256 %s, volume %s, %d files, boot %s, %d IRX' % (facts['iso'], facts['iso_size'], facts['iso_sha256'], facts['pvd']['volume_id'], len(rows), boot, len(facts['irx'])))

if __name__ == '__main__':
    main()
```

**Listagem — 12. tools/nimbus-lifter-ps2/elfmpg.py — Encontre as cadeias de upload das unidades vetoriais** (Python 3 · 29 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""elfmpg.py ELF OUT.pkl: every VIF1 MPG (micro program upload) block in a PS2 boot ELF, grouped into the chains the game sends together.
OUT.pkl: list of chains; a chain is a list of (elf offset, VU1 load address, pair count, data offset, bytes). Only chains holding an end marker are kept."""
import pickle, struct, sys
import numpy as np
elf, out = sys.argv[1:3]
b = open(elf, 'rb').read(); a = np.frombuffer(b[:len(b) & ~3], dtype='<u4')
blks = []
for i in np.nonzero(((a >> 24) & 0x7F) == 0x4A)[0].tolist():
    w = int(a[i]); ad = w & 0xFFFF; n = (w >> 16) & 0xFF or 256
    if ad >= 0x800 or ad + n > 0x800: continue
    s = i + 1 + ((i + 1) % 2)
    if s + 2 * n > len(a): continue
    blks.append((i * 4, ad, n, s * 4, b[s * 4:s * 4 + 8 * n]))
blks.sort(); chains = []; cur = []
for x in blks:
    if cur and x[0] - (cur[-1][3] + 8 * cur[-1][2]) <= 48: cur.append(x)
    else:
        if cur: chains.append(cur)
        cur = [x]
if cur: chains.append(cur)
def has_end(x): return any(struct.unpack_from('<I', x[4], 8 * q + 4)[0] & 0x40000000 for q in range(x[2]))
real = [c for c in chains if any(has_end(x) for x in c)]
print('MPG headers', len(blks), 'pairs', sum(x[2] for x in blks), '| chains', len(chains), '| chains with an end marker', len(real), 'blocks', sum(len(c) for c in real), 'pairs', sum(x[2] for c in real for x in c))
print("unique blocks", len({(x[1], x[4]) for c in real for x in c}))
print('ELF span of real chains', hex(min(c[0][0] for c in real)), hex(max(c[-1][3] + 8 * c[-1][2] for c in real)) if real else '')
for c in real[:12]: print('chain @', hex(c[0][0]), 'blocks', len(c), 'load', ' '.join('%03x+%d' % (x[1], x[2]) for x in c[:9]))
pickle.dump(real, open(out, 'wb'))
```

**Listagem — 13. tools/nimbus-lifter-ps2/mkstatic_entries.py — Cobertura estática das unidades vetoriais** (Python 3 · 66 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# Static VU1 programs, one per real start address (vu1native.py compiles each line of static_programs.txt as ONE program, the union of
# its starts, so a line must hold a single start or the program only matches when all of the union is in memory):
# for every ELF chain (elfmpg.py) snapshot VU1 micro memory after each block upload, and add that image at the block's own address and
# at every start address seen in a capture that falls inside the block. Reaches that run into words the chain never loaded are dropped.
# usage: mkstatic_entries.py CHAINS.pkl DUMP_DIR CAPTURE_DIR...   (appends to DUMP_DIR/static_programs.txt, writes the images it needs)
#        mkstatic_entries.py --provenance CHAINS.pkl DUMP_DIR CAPTURE_DIR...   (2.2, opt-in, writes nothing: run it BEFORE adding programs; says for every
#        captured program (programs.txt + .imem of each CAPTURE_DIR) whether all its reachable pairs are code of the ELF chains: ELF / partial / none)
import hashlib, os, pickle, sys
here = os.path.dirname(os.path.abspath(__file__)); sys.path[0:0] = [here, os.path.join(here, '..', '..', 'tools', 'nimbus-lifter-ps2')]; sys.setrecursionlimit(20000)   # works from the tools/nimbus-lifter-ps2 folder
import vu1native as V

provenance = '--provenance' in sys.argv[1:]   # 2.2 opt-in report; without the flag nothing below changes
if provenance: sys.argv.remove('--provenance')
chains = pickle.load(open(sys.argv[1], 'rb')); dump = sys.argv[2]; caps = sys.argv[3:]
if provenance:
    import collections
    elf = collections.defaultdict(set)   # VU1 address -> the 8-byte pairs the ELF's chains load there
    for c in chains:
        for off, ad, n, s, b in c:
            for q in range(n): elf[(ad + q) & 0x7FF].add(b[8 * q:8 * q + 8])
    tot, bad = collections.Counter(), 0
    for d in caps:
        p = os.path.join(d, 'programs.txt'); per = collections.Counter()
        for l in open(p) if os.path.isfile(p) else []:
            f = l.split()
            if len(f) != 2: continue
            key, st = f[0], int(f[1], 16); img = open(os.path.join(d, key + '.imem'), 'rb').read()
            pr = V.reachable(img, st); hit = sum(1 for pc in pr if img[8 * pc:8 * pc + 8] in elf[pc])
            cls = 'ELF' if hit == len(pr) else ('none' if hit == 0 else 'partial'); per[cls] += 1; tot[cls] += 1
            if cls != 'ELF': bad += 1; print('%s %s start %03x pairs %d in-ELF %d  %s' % (os.path.basename(os.path.normpath(d)), key, st, len(pr), hit, cls))
        print('%s: %s' % (d, dict(per) if per else 'no programs.txt / no programs'))
    print('captured programs by provenance: %s of %d (%s)' % (dict(tot), sum(tot.values()), 'all code of the ELF chains' if tot and not bad else 'NOT all from the ELF: some code is not in the chains, static entries cover only the ELF part'))
    sys.exit(1 if bad else 0)
seen_starts = set()
for d in caps + [dump]:
    p = os.path.join(d, 'programs.txt')
    for l in open(p) if os.path.isfile(p) else []:
        f = l.split()
        if len(f) == 2: seen_starts.add(int(f[1], 16))
for extra in (os.path.join(dump, 'extra_starts.txt'),):
    if os.path.isfile(extra): seen_starts |= {int(t, 16) for t in open(extra).read().split()}

static = os.path.join(dump, 'static_programs.txt')
have = set(l.strip() for l in open(static)) if os.path.isfile(static) else set()
lines, images, dropped = [], set(), 0
for c in chains:
    img = bytearray(16384); loaded = bytearray(2048)
    for off, ad, n, s, b in c:
        img[8 * ad:8 * ad + 8 * n] = b
        for q in range(n): loaded[(ad + q) & 2047] = 1
        snapshot = bytes(img); key = hashlib.sha256(snapshot).hexdigest()[:16]
        for e in sorted({ad} | {x for x in seen_starts if ad <= x < ad + n}):
            reach = V.reachable(snapshot, e)
            if not all(loaded[pc & 2047] for pc in reach): dropped += 1; continue
            line = '%s %03x' % (key, e)
            if line in have: continue
            have.add(line); lines.append(line)
            if key not in images:
                images.add(key)
                path = os.path.join(dump, key + '.imem')
                if not os.path.isfile(path): open(path, 'wb').write(snapshot)
with open(static, 'a') as f:
    for l in lines: f.write(l + '\n')
print('start addresses seen %d, new static programs %d (images %d), dropped for leaving loaded code %d' % (len(seen_starts), len(lines), len(images), dropped))
```

**Listagem — 14. tools/nimbus-lifter-ps2/core_gate.py — O gate do core** (Python 3 · 100 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""core_gate.py pre LIFTDIR HLE_SRC DETFLAGS | core_gate.py post COMPILED_CORE
Owner 2026-11-08: a PS2 core cannot be compiled unless it follows Infinite World. Run by build_lifted.sh: `pre` before anything compiles, `post` on the linked core (which is deleted on failure)."""
import re, shutil, struct, subprocess, sys
from pathlib import Path

def die(msg): sys.exit('CORE GATE FAILED, core not built: ' + msg)
def tool(name):
    for t in (name + '-20', name):
        if shutil.which(t): return t
    die(name + ' not found')

def elf_blocks(path):
    b = open(path, 'rb').read(); n = len(b) // 4; a = struct.unpack('<%dI' % n, b[:n * 4]); blks = []
    for i, w in enumerate(a):
        if ((w >> 24) & 0x7F) != 0x4A: continue
        ad = w & 0xFFFF; c = (w >> 16) & 0xFF or 256
        if ad >= 0x800 or ad + c > 0x800: continue
        s = i + 1 + ((i + 1) % 2)
        if s + 2 * c > n: continue
        blks.append((i * 4, ad, c, s * 4, b[s * 4:s * 4 + 8 * c]))
    blks.sort(); chains = []; cur = []
    for x in blks:
        if cur and x[0] - (cur[-1][3] + 8 * cur[-1][2]) <= 48: cur.append(x)
        else:
            if cur: chains.append(cur)
            cur = [x]
    if cur: chains.append(cur)
    def end(x): return any(struct.unpack_from('<I', x[4], 8 * q + 4)[0] & 0x40000000 for q in range(x[2]))
    return [x for c in chains if any(end(y) for y in c) for x in c]

def pre(lift, hle, det):
    lift, hle = Path(lift), Path(hle); nat = lift / 'vu1_native.c'
    if not nat.is_file(): die('no generated native VU1 code (vu1_native.c)')
    man = (lift / 'MANIFEST.txt').read_text().split(); files = sorted(f.name for f in lift.glob('vu1n_*.c'))
    if not files or any(f not in man for f in files) or 'vu1_native.c' not in man: die('native VU1 files are not all in the build list')
    if 'vu1_aot.c' in man: die('an interpreter-backed VU1 table is in the build list')
    src = nat.read_text(errors='replace')
    if not re.search(r'k_table = \{ 2,', src): die('VU1 table is not the native type')
    be = lift / 'boot.elf'
    if not be.is_file(): die('lift folder has no boot.elf to check VU1 coverage against')
    def arr(n): return {int(a): [int(x.strip().rstrip('ull'), 16) for x in b.split(',')] for a, b in re.findall(n + r'_(\d+)\[\] = \{ ([^}]*) \}', src)}
    pcs, raw = arr('vnd_pcs'), arr('vnd_raw'); exact = {}; masked = {}
    for k in pcs:
        for pc, w in zip(pcs[k], raw[k]): exact.setdefault(pc, set()).add(w); masked.setdefault(pc, set()).add(w & ~0x7FF)
    blks = elf_blocks(be); miss = 0
    if '"SLES55605"' in (lift / 'dispatch.c').read_text(errors='replace'):
        # 2.2 (owner 2026-11-14, "Skip lifted CPU code", scoped to SLES55605 only): a block whose header address the lifter emitted as a VU0
        # instruction (VU0I(c, word, addr) in the lifted C) is the game's own CPU code that only looks like a VIF1 MPG header, not microcode.
        # The other PS2 games are counted exactly as before (they hold such look-alikes too: IW 64, SDBZ 181, BT3 61 - a later decision).
        vu0 = set()
        for f in lift.glob('tu_*.c'):
            vu0 |= {int(x, 16) for x in re.findall(r'VU0I\(c, 0x[0-9a-f]{8}u, 0x([0-9a-f]{8})u\)', f.read_text(errors='replace'))}
        d = be.read_bytes(); phoff = struct.unpack_from('<I', d, 0x1C)[0]; segs = []
        for i in range(struct.unpack_from('<H', d, 0x2C)[0]):
            t, off, va, pa, fs = struct.unpack_from('<5I', d, phoff + 32 * i)
            if t == 1 and fs: segs.append((off, va, fs))
        def va_of(off): return next((v + off - o for o, v, fs in segs if o <= off < o + fs), None)
        cpu = [x for x in blks if va_of(x[0]) in vu0]
        blks = [x for x in blks if va_of(x[0]) not in vu0]
        print(f'core gate (pre): SLES55605: {len(cpu)} look-alike blocks in lifted CPU code not counted (owner 2026-11-14)')
    for off, ad, n, s, code in blks:
        for q in range(n):
            w = int.from_bytes(code[8 * q:8 * q + 8], 'little')
            if w not in exact.get(ad + q, ()) and (w & ~0x7FF) not in masked.get(ad + q, ()): miss += 1
    if not blks or miss: die(f'VU1 coverage of the ELF is not 100% ({miss} pairs missing in {len(blks)} blocks)')
    flags = open(det).read().split()
    for f in ('-ffp-contract=off',):
        if f not in flags: die('determinism flags lack ' + f)
    t = '\n'.join((hle / f).read_text(errors='replace') for f in ('ps2_gs.c', 'ps2_gsq.c', 'ps2_vu1.c'))
    for n in ('gif_feed', 'ps2_gs_gif_run', 'ps2_gs_path3', 'ps2_gif_path1', 'ps2_gsq_gif'):
        if not re.search(r'\b' + n + r'\s*\(', t): die('raw GIF path is missing ' + n)
    if 'ps2_gif_path1(m, qaddr)' not in (hle / 'ps2_vu1.c').read_text(errors='replace'): die('VU1 XGKICK does not go down the raw GIF path')
    gen = (Path(__file__).parent / 'vu1native.py').read_text(errors='replace')
    if 'set(A) != set(B)' not in gen: die('vu1native.py merge_variants can fold programs with different reaches')
    if 'def full_reach' not in gen or 'extra_starts' not in gen[gen.index('def full_reach'):gen.index('def full_reach') + 400]: die('vu1native.py does not key on dynamic jump starts')
    v = (hle / 'ps2_vu1.c').read_text(errors='replace')
    if not re.search(r'for \(uint32_t k = 0; k < 2048; k\+\+\) \{ uint64_t w; memcpy\(&w, imem\(m\) \+ 8 \* k, 8\); h = ', v): die('VU1 capture does not key on the full VU1 memory image')
    print(f'core gate (pre): pass, {len(files)} native VU1 programs, {len(blks)} ELF blocks 100% covered, raw GIF path present, generator rules hold')

def post(core):
    data = open(core, 'rb').read(); KICK = 'ps2_vu1_kick'
    for s in (b'vu1_run_interp', b'vu1_run_fast', b'vu1_verify_run', b'pre-decoded fast path', b'nimbus_ps2_vu1_interp'):
        if s in data: die('interpreter fallback found in the compiled core: ' + s.decode())
    if data[:2] == b'MZ':
        p = subprocess.run([tool('llvm-objdump'), '-p', core], capture_output=True, text=True).stdout
        if KICK not in p: die('core does not import ' + KICK)
        print('core gate (post): pass, imports', KICK, '(Windows import table)'); return
    und = subprocess.run([tool('llvm-nm'), '-D', '--undefined-only', core], capture_output=True, text=True).stdout
    if not re.search(r'\b' + KICK + r'\b', und): die('core does not import ' + KICK)
    dis = subprocess.run([tool('llvm-objdump'), '-d', '--no-show-raw-insn', core], capture_output=True, text=True).stdout
    calls = len(re.findall(r'\b(?:call[a-z]*|bl?|jmp[a-z]*)\s+[0-9a-fx]+\s+<' + KICK + r'(?:@plt)?[+>]', dis))
    if not calls: die('core imports ' + KICK + ' but never calls it')
    print('core gate (post): pass,', calls, 'call sites to', KICK, ', no interpreter symbols')

if __name__ == '__main__':
    if sys.argv[1] == 'pre': pre(*sys.argv[2:5])
    elif sys.argv[1] == 'post': post(sys.argv[2])
    else: sys.exit('usage: core_gate.py pre LIFTDIR HLE DETFLAGS | post CORE')
```

**Listagem — 15. host-n6/nimbushost-ps2.c lines 220–267 — Leitor de scripts de controle** (C · 48 linhas)

```c
static void pad_apply(Ps2Machine* m, uint16_t buttons, const uint8_t analog[4]) {
  m->pad_buttons[0] = buttons;
  memcpy(m->pad_analog[0], analog, 4);
  ps2_pad_pressure_from_buttons(buttons, m->pad_pressure[0]);
}
static void pad_script_step(Ps2Machine* m, Host* h) {
  /* lines: "<frame> <buttons-hex active-low> [LX LY RX RY]" (analog hex, 80 = centre; omitted = centred); a line applies from its
   * frame on. Button word = Sony paddata order: 0800 START 0100 SELECT 1000 UP 4000 DOWN 8000 LEFT 2000 RIGHT 0040 CROSS 0020 CIRCLE
   * 0080 SQUARE 0010 TRIANGLE 0004 L1 0008 R1 0001 L2 0002 R2 0200 L3 0400 R3 (a pressed bit is 0). Pressure bytes follow the buttons. */
  while (h->pad_script && m->frame >= h->next_pad_frame) {
    if (h->next_pad_frame != UINT64_MAX) {
      pad_apply(m, h->next_pad_buttons, h->next_pad_analog);
      ps2_log(m, "pad script: frame %" PRIu64 " buttons %04x analog lx %02x ly %02x rx %02x ry %02x", m->frame, h->next_pad_buttons,
              h->next_pad_analog[2], h->next_pad_analog[3], h->next_pad_analog[0], h->next_pad_analog[1]);
    }
    char line[160]; unsigned long long fr; unsigned b, lx = 0x80, ly = 0x80, rx = 0x80, ry = 0x80;
    h->next_pad_frame = UINT64_MAX;
    while (fgets(line, sizeof line, h->pad_script)) {
      if (line[0] == '#' || line[0] == '\n') continue;
      int n = sscanf(line, "%llu %x %x %x %x %x", &fr, &b, &lx, &ly, &rx, &ry);
      if (n == 2 || n == 6) {
        h->next_pad_frame = fr; h->next_pad_buttons = (uint16_t)b;
        h->next_pad_analog[0] = (uint8_t)rx; h->next_pad_analog[1] = (uint8_t)ry; h->next_pad_analog[2] = (uint8_t)lx; h->next_pad_analog[3] = (uint8_t)ly;
        break;
      }
      if (n >= 1) fprintf(stderr, "pad script: bad line (want '<frame> <hex>' or '<frame> <hex> LX LY RX RY'): %s", line);
    }
    if (h->next_pad_frame == UINT64_MAX) { fclose(h->pad_script); h->pad_script = NULL; }
  }
}

/* after a state load the script resumes after the lines already applied (frames <= the state's frame) */
static void pad_script_seek(Host* h, uint64_t frame) {
  if (!h->pad_script) return;
  char line[160]; unsigned long long fr; unsigned b, lx = 0x80, ly = 0x80, rx = 0x80, ry = 0x80;
  h->next_pad_frame = UINT64_MAX;
  while (fgets(line, sizeof line, h->pad_script)) {
    if (line[0] == '#' || line[0] == '\n') continue;
    int n = sscanf(line, "%llu %x %x %x %x %x", &fr, &b, &lx, &ly, &rx, &ry);
    if ((n == 2 || n == 6) && fr > frame) {
      h->next_pad_frame = fr; h->next_pad_buttons = (uint16_t)b;
      h->next_pad_analog[0] = (uint8_t)rx; h->next_pad_analog[1] = (uint8_t)ry; h->next_pad_analog[2] = (uint8_t)lx; h->next_pad_analog[3] = (uint8_t)ly;
      return;
    }
    lx = ly = rx = ry = 0x80;
  }
  fclose(h->pad_script); h->pad_script = NULL;
}
```

**Listagem — 16. tools/nimbus-lifter-ps2/fight_gate.py — Prova de luta vinculada a um único core** (Python 3 · 46 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""fight_gate.py record GAME CORE NATIVE_C SAVE_DIR RUN_DIR... [--platform P] | fight_gate.py check GAME CORE [--platform P]     P = linux | windows | android
1.9: each platform core has its own proof file GAME-P.txt (the same evidence rules for every platform; a proof names one exact core). Without --platform the old single file GAME.txt is used.
Owner 2026-11-08: static ELF coverage only sees the blocks in the ELF. A PS2 core is NOT valid until it has booted with a valid save, played real 3D fights,
had every runtime VU1 memory image and dynamic jump start captured and compiled in, and finished full-length fights with zero traps.
Each RUN_DIR holds out.txt, err.txt and frames.txt (the frame count the run was asked for) and fight.ok (written only after a human or agent has looked at a screenshot of a real 3D fight from that run).
record writes ~/nimbus-builds-proof/GAME.txt; check fails unless that proof names this exact core."""
import hashlib, re, sys
from pathlib import Path
PROOF = Path.home() / 'nimbus-builds-proof'
PLATFORMS = ('linux', 'windows', 'android')
# The fight gate table (2.4): each PS2 game with runtime fight proofs and its real save folder (the seed every proof
# boots with; the same names as in the recorded proofs, ~/nimbus-builds-proof/*.txt "save" lines). record refuses another folder for a game listed here.
SAVE_NAMES = {'SLUS21442': 'BASLUS-21442SDBZ', 'SLUS21678': 'BASLUS-21678DBZT3', 'SLES55605': 'BESLES-55605NARUTO5', 'SLPS25499': 'BISLPS-25499-sys'}
platform = None
if '--platform' in sys.argv:
    i = sys.argv.index('--platform'); platform = sys.argv[i + 1] if i + 1 < len(sys.argv) else ''; del sys.argv[i:i + 2]
    if platform not in PLATFORMS: sys.exit('FIGHT GATE FAILED: unknown platform ' + platform)
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
def die(m): sys.exit('FIGHT GATE FAILED: ' + m)
if sys.argv[1] == 'record':
    game, core, nat, save = sys.argv[2:6]; runs = sys.argv[6:]
    if not runs: die('no fight runs given')
    s = Path(save); 
    if s.name == 'seed' or not re.match(r'B[AEI]S', s.name) or not any(s.iterdir()): die('save folder must be the game\'s real save name, got ' + s.name)
    if game in SAVE_NAMES and s.name != SAVE_NAMES[game]: die(f'{game}: the save folder must be {SAVE_NAMES[game]} (the fight gate table), got {s.name}')   # PS2 save folder: B + region (A USA, E Europe, I Japan) + product code (2.2: UN5's is BESLES-55605NARUTO5)
    lines = []
    for r in runs:
        d = Path(r); out = (d / 'out.txt').read_text(errors='replace'); err = (d / 'err.txt').read_text(errors='replace'); want = int((d / 'frames.txt').read_text().strip())
        m = re.findall(r'total traps (\d+); frames (\d+)', out)
        if not m: die(f'{r}: no end-of-run line')
        traps, got = map(int, m[-1])
        if traps or re.search(r'no compiled program|LOUD TRAP', err): die(f'{r}: traps {traps}')
        if got < want or 'HALTED' in out[out.rfind('total traps'):][:120]: die(f'{r}: stopped at frame {got} of {want}')
        if not (d / 'fight.ok').is_file(): die(f'{r}: no fight.ok, nobody has confirmed a real 3D fight in a screenshot')
        lines.append(f'run {d.name} frames {got} traps 0 fight confirmed')
    PROOF.mkdir(exist_ok=True); (PROOF / (f'{game}-{platform}.txt' if platform else f'{game}.txt')).write_text((f'platform {platform}\n' if platform else '') + f'core_sha256 {sha(core)}\nvu1_native_sha256 {sha(nat)}\nsave {s.name}\n' + '\n'.join(lines) + '\n'); print('fight gate: recorded', len(lines), 'runs for', game)
elif sys.argv[1] == 'check':
    game, core = sys.argv[2:4]; p = PROOF / (f'{game}-{platform}.txt' if platform else f'{game}.txt')
    if platform == 'windows' and not p.is_file() and (PROOF / f'{game}.txt').is_file(): p = PROOF / f'{game}.txt'   # the first proof (1.9, Windows core) predates per-platform files; it still has to name this exact core
    if not p.is_file(): die(f'{game}: no fight proof' + (f' for the {platform} core' if platform else '') + ', core has not completed the runtime fights')
    t = p.read_text()
    if f'core_sha256 {sha(core)}' not in t: die(f'{game}: fight proof is for a different core')
    print('fight gate: pass', game)
else: sys.exit(__doc__)
```

---

<!-- Capítulo 4: Acelerando um core elevado -->

*Capítulo 4 · Nimbus Lifter*

# Acelerando um core elevado

Um core elevado que aguenta uma luta está correto, não rápido. Este capítulo mostra como os nossos cores ficaram rápidos sem perder um único bit de exatidão. Meça primeiro, corrija a arquitetura, acrescente caminhos rápidos no Nimbus Lifter, escreva nativos à mão onde o perfil mandar e termine com PGO e BOLT. O fio condutor é o C19B, o core de GameCube que definiu o padrão para os outros 23.

GameCube · C19B · Game Boy Advance · PSP · PlayStation 2 · Números de antes e depois em ports lançados · Inclui código de referência reutilizável

*Seção 01 · Primeiros princípios de engenharia*

## Meça antes de mexer em qualquer coisa

Cada alavanca deste capítulo foi mantida ou descartada com base num número, e esse número tem regras. Cinco coisas são medidas, e cada uma tem uma função.

| Medida | O que ela decide | Como |
|---|---|---|
| **Fps do jogo sem limitador** | Se uma mudança é mantida | Cadência desligada, configurações iguais, A/B contra a build anterior à mudança |
| **Fps estável (cadenciado)** | Se ela entra num lançamento | Pelo launcher real, com limitador; precisa sustentar a taxa original do jogo |
| **Picos e quedas** | Se a sensação está certa | Série de fps por segundo: média, p95, pior segundo completo, pico e o 1% low (1000 / p99 do intervalo entre quadros) |
| **Tempos de quadro** | Se a média está mentindo | p50, p99, máximo e cada quadro acima do orçamento (16.7 ms a 60, 33.3 ms a 30) listado com o seu tempo |
| **Para onde vai o tempo** | O que mudar em seguida — nunca o veredito | GPU por passada e CPU por thread, numa execução de desenvolvimento separada |

> **Regras para um número confiável**
>
> 1. **Só lutas sustentadas.** Nunca menus, logotipos ou demos de exibição. Informe a média de janelas de 300 quadros, nunca um pico.
> 2. **A/B pareado.** Mesmo replay, escala, pacote, clock fixado e o mesmo tamanho real em pixels da swapchain; confira a linha de tamanho do framebuffer do renderizador nas duas execuções.
> 3. **Intercale A B B A**, deixe esfriar entre os braços, mude uma alavanca por vez, nada mais pesado rodando na máquina cronometrada.
> 4. **Fps do jogo, não porcentagens de velocidade.** Compare primeiro instruções por quadro, core simples contra core simples; diferenças de fps ao vivo abaixo de uns 5% não são resultados.
> 5. **O profiling é removido na compilação do que você cronometra.** Em Gundam vs. Gundam, o profiling custou 174 vs 187 fps a 1x.
> 6. **Guarde o último melhor resultado provado.** Uma alavanca que não o supera não é mantida, por mais engenhosa que seja.

```bash
# the guided runner: uncapped, paced and instrumented legs in order, with an A1 B1 B2 A2 array
tools/nimbus-bench/perf_pass/perf_pass.sh run PLAN.json

# the canonical stats (1% low, nearest-rank p95, full-second buckets, over-budget list)
tools/releases/2.4/perf66.py

# Android fight: fps per 300 frames, GPU ms, clocks and temperature
SER=... SCALE=2 PACK=1 tools/android/device_fight.sh TAG GAME PAD STOP_FIELD
```

> **Uma armadilha real: menos instruções, menos fps**
>
> O C19B eliminou 8.7–9.3% das instruções por quadro da thread da CPU em relação ao C18B. Mesmo assim, a sua média de fps numa execução de 30 segundos foi 300.6 contra 326.2, num notebook a 88–97 °C; o seu p95 e o seu pico foram mais altos. Quem definiu a média foi o calor, não o código. É por isso que as regras acima existem.

*Seção 02 · A escada*

## A ordem do trabalho

Arquitetura primeiro, cores finais por último. Os grandes ganhos quase nunca vieram de passadas do compilador: foram uma tempestade de locks, um caminho de texturas, uma máscara de framebuffer, uma passada do renderizador que fazia o trabalho em dobro. O trabalho no compilador vem depois que tudo isso está corrigido, e PGO e BOLT vêm por último porque fixam o código exato com que foram treinados.

*Figura 1 — A escada. Cada degrau preserva os digests de quadro do degrau abaixo dele, ou não é mantido.*

> Rótulos do diagrama: A ESCADA DA VELOCIDADE · CADA DEGRAU PROVADO EXATO ANTES DO PRÓXIMO · 01 · MEDIR · A/B sem limitador · em luta sustentada · 02 · ARQUITETURA · Runtime, renderizador, · locks, caminho enxuto · 03 · CAMINHOS RÁPIDOS · No Nimbus Lifter · e no renderizador · 04 · NATIVOS À MÃO · Só funções quentes, · testadas por diferença · 05 · PGO · Treinado em replays · com digests fixados · 06 · BOLT · Na build PGO, tabelas · de salto verificadas · PGO e BOLT exigem a arquitetura congelada: a cadeia de lançamento só os executa com uma confirmação explícita de arquitetura congelada.

### De onde vieram de fato os grandes ganhos

| Jogo | Alavanca | Antes → depois | Tipo |
|---|---|---|---|
| [PS2] Super DBZ | Uma máscara de framebuffer de 1 bit tratada como ausência de máscara | Luta no RP5 de uns 6 → 60 fps; renderização 167 → 6.38 ms | Renderizador |
| [PS2] Infinite World | Teste de alfa de destino com stencil + blend exato | Passadas de sombra 502 → uns 32 por quadro; notebook 30 → 58 fps a 1x | Renderizador |
| [PS2] Infinite World | Correção do join do worker gráfico (tempestade de locks) | Tempo de console por quadro no RP5 −11 a −21% | Runtime |
| [PS2] Tenkaichi 3 | Caminho enxuto dos dados de quadro | 2,326 → 449 KB por campo; 97.6 → 232.6 fps a 2x | Runtime |
| [PS2] Ultimate Ninja 5 | Cinco alavancas no renderizador e na VU1 | Notebook 63 / 53 / 41 → 130 / 111 / 70 fps a 1x / 2x / 3x | Renderizador + lifter |
| [PSP] Ridge Racer 2 | Uma passada dual-source em vez de duas | Janela de 12 carros no RP5 124.5 → 195 fps | Renderizador |
| [GBA] Supersonic Warriors | Tempo de dispositivo preguiçoso (46k chamadas de avanço por quadro) | Execução do modo história 14.5 → 10.7 s; uns 400 fps com um console | Host |
| [GC] Sagas | GX direto em vez de uma FIFO | O trabalho da FIFO chegava a 14.5% da thread da CPU | Arquitetura |
| Para comparação | PGO + BOLT | Ridge Racer 2: −3.7% / −6.4% de CPU por campo no Linux; Tenkaichi 3 no RP5: nenhum ganho mensurável (limitado pela GPU) | Compilador |

*Seção 03 · GameCube · O padrão*

## O padrão: C19B, degrau por degrau

O C19B é o core de Sagas com o qual todos os outros cores foram comparados. É uma biblioteca nativa x86-64 que o host carrega no lugar da CPU do console: 9,969 funções guest, 155 MB depois do BOLT. Budokai e Budokai 2 usam a mesma receita. Cada degrau abaixo só foi mantido depois que os replays bateram com os hashes de RAM de referência.

| Degrau | O que faz | Medido |
|---|---|---|
| **Primeiro core simples** | Uma função C por função guest, nada mais | 57 fps sem limitador a 1x |
| **Gerador de código** | Registradores do guest em variáveis locais de C, orçamentos de laço, o campo de condição 0 numa variável local própria, escritas agrupadas no gather pipe; 42,089 chamadas tornadas diretas | Cerca de 413% do tempo real |
| **Passadas de cabeçalho** | `fpfast`, `f32bits`, uma guarda de empate de FMA, o contador de ciclos num registrador (`dcreg`), uma guarda inline | `fpfast` sozinho −3.1% de ciclos; todas juntas −8.3% de ciclos, −4.6% de instruções, −38.7% de falhas no cache de instruções; C17: 297 fps a 1x, 165.7 a 5x |
| **Dois nativos escritos à mão** | Funções quentes reescritas, com teste de diferença (Seção 07) | −9.7% de ciclos, −10.5% de instruções |
| **MMIO primeiro** | Registradores de hardware acessados diretamente em vez de pelo caminho de falta, guiado por um perfil de faltas | Budokai: 21,265,451 faltas no boot → 0 |
| **GX direto** | As escritas GX viram registros tipados num anel de 32 MiB; nenhum decodificador de FIFO no renderizador | C18B: 346 fps a 1x, 185 a 5x |
| **Thunks de chamada** | Uma pequena função por chamado; um ponto de chamada encolhe de uns 200 bytes para uns 15 | −3.1 a −5.5% de instruções por quadro |
| **Fastmem nu** | Leituras e escritas do guest sem nenhum desvio por acesso; uma falha gera uma falta e o host a executa no modelo de hardware | Texto do core 164.7 → 103.3 MB (−37.3%); mantido como base mais enxuta, não por fps |
| **Receita de lançamento do C19B** | Clang `-O2`, x86-64-v3, ThinLTO, só PGO de IR com 17 perfis de replay, BOLT a partir de 15 replays amostrados (ext-tsp, cdsort, separação quente/frio, ICF; tabelas de salto: 0 em risco, 0 quebradas) | 301–317 fps a 1x, 172 a 5x (C15B: uns 185 e 98) |

**Por que -O2, e por que só PGO de IR.** Em relação à receita anterior, `-O2` substituiu `-O3`, e perfis só de IR superaram perfis de IR mais perfis sensíveis a contexto antes do BOLT. Todo o treino vem de replays exatos, então nenhum jogador é necessário. A contração de ponto flutuante fica desligada e não há fast-math: a exatidão é o contrato.

**Em tempo de execução.** O host mapeia o código do core em páginas de 2 MiB e fixa a thread da CPU num core rápido do processador, afastando as outras threads. As interrupções só são atendidas nos limites de despacho, e os laços ociosos são pulados por um `idle_pc` por jogo. Em Arrival a 1x, a thread da CPU é a mais ocupada; a 5x, quem impõe o limite é a GPU.

```bash
# the chain stages that produced C19B live in the GameCube front end of the Nimbus Lifter
tools/nimbus-lifter-gc/chain/stage_b.py      # code generator (cg/ passes: regalloc, loopbudget, cr0, gpbatch, callproto ...)
tools/nimbus-lifter-gc/chain/stage_d.py      # header passes (fpfast, fmatie, f32bits, dcreg, inlguard)
tools/nimbus-lifter-gc/chain/stage_cg12.py   # MMIO-first, fed by fm_profile.py from a NIMBUS_FM_DIAG=1 run
tools/nimbus-lifter-gc/chain/stage_f.py      # call thunks
tools/nimbus-lifter-gc/chain/release_game.sh # release recipe: PGO, BOLT, gates
```

*Seção 04 · Game Boy Advance*

## Game Boy Advance

A CPU do GBA é pequena, então o lifter pesou menos que o host e o compositor. A primeira sondagem passava 99.86% do tempo num único switch de despacho, cerca de 235 µs por instrução guest, e um único arquivo em -O0 precisava de 6.9 GB para compilar.

| Alavanca | Onde | Medido |
|---|---|---|
| **Build dividida** | `agb_native_recomp.py --block-size 64`, depois `agb_native_split_tu.py` (32 blocos por unidade) | Build em 53 s com cerca de 200 MB por processo, em vez de um único arquivo de 6.9 GB |
| **Core de lançamento em -O2** | Flags de build | Taiketsu 113 → 131 fps com um console; Supersonic Warriors com digests idênticos e nada mais rápido em x86 |
| **Tempo de dispositivo preguiçoso** | Host: os dispositivos avançam sob demanda em vez de 46k chamadas por quadro | Execução do modo história 14.5 → 10.7 s; execução com cabo link 62 → 43 s; cerca de 400 fps com um console, cerca de 306 no RP5 |
| **Caminhos rápidos no host** | Taiketsu executa 2.74x as instruções por quadro de Supersonic Warriors | ×1.061, depois ×1.077; 153.1 fps numa luta de um jogador |
| **Par em threads** | Dois consoles em duas threads (`NIMBUS_AGB_PAIR_THREADS=0` volta a uma) | 76.8 → 123.9 fps renderizados a 8x; 10 de 10 execuções idênticas, zero relatos de condição de corrida |
| **O compositor resolve uma vez** | Renderizador: resolve a 1x, amostra a Nx | RP5 a 8x: 32 → 109–118 fps; lutas depois de seis passos 47–50 → 133–162 fps |

Todo nível precisa dar os mesmos digests por região de memória (`agb_digest_compare.py`), e as edições compartilhadas são provadas de novo no digest de Supersonic Warriors antes de entrarem.

*Seção 05 · PSP*

## PSP

| Alavanca | Jogo | Medido |
|---|---|---|
| **Pular apresentações repetidas; alinhar cópias de buffer a 4 KiB** | Tag Team | Cerca de +30%; envio 4.4 → 1.6 ms; notebook 6x 145 / 40 (1% low) → 299 / 89–92 fps |
| **PGO do core + configurações do alocador no Android** | Tag Team | RP5 337 → 494 campos/s (+46%), sobretudo pelo alocador; só o PGO 1.5–6% |
| **Cache de registradores e movimentos vetoriais inline** | Todos os jogos de PSP (padrão em `tools/nimbus-lifter-psp`; `--no-reg-cache`, `--no-vfpu-inline` os desligam) | Feitos para os mais de 10,500 pontos de chamada de auxiliares no código elevado; nenhum número de fps isolado foi registrado |
| **Uma passada dual-source** | Ridge Racer 2 | RP5 124.5 → 195 fps; janela mais fraca 38–42 → 147; digest final inalterado |
| **Captura e profiling removidos na compilação** | Gundam vs. Gundam | 174 → 187 fps a 1x, 182 → 191 a 4x |
| **PGO + BOLT** | Ridge Racer 2 | CPU por campo −3.7% / −6.4% no Linux, −2.5% / −3.0% no Windows (só PGO), −1.6% / −0.8% em arm64 |

*Seção 06 · PlayStation 2*

## PlayStation 2

No PS2, as unidades vetoriais e o caminho gráfico dominam. O front end de PS2 do Nimbus Lifter obriga toda opção ativável a provar que, quando ausente, a saída fica inalterada byte a byte.

| Alavanca | Jogo | Medido |
|---|---|---|
| **Simplificações em tempo de elevação** — macro da VU0 e operações MMI inline, FlushCache inline, syscalls da lista permitida sem rótulos de retomada | Infinite World | 81.45 → 62.35 ms por quadro de luta, digests idênticos |
| **Gerador nativo da VU1** — `vu1native.py`, flags SIMD sem desvios | Infinite World | Worker 5,619 → 1,087 ms por 300 quadros; do boot à luta 424 → 129 s |
| **Nativos escritos à mão da VU0** — `lift.py --hand` | Tenkaichi 3 | 28 rotinas 4.00% → 1.00% das amostras; thread do EE −18%; transformação no RP5 87.79 → 22.89 ns |
| **Forma rápida da VU1** — `vu1native.py --fast` com `vu1_fast.h` | Tenkaichi 3 | Thread da VU1 27.5% → 11.7% de um core do processador; RP5 por execução 964 → 391 ns |
| **Pulo de espera ativa** — `lift.py --spin-skip HEAD:BRANCH` | Yu Yu Hakusho | Tempo real do caminho até a luta 223 → 101 s; série de digests 130 / 130 iguais |
| **PGO + BOLT** | Tenkaichi 3 no RP5 | 4.695 / 4.654 → 4.613 (PGO) → 4.645 / 4.667 ms (BOLT): nenhum ganho mensurável, o dispositivo é limitado pela GPU |

> **Como as alavancas do PS2 são provadas**
>
> `vu1diff.sh` confere a VU1 nativa contra o modelo exato (6,000 de 6,000 execuções de Infinite World idênticas). `vu1same.sh` compara bit a bit: todo o estado da VU1, toda a memória de dados, cada kick e cada trap (forma rápida de Tenkaichi 3: 3,000 e 9,282 execuções, 0 diferem). O fuzzing roda também em arm64, e o fluxo de pacotes do GS de uma luta inteira é comparado por hash. O gate do core e o gate da luta do capítulo 3 continuam valendo para todo core mais rápido.

*Seção 07 · Nativos escritos à mão*

## Nativos escritos à mão, com exatidão provada

Um nativo escrito à mão é um substituto, escrito por uma pessoa, para uma única função elevada quente. Ele só vale a pena onde o perfil diz que está o tempo: em Tenkaichi 3, o código elevado era 7.83% do tempo de CPU, e o melhor que um substituto conseguiria alcançar era 1.87%.

**Exato numa região declarada, recusando fora dela.** Um nativo vinculado com `lift.py --hand` retorna 1 quando executou e 0 quando recusou; com 0, roda a função elevada gêmea. Assim, um nativo pode cobrir só o caso comum e mesmo assim nunca errar.

**O teste de diferença.** `hy_diff` roda o nativo e o código elevado lado a lado e compara bit a bit todos os 1,312 bytes de contexto e cada página de memória tocada, com as páginas não tocadas tornadas inacessíveis. As reescritas de GameCube rodam 2,000 casos com duas sementes; `f32bits` foi testado em todas as 232 entradas.

**Prove que o teste pode falhar.** `hy_diff_proof.sh` compila variantes propositalmente erradas de um nativo e confere se o teste de diferença as pega. Um teste que nunca falhou não prova nada.

**Prove que é opcional.** `hy_regress.sh` eleva de novo os jogos lançados e compara os hashes do código-fonte deles, de modo que acrescentar um nativo a um jogo comprovadamente não muda a saída de nenhum outro jogo.

*Seção 08 · Últimos degraus*

## PGO e BOLT, por último

O PGO ensina ao compilador quais caminhos são quentes; o BOLT reorganiza o binário pronto segundo o uso medido. Os dois ficam presos ao código exato com que foram treinados, por isso vêm depois que todo o resto está congelado.

**PGO com digests fixados.** ```bash
pgo_core.sh train SPLITDIR WORKDIR HOST ISO EXE TOOLS   # -> core.profdata + PGO.txt
pgo_core.sh build SPLITDIR core.profdata OUTDIR -O2
```

Cada execução de treino precisa reproduzir o digest esperado, ou o treino para. A build apaga o core se o compilador acusar um perfil desatualizado, uma divergência de hash ou uma mudança no fluxo de controle.

**BOLT com tabelas de salto verificadas.** ```bash
perf record -e cycles:u -c 2000000 -j any,u -t PID
perf2bolt -p perf-N.data -o perf-N.fdata --lite --strict=0 CORE; merge-fdata ...
jt_boundary.py CORE skip-jt.txt
llvm-bolt CORE -o GAME.so -data=perf.fdata -reorder-blocks=ext-tsp \
  -reorder-functions=cdsort -split-functions -split-all-cold -split-eh -icf=1 -skip-funcs=...
jt_boundary.py GAME.so --all   # exit 3 = a broken table: the output is refused
```

> **Como provar que um core final está mesmo otimizado**
>
> `core_opt.py check GAME PLATFORM CORE` lê o BOLT no próprio core (a sua seção de texto original sobrevive ao strip) e o PGO num registro escrito em tempo de build que liga este core exato ao perfil que o gerou. Cores PE do Windows recebem só PGO. Em ARM, `arm_check.py` confere saltos computados, stubs de desvio longo e as regras do carregador depois do BOLT.

| Jogo | Etapa | Medido |
|---|---|---|
| Sagas (GC) | Só BOLT | −5% de ciclos na thread da CPU; −7% com páginas de código de 2 MiB |
| Sagas (GC) | PGO + BOLT (C17 vs C16) | Instruções −9.2% / −9.8%; fps no notebook dentro do ruído; replay em ARM +5.5% no RG Slide, +6.5% no RP5 |
| Ridge Racer 2 (PSP) | PGO com 42 execuções | −3.7% / −6.4% de CPU por campo (Linux); BOLT 1.2% mais lento que só PGO no Slide |
| Tenkaichi 3 (PS2) | PGO + BOLT no RP5 | Nenhum ganho mensurável: o core leva cerca de 4.7 de 33 ms |

Um resultado neutro ainda é aproveitado: nos portáteis, o mesmo quadro com menos CPU significa menos calor e menos bateria, então a eficiência é mantida mesmo quando o fps tem limitador.

*Seção 09 · Manual de sobrevivência*

## Armadilhas que custaram horas de verdade

- **1. Cores finais antes de a arquitetura estar definida** *(PS2 · Tenkaichi 3)* Cores com PGO e BOLT foram assinados e só depois se descobriu que não tinham os hooks de visão por jogador. As duas passadas, uma candidata e horas de testes foram jogadas fora. PGO e BOLT agora exigem uma confirmação explícita de arquitetura congelada.

- **2. Uma tabela de salto do BOLT apontando para preenchimento** *(GC · Sagas)* O BOLT leu uma entrada que apontava para o fragmento frio adjacente de uma função como “fim da função” e a deixou apontando para o preenchimento; o core travava por volta do campo 6,040. `jt_boundary.py` agora pula essas funções e recusa uma saída quebrada.

- **3. O BOLT quebrou um salto computado em ARM** *(PSP · Ridge Racer 2)* A primeira saída do BOLT para arm64 moveu uma função com salto computado. `arm_check.py` pegou o problema; um core posterior passou em 88 de 88 execuções do gate.

- **4. PGO treinado numa única cena** *(PSP · Gundam vs. Gundam)* Só 3.2% das funções receberam perfil. Treinado de novo numa luta de 18,400 campos desde o boot: 6.1%.

- **5. Um glob perdeu nove de dez gravações** *(GC · treino do BOLT)* Builds antigas mudaram de lugar e o conjunto de treino encolheu em silêncio. Um manifesto explícito de gravações agora interrompe a execução se faltar alguma.

- **6. Dezesseis horas de A/B em vez de ler o código** *(PS2 · Tenkaichi 3)* Ler o caminho do renderizador revelou o caminho enxuto que levou o 2x de 97.6 para 232.6 fps. Primeiro o perfil, depois a escolha do que reescrever.

- **7. Fps tirado de menus e de janelas de tamanhos diferentes** *(Windows · 2.x)* Um número alto veio de trechos de logotipo e de menu com outro tamanho de janela. Só lutas sustentadas, e confira a linha de tamanho do framebuffer.

- **8. Rótulos ressegmentaram o timing da VU** *(PS2 · frente da VU)* Rótulos de entrada acrescentados a um programa já provado fizeram 5,346 de 42,671 execuções divergirem do modelo exato. Daí o `vu1native.py --baseline`.

- **9. Certo em x86, errado em ARM** *(PS2 · Tenkaichi 3)* Uma máscara de lanes na forma rápida da VU1 perdia o bit S persistente só em NEON. O fuzzing no RP5 encontrou o problema. Rode todo teste de diferença também em arm64.

- **10. A primeira passada do contador de ciclos não era exata** *(GC · Sagas)* Saídas por fall-through perdiam cobranças de ciclos e 12 palavras de RAM divergiam. Sincronize no fim de cada corpo, e use também um verificador estático.

- **11. Um worker de áudio brigou com o pulo de ociosidade** *(GC · Sagas)* Um prazo de mixagem de 4 ms em tempo do guest encontrou um pulo de ociosidade que cobre o tempo do guest de uma só vez: 41,622 esperas e −9.3% de fps. O worker fica desligado.

- **12. Um core com PGO de uma elevação mais antiga** *(PSP · Tag Team)* Ele travava no menu Customize. Uma única elevação canônica por lançamento, e a build recusa um perfil desatualizado.

- **13. Taxa de apresentação de pico confundida com ganho** *(PS2 · 1.8)* Um shader enxuto mostrou 79.8 / 119.7 fps no pico, enquanto as médias da execução inteira foram de 60.2 → 57.1. Quem decide são as médias de janelas sustentadas.

- **14. “Sem pacote” ainda rodava com o pacote** *(Executor do Android)* As configurações religavam um pacote vinculado, então os braços do A/B diferiam. O executor agora grava explicitamente a opção de pacote desligado.

*Seção 10 · Traga o seu próprio lifter*

## O que você pode copiar agora mesmo

Nenhuma das proteções deste capítulo se importa com qual lifter gerou o C. Coloque-as em volta de qualquer core que compile a partir de C, e o trabalho habitual de velocidade deixa de quebrar jogos.

**O ciclo de lutas A B B A.** Sem limitador, pareado, intercalado e com pausas para esfriar, numa luta sustentada, com as estatísticas do `perf66.py`, da sua `timing_stats` (impressa na Seção 11).

**Nativo ou recusa.** O contrato de retornar 1 ou 0 para nativos escritos à mão, o teste de diferença lado a lado e a prova por mutantes de que o teste pode falhar.

**PGO fixado por digest.** `pgo_core.sh`: execuções de treino que precisam reproduzir os seus digests, e uma build que recusa um perfil desatualizado.

**BOLT em que você pode confiar.** `jt_boundary.py` antes e depois do BOLT, `arm_check.py` em ARM e `core_opt.py` para provar que um core final é o que diz ser.

*Seção 11 · Código completo e reutilizável do kit de ferramentas Nimbus*

## Código de referência reutilizável (linha a linha)

Cada listagem é um arquivo completo do Nimbus tal como os ports lançados o usam, exceto o trecho de `perf66.py`, que é a sua função `timing_stats` inteira. Comentários que citavam frentes internas, revisores ou máquinas foram encurtados; nenhuma linha de código foi alterada. Os caminhos são relativos à pasta da ferramenta ou à árvore de código-fonte.

**Listagem — 1. tools/releases/2.4/perf66.py lines 150–177 — timing_stats** (Python 3 · 26 linhas)

```python
def timing_stats(ms, target):
    """Recompute the pass summary from unrounded, successive game-picture intervals."""
    n = len(ms)
    ordered = sorted(ms)
    duration = math.fsum(ms) / 1000
    # Full seconds only; count each frame at its interval's endpoint, in (start, end].
    seconds = [0] * int(duration)
    elapsed = 0.0
    budget = 1000 / target
    over = []
    for interval in ms:
        if interval > budget:
            over.append((elapsed / 1000, interval))
        elapsed += interval
        bucket = max(0, math.ceil(elapsed / 1000 - 1e-10) - 1)
        if bucket < len(seconds):
            seconds[bucket] += 1
    p99 = ordered[min(n - 1, n * 99 // 100)]  # same reciprocal-p99 low as make_race_proof.py
    fps_sorted = sorted(seconds)
    return dict(frames=n, duration_s=duration, fps_avg=n / duration,
                fps_1pct_low=1000 / p99, fps_by_second=seconds,
                fps_mean_second=(sum(seconds) / len(seconds) if seconds else 0),
                fps_p95=(fps_sorted[(len(fps_sorted) * 95 + 99) // 100 - 1] if seconds else 0),  # nearest rank
                fps_min_second=min(seconds, default=0), fps_peak=max(seconds, default=0),
                frame_ms_p50=median(ordered), frame_ms_p99=p99, frame_ms_max=ordered[-1],
                over_budget_frames=len(over)), over
```

**Listagem — 2. tools/nimbus-bench/unc_fps.py — Fps sem limitador a partir do log do host** (Python 3 · 26 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""unc_fps.py LOG [SECONDS]: game FPS and speed from a host log after a state load (uncapped.sh).
The PE token advances once per game frame, so tokens per wall second = game frames shown per second; speed% alone
is not comparable across emulators (an emulator may let emulated time run while it waits on its GPU thread, so its game
renders fewer frames per emulated second at high resolutions).
Prints "FPS SPEED P95 PEAK": the window's mean game fps and speed %, then the 95th percentile (nearest rank) and the
highest of its per-second game fps (one per host status line; owner 2026-10-26: every benchmark records the 95%
figure and the absolute peak with the mean)."""
import re, sys
w = float(sys.argv[2]) if len(sys.argv) > 2 else 30
on, rows = False, []
for l in open(sys.argv[1], errors='replace'):
    if l.startswith('[state] loaded'):
        on = True
    m = re.match(r'\[host\] t=([\d.]+)s emu=([\d.]+)s.* token=([0-9a-f]+)', l)
    if on and m:
        rows.append((float(m[1]), float(m[2]), int(m[3], 16)))
if len(rows) < 5:
    print('? ? ? ?'); sys.exit()
b = rows[0][0]; win = [x for x in rows if b + 3 <= x[0] <= b + 3 + w]
toks = sum((q[2] - p[2]) % 65536 for p, q in zip(win, win[1:]))
dt, de = win[-1][0] - win[0][0], win[-1][1] - win[0][1]
per_s = sorted(((q[2] - p[2]) % 65536) / (q[0] - p[0]) for p, q in zip(win, win[1:]) if q[0] > p[0])
p95 = per_s[min(len(per_s) - 1, max(0, -(-95 * len(per_s) // 100) - 1))] if per_s else 0.0
print(f'{toks / dt:.0f} {100 * de / dt:.0f} {p95:.0f} {per_s[-1] if per_s else 0:.0f}')
```

**Listagem — 3. tools/nimbus-lifter-gba/agb_native_split_tu.py — Divida o core em unidades** (Python 3 · 55 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Split a generated native game module (agb_native_recomp.py --block-size N) into many translation units.

The generated file is one C file: a preamble (includes + static inline helpers), one static block function per
dispatch block, the block table, the outer dispatcher, and the program descriptor. One 60 MB translation unit is
slow to optimise; the block functions are independent, so they compile in parallel once they live in separate files.

Output: DIR/preamble.inc, DIR/blocks_<k>.c (block functions with external linkage), DIR/dispatch.c (prototypes,
table, dispatcher, descriptor), DIR/MANIFEST.txt (one C file per line, build order irrelevant). The semantics of
the generated code are unchanged; only linkage and file boundaries move. Qualification is unaffected (still none).

usage: agb_native_split_tu.py GENERATED.c OUTDIR [--blocks-per-tu N]
"""
import argparse, hashlib, os, pathlib, re, sys

BLOCK_RE = re.compile(r'^static NimbusAgbExit (\w+_block_\d+)\(')
TABLE_RE = re.compile(r'^typedef NimbusAgbExit \(\*NativeBlockDispatch\)')

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('generated'); p.add_argument('outdir'); p.add_argument('--blocks-per-tu', type=int, default=32)
    a = p.parse_args()
    if a.blocks_per_tu < 1: p.error('--blocks-per-tu must be >= 1')
    text = pathlib.Path(a.generated).read_text()
    lines = text.split('\n')
    starts = [i for i, l in enumerate(lines) if BLOCK_RE.match(l)]
    table = next((i for i, l in enumerate(lines) if TABLE_RE.match(l)), None)
    if not starts or table is None or table < starts[-1]:
        sys.exit('not a block-split generated module (no block functions / block table); regenerate with --block-size')
    preamble = lines[:starts[0]]
    names = [BLOCK_RE.match(lines[i]).group(1) for i in starts]
    bounds = starts + [table]
    out = pathlib.Path(a.outdir); out.mkdir(parents=True, exist_ok=True)
    for old in out.glob('blocks_*.c'): old.unlink()
    (out / 'preamble.inc').write_text('\n'.join(preamble) + '\n')
    files = []
    for k in range(0, len(starts), a.blocks_per_tu):
        chunk = range(k, min(k + a.blocks_per_tu, len(starts)))
        body = ['#include "preamble.inc"']
        for j in chunk:
            fn = lines[bounds[j]:bounds[j + 1]]
            fn[0] = fn[0][len('static '):]  # external linkage so dispatch.c can reference it
            body.extend(fn)
        name = f'blocks_{k // a.blocks_per_tu:03d}.c'
        (out / name).write_text('\n'.join(body) + '\n'); files.append(name)
    dispatch = ['#include "preamble.inc"'] + [f'NimbusAgbExit {n}(NimbusAgbCpu*,const NimbusAgbCpuHost*,uint64_t*);' for n in names] + lines[table:]
    (out / 'dispatch.c').write_text('\n'.join(dispatch)); files.append('dispatch.c')
    (out / 'MANIFEST.txt').write_text('\n'.join(files) + '\n')
    digest = hashlib.sha256(text.encode()).hexdigest()
    (out / 'SOURCE.sha256').write_text(f'{digest}  {os.path.basename(a.generated)}\n')
    print(f'{len(starts)} block functions -> {len(files) - 1} block TUs + dispatch.c in {out} (source sha256 {digest[:16]})')

if __name__ == '__main__':
    main()
```

**Listagem — 4. games/SLUS21678/natives/vu1/vu1_fast.h — Auxiliares da forma rápida da VU1** (C · 122 linhas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// vu1_fast.h (Nimbus 2.1): helpers for the Budokai Tenkaichi 3 (SLUS-21678) VU1 programs that tools/nimbus-lifter-ps2/vu1native.py
// generates with its BT3-only opt-in `--fast DIR`. The generated vu1_native_common.h includes it after ps2_vu1_native.h; no other game's
// programs ever include it, so Infinite World and Super DBZ are untouched. Every helper has the same result bit for bit as the reference
// helper it replaces (ps2_vu1_native.h) on every input the VU1 can see, floats are PS2 bit patterns, there is no FMA and no host-specific
// float op: only the vector extensions the reference already uses plus the one SSE2 / NEON conversion each platform has. What differs from
// the reference is when work is done, never what is stored:
//
// 1. Lazy MAC / STATUS. The reference computes nmac = vn_mac(result, raw, dest) and nst = vn_status_of(nmac, nst) at every FMAC-class op.
//    None of the nine BT3 programs reads MAC or STATUS (no FMEQ / FMAND / FMOR / FSEQ / FSSET / FSAND / FSOR; the generator checks that
//    and refuses the lazy form otherwise), so the two registers matter only as the state the run leaves behind, and at every exit
//    (promote(all) + VN_EXIT) that state is
//        mac    = vn_mac of the LAST FMAC-class op the run executed, or the entry value when none ran
//        status = (entry & 0xFF0) | st(last) | (OR over every executed op of st(op)) << 6, or the entry value when none ran
//    (vn_status_of: low four bits replaced by this op's st, bits 6..9 are the sticky copy and only ever gain bits, bits 4, 5, 10, 11 are
//    never touched by an FMAC op; st(m) has one bit per MAC nibble that is non-zero: Z, S, U, O; vn_mac never sets U).
//    So only the last op's result and dest are kept (free: a register rename) and the sticky OR is kept as per-lane accumulators.
//    Two forms, picked per run by the wrapper from the entry STATUS:
//      F  tracks Z (result is +-0), S (sign bit of the result) and O (raw result is Inf / NaN), each over the op's dest lanes: exact for any entry STATUS.
//      O  tracks O only: exact when the entry STATUS already has the sticky Z and S bits (STATUS & 0xC0 == 0xC0), because OR-ing a bit that is
//         already set changes nothing. In a real run that is every run after the first FMAC op of the process.
//    O additionally skips the O bit of an op whose result feeds the next pair's accumulate op on the same four lanes (see VL_OP_L).
//    Trap exits (a loud trap: the machine stops) store the latest rather than the last promoted flags; no run of the game traps.
// 2. Vector forms of FTOI / ITOF / CLIPW (the reference converts lane by lane through a stack array: a store-forwarding stall each).
// 3. Range compare for the dispatcher (vl_covered): the reference counts matching pairs one by one with no early exit.
#pragma once
#include "ps2_vu1_native.h"
#include <string.h>

/* ---------------------------------------------------------------- lazy MAC / STATUS */
VN_INL v4u vl_dm(unsigned dest) { v4u m = { dest & 8 ? ~0u : 0u, dest & 4 ? ~0u : 0u, dest & 2 ? ~0u : 0u, dest & 1 ? ~0u : 0u }; return m; }   /* dest bit 8 = lane 0 (x) */
#define VL_DECL() v4f lmu_ = { 0.0f, 0.0f, 0.0f, 0.0f }, lmr_ = { 0.0f, 0.0f, 0.0f, 0.0f }; uint32_t ldm_ = 0, lhave_ = 0; \
  v4u lz_ = { 0, 0, 0, 0 }, ls_ = { 0, 0, 0, 0 }, lo_ = { 0, 0, 0, 0 }
/* the last op: result (for Z / S), raw result (for O), dest */
#define VL_LAST(UT, UR, DEST) lmu_ = (UT); lmr_ = (UR); ldm_ = (DEST); lhave_ = 1
/* F: every op contributes Z, S, O */
#define VL_OP_F(UT, UR, DEST) do { v4f ut_ = (UT), ur_ = (UR); v4u dm_ = vl_dm(DEST); VL_LAST(ut_, ur_, DEST); \
  lz_ |= (v4u)(((v4u)ut_ & 0x7FFFFFFFu) == 0u) & dm_; ls_ |= (v4u)ut_ & dm_; lo_ |= (v4u)(((v4u)ur_ & 0x7F800000u) == 0x7F800000u) & dm_; } while (0)
/* O: every op contributes O only (Z and S are already sticky in the entry STATUS) */
#define VL_OP_O(UT, UR, DEST) do { v4f ut_ = (UT), ur_ = (UR); v4u dm_ = vl_dm(DEST); VL_LAST(ut_, ur_, DEST); \
  lo_ |= (v4u)(((v4u)ur_ & 0x7F800000u) == 0x7F800000u) & dm_; } while (0)
/* L: the op contributes no O of its own. Used only for an op that writes ACC on all four lanes and is followed, in the next pair, by an op that reads ACC
 * and writes all four lanes (madda / madd / msuba / msub families): lane k of that op's result is acc[k] +- x[k] * y[k] (or the same sum with the product
 * folded), and a sum or difference with an Inf or NaN operand is Inf or NaN whatever the other operand is (Inf + finite = Inf, Inf + Inf = Inf, Inf - Inf = NaN,
 * NaN stays NaN), so an Inf / NaN lane in this op's result is an Inf / NaN lane in the next op's result, which sets the same O bit. With VN_SATURATE = 1 the
 * stored ACC would be folded to Fmax and the argument would fail, so there the op tracks O like any other. */
#if VN_SATURATE
#define VL_OP_L VL_OP_O
#else
#define VL_OP_L(UT, UR, DEST) do { VL_LAST(UT, UR, DEST); } while (0)
#endif
VN_INL uint32_t vl_mac(v4f mu, v4f mr, uint32_t dm, uint32_t have, uint32_t mac_in) { return have ? vn_mac(mu, mr, dm) : mac_in; }
VN_INL uint32_t vl_st(uint32_t m) { return (m & 0x000Fu ? 1u : 0u) | (m & 0x00F0u ? 2u : 0u) | (m & 0x0F00u ? 4u : 0u) | (m & 0xF000u ? 8u : 0u); }   /* the st of vn_status_of */
VN_INL uint32_t vl_status_f(uint32_t mac_last, uint32_t have, v4u z, v4u s, v4u o, uint32_t status_in) {
  /* VN_MASK4 needs lanes that are all ones or all zeros (arm64: it adds the bits 1, 2, 4, 8 of the lanes; x86 movmskps takes the sign bits): z and o are such masks, s holds raw result words
   * ORed together, so make its sign bits a mask first (found by the arm64 run of the harness: the S sticky bit was lost there) */
  uint32_t st_all = (VN_MASK4(z) ? 1u : 0u) | (VN_MASK4((v4u)((v4i)s < 0)) ? 2u : 0u) | (VN_MASK4(o) ? 8u : 0u);
  return have ? ((status_in & 0xFF0u) | vl_st(mac_last) | (st_all << 6)) : status_in;
}
VN_INL uint32_t vl_status_o(uint32_t mac_last, uint32_t have, v4u o, uint32_t status_in) {
  uint32_t st_all = VN_MASK4(o) ? 8u : 0u;   /* Z and S sticky bits are in status_in already */
  return have ? ((status_in & 0xFF0u) | vl_st(mac_last) | (st_all << 6)) : status_in;
}
#define VL_FINISH_F() { uint32_t ml_ = vl_mac(lmu_, lmr_, ldm_, lhave_, mac); v->r.mac = ml_; v->r.status = vl_status_f(ml_, lhave_, lz_, ls_, lo_, status); }
#define VL_FINISH_O() { uint32_t ml_ = vl_mac(lmu_, lmr_, ldm_, lhave_, mac); v->r.mac = ml_; v->r.status = vl_status_o(ml_, lhave_, lo_, status); }
#define VL_STICKY_OK(V) (((V)->r.status & 0xC0u) == 0xC0u)

/* ---------------------------------------------------------------- vector FTOI / ITOF / CLIPW */
#if defined(__SSE2__)
#include <emmintrin.h>
VN_INL v4i vl_cvtt(v4f x) { return (v4i)_mm_cvttps_epi32((__m128)x); }          /* truncate; out of range or NaN: 0x80000000 */
#elif defined(__aarch64__)
#include <arm_neon.h>
VN_INL v4i vl_cvtt(v4f x) { return (v4i)vcvtq_s32_f32((float32x4_t)x); }        /* truncate, saturating, NaN: 0 */
#else
VN_INL v4i vl_cvtt(v4f x) { v4i r; for (int k = 0; k < 4; k++) r[k] = (int32_t)x[k]; return r; }
#endif
/* vn_ftoi: x = src * sc; per lane: x >= 2^31 -> 0x7FFFFFFF, x <= -2^31 -> 0x80000000, otherwise the platform's scalar (int32_t)x (x86 cvttss2si, arm64 fcvtzs: the
 * same instruction family as the vector conversion, so NaN and the saturation of the platform agree lane by lane). 2147483647.0f is 2^31 as a float.
 * NaN note: the reference writes that last conversion as a C cast, whose value for a NaN lane is poison to the compiler, so what the reference's optimised code does with
 * a NaN FTOI input depends on the optimisation of the surrounding program (found by fuzzing: one case differed between the reference and its own literal twin, in a mode that
 * is not the VU1 thread's). This version always gives the hardware conversion (x86 0x80000000, arm64 0). No real program feeds a NaN to FTOI: a NaN needs an
 * Inf operand, or an integer bit pattern read as a float, and the BT3 programs do neither. */
#ifdef VL_NAN_CHECK   /* test builds only (tests/vu1bench.c): count FTOI inputs that are NaN, the one place where the reference's own result depends on the compiler (see the NaN note below) */
extern long vl_nan_ftoi;
#define VL_NAN_NOTE(X) do { v4i nn_ = (v4i)((X) != (X)); if (nn_[0] | nn_[1] | nn_[2] | nn_[3]) vl_nan_ftoi++; } while (0)
#else
#define VL_NAN_NOTE(X) do { } while (0)
#endif
VN_INL v4f vl_ftoi(v4f src, float sc) {
  v4f x = src * sc; VL_NAN_NOTE(x); v4i r = vl_cvtt(x); v4i big = (v4i)(x >= 2147483648.0f);
  r = (big & 0x7FFFFFFF) | (~big & r);
  return (v4f)r;
}
/* vn_itof: per lane (float)(int32_t) * sc; the vector conversion rounds in the current FP mode exactly like the scalar one */
VN_INL v4f vl_itof(v4f src, float sc) { v4i s = (v4i)src; v4f c = __builtin_convertvector(s, v4f); return c * sc; }
/* vn_clipw: the six clip bits (x > |w|, x < -|w|, y > |w|, y < -|w|, z > |w|, z < -|w|), bit 0 first; compares are ordered (NaN: false) like the scalar ones */
VN_INL uint32_t vl_clipw(v4f fs, float w) {
  v4f wv = vn_splat(fabsf(w)); v4f nw = -wv;
  v4i gt = (v4i)(fs > wv), lt = (v4i)(fs < nw);
  v4i lo = __builtin_shufflevector(gt, lt, 0, 4, 1, 5), hi = __builtin_shufflevector(gt, lt, 2, 6, 3, 7);
  return VN_MASK4(lo) | ((VN_MASK4(hi) & 3u) << 4);
}

/* ---------------------------------------------------------------- dispatcher: is the compiled program still in micro memory? */
/* A program is a list of ranges of consecutive pairs (words equal to the compiled ones) and a short list of single pairs compared under a mask (runtime
 * patched branch immediates; none in the BT3 programs). Same truth value as the reference's vn_coverage(...) == n, with an early exit. */
typedef struct VnRange { uint32_t pc, len; const uint64_t* raw; } VnRange;
typedef struct VnMasked { uint32_t pc; uint64_t raw, msk; } VnMasked;
VN_INL int vl_covered(const uint8_t* I, const VnRange* r, uint32_t nr, const VnMasked* mk, uint32_t nm) {
  for (uint32_t i = 0; i < nr; i++) if (memcmp(I + 8u * r[i].pc, r[i].raw, 8u * r[i].len)) return 0;
  for (uint32_t i = 0; i < nm; i++) { uint64_t w; memcpy(&w, I + 8u * mk[i].pc, 8); if ((w ^ mk[i].raw) & mk[i].msk) return 0; }
  return 1;
}

/* ---------------------------------------------------------------- exactness domain (added after the arm64 and -O0 runs)
 * Against the reference set built with the same compiler and flags the results are bit for bit equal for every run the game makes (12,282 recorded demo-fight runs, the digest
 * runs over the whole fight) and for all fuzz cases whose operands are finite normal numbers. Built at -O0, where every helper runs as written and nothing is folded, the two sets
 * are equal for ALL fuzz cases, Inf / NaN / denormal words and NaN payloads included. With optimisation on, the reference is not stable against its own other compiles for those
 * operands (x * 1.0f folds to x and skips the FTZ / DAZ flush of a denormal; the payload and sign of a NaN follow the operand order the register allocator picked; FTOI of a NaN is
 * a poison C cast), and the fast set differs from the reference in cases of the same kind. A change here is tested with tests/vu1bench.c: check on the real records, fuzzf and
 * fuzz at the shipped level and at -O0 (tests/mkrefdef.sh makes the reference for the -O0 comparison of the NaN-into-FTOI cases). */
```

**Listagem — 5. tools/ps2hy/hy_diff_proof.sh — Prove que o teste de diferença pode falhar** (Bash · 20 linhas)

```bash
#!/bin/bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# hy_diff_proof.sh LIFTDIR ADDR "MUTANTS" [hy_diff args...]   (Nimbus 2.1; dev check)
# The mutation check of the EE difference test: the native bound at ADDR in LIFTDIR (a lift made with --hand) is built once as written
# (HY_MUTANT=0: hy_diff must find no difference) and once per number in MUTANTS (-DHY_MUTANT=n: a deliberately wrong variant compiled
# from the same file; hy_diff must find a difference). The proof natives under games/SLUS21678/natives/proof/ carry such variants.
# Prints one line per build and "hy_diff proof: PASS" only if the exact form passes and every variant is caught. env as hy_diff.sh.
set -uo pipefail
H=$(cd "$(dirname "$0")" && pwd)
L=$1; A=$2; MUT=$3; shift 3
ok=1
out=$(XDEF=-DHY_MUTANT=0 bash "$H/hy_diff.sh" "$L" --fn "$A" "$@" 2>&1); rc=$?
line=$(echo "$out" | grep -m1 'synthetic .* cases' | sed 's/^ *//'); capl=$(echo "$out" | grep -m1 'captured .* records' | sed 's/^ *//')
if [ $rc -eq 0 ]; then echo "exact $A: PASS ($line; $capl)"; else echo "exact $A: FAIL rc=$rc ($line; $capl)"; echo "$out" | grep -m3 '^DIFF'; ok=0; fi
for n in $MUT; do
  out=$(XDEF=-DHY_MUTANT=$n bash "$H/hy_diff.sh" "$L" --fn "$A" --verbose 1 "$@" 2>&1); rc=$?
  first=$(echo "$out" | grep -m1 '^DIFF\|breaks contract R3' | cut -c1-170); line=$(echo "$out" | grep -m1 'synthetic .* cases' | sed 's/^ *//' | cut -c1-120)
  if [ $rc -eq 1 ]; then echo "mutant $n: CAUGHT ($first) [$line]"; else echo "mutant $n: NOT CAUGHT rc=$rc [$line]"; ok=0; fi
done
if [ $ok = 1 ]; then echo "hy_diff proof: PASS"; exit 0; else echo "hy_diff proof: FAIL"; exit 1; fi
```

**Listagem — 6. tools/nimbus-lifter-psp/pgo_core.sh — PGO fixado por digest** (Bash · 91 linhas)

```bash
#!/bin/bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# PGO build of the lifted core (Nimbus 1.6; see games/ULUS10537 notes). Bit-exactness: PGO only changes
# layout/inlining/branch decisions; the C semantics are fixed by determinism.flags (-ffp-contract=off ...), and the three
# script digests were checked identical on x86-64 Linux, Windows (llvm-mingw), RP5 and RG Slide (arm64, NDK r29 clang 21
# reading this LLVM-20 profile).
#
# usage: pgo_core.sh train SPLITDIR WORKDIR HOST ISO EXE PSP_TOOLS_DIR   -> WORKDIR/core.profdata (+ PGO.txt: sha256, inputs, digests)
#        pgo_core.sh build SPLITDIR PROFDATA OUTDIR [OPT=-O2]           -> OUTDIR/<SONAME> (build_lifted.sh with -fprofile-use)
# env:   CC (training build: a host-native clang, default clang-20; build: any clang >= the profile's LLVM version), PROFDATA_TOOL
#        (llvm-profdata-20), PGO_CUSTOMIZE_SEED/_INPUT/_DIGEST (train: optional Customize run, see below), NIMBUS_PSP_INCLUDE (runtime/nimbus-cpu-psp/include, as build_lifted.sh), JOBS, SONAME, LINKX (as build_lifted.sh).
#        PGO_HOST_ARGS (train, 2.0): host arguments used INSTEAD of `--exe EXE` in every training run, split on spaces, e.g. Ridge Racer 2:
#        PGO_HOST_ARGS="--exe-from-iso --rtc-base fixed" (pass any word as EXE; set the audio component path for a game that needs it
#        and give each PGO_RUNS line its SEED_DIR). Unset = `--exe EXE`, the Tag Team path, unchanged.
# The profile is a build input: keep it next to the release inputs and record its sha256 with the core's.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
# 2.0: the core name follows GAME_ID the way build_lifted.sh does (default ULUS10537 = libpsp_ulus10537.so); both are exported so the
# build_lifted.sh calls below name the core and pick the seeds the same way. Another game must bring its own training runs (PGO_RUNS).
GAME_ID=${GAME_ID:-ULUS10537}; : "${SONAME:=libpsp_$(echo "$GAME_ID" | tr 'A-Z' 'a-z').so}"; export GAME_ID SONAME
mode=${1:?usage: pgo_core.sh train|build ...}; shift
case $mode in
train)
  S=$1; W=$2; HOST=$3; ISO=$4; EXE=$5; P=$6; mkdir -p "$W/raw"; rm -f "$W"/raw/*.profraw
  LINKX="${LINKX:-} -fprofile-instr-generate" bash "$HERE/build_lifted.sh" "$S" "-O2 -fprofile-instr-generate" "$W/gen" >/dev/null
  grep -q "link rc=0" "$W/gen/summary.txt" || { echo "pgo_core.sh: instrumented build failed ($W/gen/summary.txt)" >&2; exit 1; }
  : > "$W/PGO.txt"
  # 1.7: PGO_RUNS=FILE replaces the three Tag Team runs: one run per line "NAME FIELDS INPUT EXPECTED_DIGEST [SEED_DIR]" (INPUT relative to
  # PSP_TOOLS_DIR unless absolute; SEED_DIR = memory-stick contents copied into the run's stick; '#' lines ignored). Unset = Tag Team's runs.
  RUNS=("menu 2600 input-bootosk.txt 2297b5616024567b" "1v1 8200 input-battle.txt 91a20992e46d3591" "2v2 8300 input-battle-2v2.txt 2fa01a2b2e630162")
  if [ -n "${PGO_RUNS:-}" ]; then RUNS=(); while read -r l; do case "$l" in ""|\#*) continue;; esac; RUNS+=("$l"); done < "$PGO_RUNS"; fi
  [ -n "${PGO_RUNS:-}" ] || [ "$GAME_ID" = ULUS10537 ] || { echo "pgo_core.sh: GAME_ID $GAME_ID needs its own training runs (PGO_RUNS); the default runs are Tag Team's" >&2; exit 1; }
  HARGS=(--exe "$EXE"); if [ -n "${PGO_HOST_ARGS:-}" ]; then read -r -a HARGS <<< "$PGO_HOST_ARGS"; fi   # 2.0: see PGO_HOST_ARGS above
  for t in "${RUNS[@]}"; do
    set -- $t; rm -rf "$W/ms"; [ -n "${5:-}" ] && cp -r "$5" "$W/ms"
    case "$3" in /*) IN=$3;; *) IN=$P/$3;; esac
    LLVM_PROFILE_FILE="$W/raw/$1-%p.profraw" "$HOST" --core "$W/gen/$SONAME" --iso "$ISO" "${HARGS[@]}" --work "$W/ms" \
      --stop-field "$2" --log "$W/train-$1.log" --input "$IN" >/dev/null 2>&1
    d=$(grep -m1 "final digest" "$W/train-$1.log" | awk '{print $3}')
    echo "train $1 fields $2 input $(basename "$IN") sha256 $(sha256sum "$IN" | cut -c1-16)${5:+ seed $(basename "$5")} digest $d (expected $4)" | tee -a "$W/PGO.txt"
    [ "$d" = "$4" ] || { echo "pgo_core.sh: training run $1 digest mismatch" >&2; exit 1; }
  done
  rm -rf "$W/ms"
  # Optional 4th training run = the MODES-A Customize script on the unlocked save (the path run5 trapped in).
  # PGO_CUSTOMIZE_SEED = save dir holding PSP/SAVEDATA/ULUS10537 (copied into the run's memory stick); PGO_CUSTOMIZE_INPUT (default
  # $P/inputs/modes-customize.txt, stop field = its '# END n' line); PGO_CUSTOMIZE_DIGEST = expected final digest (optional).
  # The run must stop by FIELD at END with 0 LOUD TRAP lines, else training fails.
  if [ -n "${PGO_CUSTOMIZE_SEED:-}" ]; then
    IN=${PGO_CUSTOMIZE_INPUT:-$P/inputs/modes-customize.txt}; END=$(sed -n 's/^# END //p' "$IN"); want=${PGO_CUSTOMIZE_DIGEST:-}
    [ -n "$END" ] && [ -d "$PGO_CUSTOMIZE_SEED/PSP/SAVEDATA" ] || { echo "pgo_core.sh: customize run needs '# END n' in $IN and PSP/SAVEDATA in $PGO_CUSTOMIZE_SEED" >&2; exit 1; }
    rm -rf "$W/ms"; cp -r "$PGO_CUSTOMIZE_SEED" "$W/ms"
    LLVM_PROFILE_FILE="$W/raw/customize-%p.profraw" "$HOST" --core "$W/gen/$SONAME" --iso "$ISO" "${HARGS[@]}" --work "$W/ms" \
      --stop-field "$END" --log "$W/train-customize.log" --input "$IN" >/dev/null 2>&1 || true
    d=$(grep -m1 "final digest" "$W/train-customize.log" | awk '{print $3}'); tr=$(grep -c "LOUD TRAP" "$W/train-customize.log" || true)
    echo "train customize fields $END input $(basename "$IN") sha256 $(sha256sum "$IN" | cut -c1-16) digest $d (expected ${want:-not pinned}) traps $tr" | tee -a "$W/PGO.txt"
    grep -q "^stop: FIELD after field $END " "$W/train-customize.log" || { echo "pgo_core.sh: customize training run did not reach field $END" >&2; exit 1; }
    [ "$tr" = 0 ] || { echo "pgo_core.sh: customize training run hit $tr LOUD TRAP line(s)" >&2; exit 1; }
    [ -z "$want" ] || [ "$d" = "$want" ] || { echo "pgo_core.sh: customize training run digest mismatch" >&2; exit 1; }
    rm -rf "$W/ms"
  fi
  ${PROFDATA_TOOL:-llvm-profdata-20} merge -o "$W/core.profdata" "$W"/raw/*.profraw
  { echo "split SOURCE.sha256: $(head -1 "$S/SOURCE.sha256" 2>/dev/null)"; echo "profdata sha256: $(sha256sum "$W/core.profdata" | cut -d' ' -f1)"; echo "tool: $(${PROFDATA_TOOL:-llvm-profdata-20} --version | grep -m1 version)"; } | tee -a "$W/PGO.txt" ;;
build)
  S=$1; PD=$(cd "$(dirname "$2")" && pwd)/$(basename "$2"); O=$3; OPT=${4:--O2}
  # F3 (fixa3c): the profile must have been trained on THIS split. PGO.txt (written by 'train', next to the profile or named by PGO_TXT)
  # records the split SOURCE.sha256 and the profdata sha256; any mismatch refuses the build (a stale profile must never apply silently).
  [ -f "$S/SOURCE.sha256" ] || { echo "pgo_core.sh: $S/SOURCE.sha256 missing (split with split_tu.py)" >&2; exit 1; }
  want=$(cut -d' ' -f1 "$S/SOURCE.sha256" | head -1); pdsha=$(sha256sum "$PD" | cut -d' ' -f1); PT=""
  for c in ${PGO_TXT:-} "$(dirname "$PD")"/PGO.txt "$(dirname "$PD")"/PGO-*.txt; do
    [ -f "$c" ] && grep -q "^profdata sha256: $pdsha" "$c" && { PT=$c; break; }
  done
  [ -n "$PT" ] || { echo "pgo_core.sh: no PGO*.txt next to $PD (or PGO_TXT) records profdata sha256 $pdsha: refusing an unrecorded profile" >&2; exit 1; }
  got=$(sed -n 's/^split SOURCE.sha256: \([0-9A-Za-z]*\).*/\1/p' "$PT" | tail -1)
  [ "$got" = "$want" ] || { echo "pgo_core.sh: STALE PROFILE: $PT was trained on split source ${got:-?}, this split is $want. Re-run 'pgo_core.sh train' on this split (or ship -O2 without PGO)." >&2; exit 1; }
  echo "pgo_core.sh: profile $(basename "$PD") ($pdsha) matches split SOURCE.sha256 $want"
  # no -Wno-profile-* here: out-of-date warnings are collected below and fail the build; 'unprofiled' (no data for a file) is only counted.
  bash "$HERE/build_lifted.sh" "$S" "$OPT -fprofile-use=$PD" "$O"
  cat "$O/summary.txt"
  if [ -s "$O/compile-errors.txt" ]; then
    echo "pgo_core.sh: compiler messages in $O/compile-errors.txt" >&2; head -5 "$O/compile-errors.txt" >&2
    if grep -qE "profile-instr-out-of-date|hash mismatch|Function control flow change" "$O/compile-errors.txt"; then
      echo "pgo_core.sh: out-of-date profile data detected; removing the core" >&2; rm -f "$O/$SONAME"; exit 1
    fi
    echo "unprofiled/other compiler messages: $(grep -c "profile-instr-unprofiled" "$O/compile-errors.txt" || true) unprofiled" >> "$O/summary.txt"
  fi
  echo "profdata sha256 $pdsha" >> "$O/summary.txt"
  # The profile is a build input: record it next to the core with the split and seed hashes
  echo "profdata sha256 $pdsha (trained on split $want, record $(basename "$PT") sha256 $(sha256sum "$PT" | cut -d' ' -f1))" >> "$O/CORE-PROVENANCE.txt"
  echo "split SOURCE.sha256 $want" >> "$O/summary.txt" ;;
*) echo "usage: pgo_core.sh train|build ..." >&2; exit 2;;
esac
```

**Listagem — 7. tools/nimbus-bolt/jt_boundary.py — Verificação de tabelas de salto do BOLT** (Python 3 · 95 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""jt_boundary.py CORE.so [OUT.txt]: find the functions a BOLT run would break through a jump-table entry that targets
the boundary between a function and its compiler-split .cold fragment.

The bug (found 2026-10-26, frozen C17B crash in hy_80095318): when foo.cold starts exactly where foo ends and a jump
table entry targets foo.cold's first block, llvm-bolt (LLVM 20) reads the entry as "foo + size" (one past foo's end,
which it accepts as a __builtin_unreachable target) and keeps it there when it moves foo.cold. In the output the
entry points at the padding after foo's last instruction; execution slides into the next function, whose ret pops
foo's alignment slot and re-enters foo with a garbage argument (C17B: hy_80095318 case 6, the owner's 04:45 crash).

Only a dispatch in foo's hot part is affected (a dispatch inside foo.cold sees the address as its own start).
Input of BOLT: AT-RISK = an entry equal to foo's end that is the start of foo.cold right after it; pass those names to
llvm-bolt -skip-funcs (OUT.txt lists them). Output of BOLT (--all: every split function): BROKEN = an entry equal to
foo's end where no fragment of foo starts (padding); exit status 3. Default scope: functions whose .cold is adjacent."""
import bisect, re, struct, subprocess, sys
ARGS = [a for a in sys.argv[1:] if not a.startswith('--')]   # flags (--all, --warn) are not file names
CORE = ARGS[0]; OUT = ARGS[1] if len(ARGS) > 1 else None
nm = subprocess.run(['nm', '-S', '--defined-only', CORE], capture_output=True, text=True).stdout
syms = {}; frags = {}
for l in nm.splitlines():
    f = l.split()
    if len(f) == 4 and f[2] in 'tTwW':
        syms[f[3]] = (int(f[0], 16), int(f[1], 16))
# a fragment's function: the name without its .cold part - foo.cold, BOLT's foo.cold.0 and foo.cold.cold.0, and GCC-built
# libraries' foo.part.0.cold (2026-10-27, the renderer's system zstd: the first dot is not where the function name ends)
base_of = lambda n: re.sub(r'\.cold(\..*)?$', '', n)
for n, (a, z) in syms.items():  # every text fragment of a function
    frags.setdefault(base_of(n), []).append((a, z))
pairs = [n for n in syms if not n.endswith('.cold') and n + '.cold' in syms]
adjacent = [n for n in pairs if syms[n][0] + syms[n][1] == syms[n + '.cold'][0]]
check = adjacent if '--all' not in sys.argv else pairs
ph = subprocess.run(['readelf', '-lW', CORE], capture_output=True, text=True).stdout
segs = [(int(f[2], 16), int(f[1], 16), int(f[4], 16)) for f in (l.split() for l in ph.splitlines()) if f and f[0] == 'LOAD']
blob = open(CORE, 'rb').read()
def rd32(va):
    for v, o, fs in segs:
        if v <= va and va + 4 <= v + fs: return struct.unpack_from('<i', blob, o + va - v)[0]
    return None
names = check + [n + '.cold' for n in check]
risk = set(); broken = set(); tables = 0; bad_total = 0
for k in range(0, len(names), 400):
    chunk = names[k:k + 400]
    dis = subprocess.run(['llvm-objdump-20', '-d', '--no-show-raw-insn', '--disassemble-symbols=' + ','.join(chunk), CORE],
                         capture_output=True, text=True).stdout
    cur = None; win = []
    for line in dis.splitlines():
        m = re.match(r'^[0-9a-f]+ <(.+)>:$', line)
        if m: cur = m.group(1); win = []; continue
        if cur is None or ':' not in line: continue
        try: at = int(line.split(':', 1)[0], 16)
        except ValueError: continue
        if not (syms[cur][0] <= at < syms[cur][0] + syms[cur][1]): continue  # past the symbol: unlabeled code
        ins = line.split(':', 1)[1].strip()
        win.append(ins); win = win[-12:]
        if not re.match(r'jmpq?\s+\*%r', ins): continue
        lea = next((w for w in reversed(win) if re.match(r'leaq?\s+-?0x[0-9a-f]+\(%rip\)', w) and '#' in w), None)
        if not lea or not any(w.startswith('movslq') for w in win): continue
        T = int(lea.split('#')[1].split()[0], 16)
        cmp = next((w for w in reversed(win) if re.match(r'cmp[lq]?\s+\$0x[0-9a-f]+,', w)), None)
        n = int(re.match(r'cmp[lq]?\s+\$(0x[0-9a-f]+)', cmp).group(1), 16) + 1 if cmp else 64
        base = base_of(cur)
        hs, hz = syms[base]; cs, cz = syms[base + '.cold']
        fr = frags.get(base, [])
        inside = lambda t: any(a <= t < a + z for a, z in fr)
        starts = {a for a, z in fr}
        ents = []
        for i in range(n):
            r = rd32(T + 4 * i)
            if r is None: break
            ents.append(T + r)
        if not cmp:  # no bound found: keep the entries that stay inside the function's fragments
            ents = [t for t in ents if inside(t) or t in {a + z for a, z in fr}] or ents[:1]
        # broken / at risk: the entry is a fragment's end (one past its last byte) - in a BOLT input that is the start of
        # an adjacent .cold (BOLT will misread it), in a BOLT output it is padding - or it is in no fragment at all
        # Only a dispatch in the hot part is affected: decoding foo, BOLT reads an entry equal to foo's end as "past the
        # end". A dispatch inside foo.cold sees the same address as its own start and is handled right (C17B
        # func_801D88E0 entry 19). "outside" entries (no fragment of foo) are listed as warnings: in the cores seen so
        # far they are the same before and after BOLT (bound guesses or shared code), so they are not BOLT damage.
        bad = [(i, t) for i, t in enumerate(ents) if t == hs + hz and cur == base]
        out = [(i, t) for i, t in enumerate(ents) if not inside(t) and t != hs + hz]
        tables += 1
        if bad:
            pad = [(i, t) for i, t in bad if t not in starts]
            if pad: broken.add(base)
            else: risk.add(base)
            bad_total += len(bad)
            print('%s %s table %#x entries %d: %s' % ('BROKEN' if pad else 'AT-RISK', base, T, len(ents), ', '.join(
                '#%d->%#x (= end of %s%s)' % (i, t, base, ': padding' if t not in starts else ', start of its .cold') for i, t in bad)))
        if out and '--warn' in sys.argv:
            print('warn %s table %#x: %d of %d entries in no fragment of %s' % (base, T, len(out), len(ents), base))
print('%s: %d split functions, %d with the .cold right after the hot part; %d jump tables checked; %d AT-RISK, %d BROKEN'
      % (CORE, len(pairs), len(adjacent), tables, len(risk), len(broken)))
if OUT: open(OUT, 'w').write(''.join(n + '\n' for n in sorted(risk | broken)))
sys.exit(3 if broken else 0)
```

**Listagem — 8. tools/releases/2.2/core_opt.py — Prove que um core tem PGO + BOLT** (Python 3 · 77 linhas)

```python
#!/usr/bin/env python3
"""Owner order 2026-11-09: a final build fails if its PS2 Linux or Android core is not both PGO'd and BOLTed.
BOLT is read from the core itself (.bolt.org.text survives strip). PGO leaves nothing in the file, so it is proven by a
record written at build time that ties this exact core (after strip and redact) to the profile that built it.
  core_opt.py record GAME PLATFORM CORE --profdata FILE [--pgo-txt FILE] [--note TEXT]
  core_opt.py check GAME PLATFORM CORE
2.0 (owner order 2026-11-10 "pgo and bolt linux and android, pgo windows"): the Ridge Racer 2 core (UCES00422) is checked the same
way on linux and android (PGO record + BOLT in the file). Its Windows core is a PE, which BOLT cannot process: there the proof is the PGO
record alone (<GAME>-windows-pgo.txt) for a core that carries no profiling runtime. A PSP core's record also names the lift it was trained
on and its training runs (--pgo-txt = the PGO.txt that tools/nimbus-lifter-psp/pgo_core.sh train wrote next to the profile)."""
import argparse, hashlib, os, struct, subprocess, sys, time
from pathlib import Path

PROOF = Path(os.environ.get('NIMBUS_BUILDS_PROOF') or Path.home() / 'nimbus-builds-proof')
PS2_GAMES = ('SLUS21842', 'SLUS21442', 'SLUS21678', 'SLES55605')
PLATFORMS = ('linux', 'android')
PSP_GAMES = ('UCES00422',)                  # PSP cores with a PGO + BOLT order; their records need --pgo-txt
PGO_ONLY = {'windows': PSP_GAMES}           # platform -> games whose core there is PGO without BOLT (PE)
TRAINING_RUNS = {'UCES00422': 42}           # the 21 tracks, normal and reverse

def fail(msg):
    print(msg); sys.exit(1)
def sections(d):
    if d[:6] != b'\x7fELF\x02\x01': fail('not a 64-bit little-endian ELF core')
    off = struct.unpack_from('<Q', d, 40)[0]; es, n, sx = struct.unpack_from('<HHH', d, 58)
    if not n or sx >= n or off + es * n > len(d): fail('core has no section table')
    so = struct.unpack_from('<Q', d, off + sx * es + 24)[0]; names = []
    for i in range(n):
        nm = struct.unpack_from('<I', d, off + i * es)[0]; e = d.index(b'\0', so + nm); names.append(d[so + nm:e].decode('ascii', 'replace'))
    return names
def inspect(core, platform='linux'):
    d = Path(core).read_bytes()
    if platform in PGO_ONLY:
        if d[:2] != b'MZ' or len(d) < 0x40 or d[struct.unpack_from('<I', d, 0x3c)[0]:][:4] != b'PE\0\0': fail(f'{core}: not a PE core')
        for m in (b'__llvm_profile', b'__llvm_prf', b'.lprfd', b'.lprfc'):
            if m in d: fail(f'{core}: instrumented core ({m.decode()} present), not a final core')
        return hashlib.sha256(d).hexdigest()
    if b'__llvm_profile' in d: fail(f'{core}: instrumented core (__llvm_profile present), not a final core')
    if '.bolt.org.text' not in sections(d): fail(f'{core}: not BOLTed (no .bolt.org.text section)')
    return hashlib.sha256(d).hexdigest()
def record_path(game, platform): return PROOF / (f'{game}-{platform}-pgo.txt' if platform in PGO_ONLY else f'{game}-{platform}-pgo-bolt.txt')
def pgo_txt(path, prof_sha, game):
    """the lift and the training runs behind a PSP profile, from pgo_core.sh's PGO.txt; the file must be the one written for this profile"""
    t = Path(path).read_text(); lines = t.splitlines()
    if f'profdata sha256: {prof_sha}' not in lines: fail(f'{path}: is not the training record of this profile ({prof_sha[:16]})')
    src = [l.split()[2] for l in lines if l.startswith('split SOURCE.sha256: ') and len(l.split()) > 2]
    runs = [l for l in lines if l.startswith('train ')]
    bad = [l for l in runs if l.split(' digest ')[-1].split(' ')[0] != l.split('(expected ')[-1].split(')')[0].split(' ')[0]]
    if len(src) != 1 or len(src[0]) != 64: fail(f'{path}: no split SOURCE.sha256 line')
    if bad or len(runs) < TRAINING_RUNS.get(game, 1): fail(f'{path}: {len(runs)} training runs ({len(bad)} with a digest other than the expected one); {TRAINING_RUNS.get(game, 1)} wanted')
    return src[0], len(runs), hashlib.sha256(t.encode()).hexdigest()
def fields(p):
    return dict(l.split(' ', 1) for l in p.read_text().splitlines() if ' ' in l)

ap = argparse.ArgumentParser(); ap.add_argument('cmd', choices=('record', 'check')); ap.add_argument('game', choices=PS2_GAMES + PSP_GAMES); ap.add_argument('platform', choices=PLATFORMS + tuple(PGO_ONLY)); ap.add_argument('core'); ap.add_argument('--profdata'); ap.add_argument('--pgo-txt'); ap.add_argument('--note', default='')
a = ap.parse_args()
if a.platform in PGO_ONLY and a.game not in PGO_ONLY[a.platform]: fail(f'{a.game} has no {a.platform} PGO record kind')
sha = inspect(a.core, a.platform); rec = record_path(a.game, a.platform); kind = 'PGO' if a.platform in PGO_ONLY else 'PGO + BOLT'
if a.cmd == 'record':
    if not a.profdata or not Path(a.profdata).is_file() or Path(a.profdata).stat().st_size < 1024: fail('record needs --profdata: the merged profile this core was built with')
    if subprocess.run(['llvm-profdata-20', 'show', a.profdata], capture_output=True).returncode: fail(f'{a.profdata}: not a readable profile')
    psha = hashlib.sha256(Path(a.profdata).read_bytes()).hexdigest(); extra = ''
    if a.game in PSP_GAMES:
        if not a.pgo_txt or not Path(a.pgo_txt).is_file(): fail('record needs --pgo-txt for this game: the PGO.txt written by pgo_core.sh train for this profile')
        src, n, tsha = pgo_txt(a.pgo_txt, psha, a.game); extra = f'split_source {src}\ntraining_runs {n}\npgo_txt_sha256 {tsha}\npgo_txt_path {a.pgo_txt}\n'
    PROOF.mkdir(parents=True, exist_ok=True)
    rec.write_text(f'core_sha256 {sha}\nprofdata_sha256 {psha}\nprofdata_path {a.profdata}\n{extra}recorded {time.strftime("%Y-%m-%d %H:%M")}\nnote {a.note or "-"}\n')
    print(f'recorded {rec}: core {sha[:16]} {kind}')
else:
    if not rec.is_file(): fail(f'no PGO record for this core: {rec}')
    f = fields(rec)
    if f.get('core_sha256') != sha: fail(f'PGO record names core {f.get("core_sha256", "?")[:16]}, this core is {sha[:16]}')
    if len(f.get('profdata_sha256', '')) != 64: fail('PGO record has no profile hash')
    if a.game in PSP_GAMES:
        if len(f.get('split_source', '')) != 64: fail('PGO record does not name the lift (split_source) the profile was trained on')
        if not f.get('training_runs', '').isdigit() or int(f['training_runs']) < TRAINING_RUNS.get(a.game, 1): fail(f'PGO record has {f.get("training_runs", "no")} training runs, {TRAINING_RUNS.get(a.game, 1)} wanted')
    print(f'{a.game} {a.platform}: core {sha[:16]} is {kind}')
```

---

<!-- Capítulo 5: Zero engasgos de shader -->

*Capítulo 5 · Renderizador*

# Zero engasgos de shader

Um port nativo que engasga sempre que surge um efeito novo parece pior que um emulador. Nossa regra é simples: todo pipeline de GPU de que um jogo pode precisar é construído antes do quadro 1, e construir um depois disso derruba o programa de propósito. Este capítulo mostra como isso se sustenta em quatro consoles e três tipos de GPU: conjuntos de boot independentes de conteúdo, linhas de shader rápidas, uma passada de primeira abertura feita uma única vez, uma coleta em quatro dispositivos e a prova de que um jogo lançado não compila nada no meio do jogo.

Desktop · estado por desenho · Adreno · blend fixo · Mali · sem dual source · PS2 · PSP · GBA · Números de ports lançados · Inclui código de referência reutilizável

*Seção 01 · Primeiros princípios de engenharia*

## A regra: nada compila depois do boot

Num portátil, construir um único pipeline de GPU custa muito mais que um quadro. No RP5, a construção de um pipeline só de estado levou 118–150 ms, contra um orçamento de 16.7 ms por quadro. Construa três numa luta e o jogador percebe. Pôr em cache depois não resolve, porque o que dói é justamente a primeira vez.

Por isso, todo pipeline e todo módulo de shader de que um jogo pode precisar é construído no boot, antes do quadro 1. Em seguida o renderizador chama `lock()`. A partir desse momento, qualquer criação imprime sua chave e chama `abort()`. Não existe caminho de fallback que compile em silêncio e siga em frente: um estado ausente é um bug a corrigir antes do lançamento, não um engasgo para os jogadores descobrirem.

```bash
[pipes] LOCKED: 284 pipelines and 4 shader modules built at boot; any later creation aborts
[pipes] FATAL: pipeline creation after the boot lock (...). Nothing may compile after boot: this state is missing from the boot precompile set. Aborting.
```

| Jogo | Antes da trava | Depois |
|---|---|---|
| [PSP] Ridge Racer 2 | 37 pipelines construídos no meio da corrida no RP5, 10 deles bloqueando por 118–150 ms; um primeiro lançamento sem manifesto criou 130 numa corrida | 0 depois da trava |
| [PS2] Infinite World | 75 pipelines criados numa luta, 3.7 s no total, o pior com 149.5 ms | 0 |
| [PS2] Ultimate Ninja 5 | 17 criações no meio do jogo | 0, com linhas próprias |

*Figura 1 — Os quatro momentos que mantêm um jogo livre de engasgos.*

> Rótulos do diagrama: DA ABERTURA DO APP AO PRIMEIRO QUADRO TRAVADO · 01 · PRIMEIRA ABERTURA · Conjunto de boot de cada jogo · no cache compartilhado do console · 02 · INÍCIO DO JOGO · Conjunto de boot da classe: · vem do cache, 0 armazenados · 03 · LOCK() · Toda criação posterior imprime · sua chave e aborta · 04 · CADA DESENHO · Linha exata se a forma bate; · senão, o uber shader (ou RMW) · As linhas só decidem a velocidade. O conjunto de boot e a trava garantem que nada compile no meio do jogo.

Toda criação passa por um pequeno conjunto de wrappers que verificam a trava primeiro; uma varredura do código-fonte reprova a build se alguma chamada os contornar. Existe uma única exceção, e ela é contada: o front end do PS2 pode construir um pipeline *especializado* em segundo plano depois da trava, desenhando com o seu pipeline de boot até o especializado ficar pronto — nunca uma espera, nunca um desenho pulado, no máximo 512 por sessão.

*Seção 02 · O que é construído*

## Conjuntos de boot independentes de conteúdo

O atalho tentador é jogar o jogo, registrar cada pipeline que ele pede e pré-compilar essa lista. Nós o rejeitamos: “151 execuções para um jogo e ainda assim uma amostra”. Uma lista do que um jogador por acaso viu nunca é o conjunto do que o jogo consegue desenhar.

Em vez disso, o conjunto de boot decorre das regras de registradores do console e das capacidades do dispositivo, nunca do que foi jogado:

**Um uber shader por console.** O estado gráfico de cada console é expresso por um shader geral mais uma lista fixa de variantes. O conjunto de variantes é finito porque o espaço de registradores do console é finito.

**Chave estática vs. bloco dinâmico.** O estado de cada desenho se divide numa *chave estática*, embutida num pipeline, e num *bloco dinâmico*, enviado por setters na hora do desenho. Só as chaves estáticas precisam de pipelines.

**Um cabeçalho, dois usuários.** `for_each_boot_key(caps, f)` e `resolve_static(...)` ficam num único cabeçalho constexpr por console. O construtor de boot e o caminho de desenho usam o mesmo código, então não têm como divergir.

**Capacidades do dispositivo na chave.** `BootCaps` carrega o que o dispositivo consegue fazer por desenho (blend dinâmico, blending dual-source). Cada classe de dispositivo recebe o conjunto de boot de que realmente precisa.

### Registros de boot dos jogos lançados

| Jogo(s) | Pipelines / módulos de shader no boot |
|---|---|
| [GBA] Supersonic Warriors, Taiketsu | 24 / 1 |
| [PSP] Tag Team, Shin Budokai, Another Road, Ridge Racer 2 | 146 / 8 |
| [PSP] Gundam vs. Gundam | 169 / 8 |
| [PSP] Bleach | 205 / 8 |
| [PS2] Infinite World, Super DBZ, Tenkaichi 3, Ultimate Ninja 5 | 93 / 5 |
| [PS2] Yu Yu Hakusho | 284 / 4 |

Um registro de boot (`renderer/base/precompile/<ID>/boot-set.json`) guarda as contagens, `locked: true`, zero criações depois da trava, a regra de stencil do jogo e um fingerprint dos fontes de shader do console. A build recusa um renderizador cujo registro esteja desatualizado. Um registro precisa ser feito numa GPU real; os registros feitos num adaptador de CPU foram todos apagados e são recusados. A lógica de boot do PS2 foi varrida na CPU sobre 650,798,560 chaves em 8 classes de dispositivo, com 0 falhas.

O GameCube é o único console que ainda não está sob a trava. Ele mantém o seu próprio caminho, e um lançamento futuro vai acrescentar shaders especializados sobre ele.

*Seção 03 · Três tipos de GPU*

## Estado por desenho vs. tabelas de blend dos portáteis

Nosso renderizador roda sobre a nossa própria build do Dawn (WebGPU), com setters adicionais para o estado de primitiva, profundidade, stencil e alvo de cor. No Vulkan, eles correspondem às extensões de estado dinâmico estendido, de modo que, nas GPUs de desktop que as suportam, o estado de blend é definido por desenho e não exige pipelines extras.

Portáteis sem blend por desenho embutem uma curta **tabela de blend fixa** no seu conjunto de boot. Qualquer estado de blend fora da tabela é desenhado por um programa **read-modify-write** que faz o blend no shader. A tabela só decide quais estados ganham o caminho de função fixa, mais rápido. Ela nunca pode tornar um estado inalcançável.

| Classe de dispositivo | Exemplo | Blend por desenho | Blend dual-source |
|---|---|---|---|
| **desktop** | RTX 5070, Intel Arc, RADV | Sim | Sim |
| **adreno** | Retroid Pocket 5 (Adreno 650) | Não — tabela fixa + RMW | Sim |
| **mali** | RG Slide (Mali-G57) | Não — tabela fixa + RMW | Não |

*Seção 04 · O caminho rápido*

## Linhas de shader rápidas

O uber shader está correto para todo desenho, mas num portátil o caminho geral é lento. Uma **linha** é um pipeline de boot com todos os campos da forma de um desenho já incorporados: {palavra de forma inteira, programa, classe de profundidade, entrada de blend, classes de dispositivo}. Uma passada só usa uma linha quando a forma corresponde a ela exatamente; qualquer outra coisa cai no shader geral, que continua exato.

**Onde ficam as linhas.** PS2: `kExact` em `gs_boot.hpp`, com flags por jogo; Yu Yu Hakusho tem a sua própria tabela e a sua própria chave de fingerprint. PSP: `kRows` em `ge_regs.hpp`. Um static assert verifica cada tabela em tempo de compilação.

**Gêmeas com pacote ativo.** Uma textura HD de substituição é vinculada num modo de textura diferente, então cada estado de desenho precisa de uma segunda linha para jogar com o pacote ativo. A 2.0 lançou 26 gêmeas.

**A regra de paridade.** Todo desenho de luta tem uma linha em todas as classes de dispositivo, com o pacote HD ativo e desativado. O gate de lançamento verifica isso nos registros de coleta.

**Como as linhas são encontradas.** As builds de desenvolvimento fazem dump de cada desenho como uma linha `[rows] ROW|off` (`GSCORE_DBG_ROWS`, `GECORE_DBG_ROWS`, `AGB_DBG_ROWS`). Cada forma `off` é uma linha ainda por escrever.

| Jogo | O que as linhas mudaram |
|---|---|
| [PS2] Tenkaichi 3, RP5 a 2x | 34.9 → 83.0 fps com o pacote desativado, 35–37 → 77.7 com ele ativo, depois que foi removido um limite que deixava 28% / 59% dos desenhos no shader geral |
| [PS2] Tenkaichi 3, RG Slide a 2x | 25.0 → 41.7 fps; 0 criações no meio do jogo |
| [PS2] Yu Yu Hakusho | 41 → 51 linhas; conjunto de boot 274 → 280, depois 284 pipelines |
| [PSP] Gundam vs. Gundam | Uma chave de linha sem estado de blend resolvia todas as linhas errado nos celulares de blend fixo (280 pipelines, 0 linhas usadas); depois da correção, 23 de 23 linhas |

*Seção 05 · Uma vez por instalação*

## O cache compartilhado e a passada de primeira abertura

Cada console tem um único cache de pipelines compartilhado pelos seus jogos (`shader-cache/<gc|gba|psp|ps2>/dawn_cache.db`). Na primeira abertura do app, uma passada constrói o conjunto de boot de todos os jogos cadastrados e grava um marcador. Se o adaptador de GPU mudar, o marcador é descartado e a passada roda de novo. O jogador vê uma única vez “Preparing shaders for all games. This happens once.” e nunca mais espera por shaders ao iniciar um jogo.

```bash
[pipes] pipeline cache ...: A rows loaded, B not found, C stored     # "0 stored" = this start compiled nothing
```

| Dispositivo (classe) | Pipelines preparados | Passada de primeira abertura | Primeiro início de cada jogo depois |
|---|---|---|---|
| RP5 (adreno) | 2,936 | 32.1 s | 0 não encontrados, 0 armazenados |
| RG Slide (mali) | 2,596 | 34.4 s | 0 não encontrados, 0 armazenados |
| Notebook, Intel Arc (desktop) | 1,879 | 5.2 s | 0 não encontrados, 0 armazenados |

Todos os 13 jogos foram preparados em cada passada, e cada um dos cinco jogos que não admitem dispensa armazenou 0 pipelines no seu primeiro início. O cache só acelera o boot. Ele nunca é o que torna o jogo correto; quem faz isso é a trava.

*Seção 06 · Não adivinhe*

## Quando coletar (e quando não coletar)

Coletar exige quatro dispositivos, então só se coleta quando os registros estão desatualizados e em nenhum outro momento. **Só uma mudança nas tabelas de shader desatualiza os registros**: linhas, um novo pipeline de boot, o texto do shader ou as regiões marcadas do renderizador de hardware. Mudanças em menus, no launcher, no código Android, em saves, no netplay, nos hosts ou nos vídeos não exigem coleta. Um *conjunto de desenvolvimento* desatualizado não desatualiza os *registros de linhas*.

> **A ordem, sempre**
>
> 1. **Pergunte à ferramenta:** `tools/orch/what_is_stale.sh GAME` informa registros de boot, registros de linhas, conjunto de desenvolvimento e dispositivos. Ela só lê.
> 2. **Agrupe** todas as mudanças de tabela pendentes e colete uma única vez.
> 3. **Edite** a tabela e depois **verifique se ela compila** (o static assert).
> 4. **Confira as novas linhas contra a última coleta** antes de gastar tempo de dispositivo: `rows_cover.sh TREE GAME RECORDS` deve imprimir “0 differ from the harvest” na tabela antiga e “0 have no row” na nova.
> 5. **Regrave os registros de boot** numa GPU real.
> 6. **Gere um único conjunto de desenvolvimento**, segure a árvore e **colete**.

```bash
python3 -I renderer/base/tests/precompile_gate/verify_precompile.py renderer/base --fingerprint PS2   # or PSP, GBA, SLPS25499
```

*Seção 07 · Um comando, quatro dispositivos*

## A coleta em quatro dispositivos

```bash
tools/android/harvest_rows.sh --game ID --dev-build SET --pack-dir ANDROID_PACK --iso DISC --pc-pack PC_PACK [--pad P --stop N --save S] [--perf-states 1,4,8,13]
```

**Verificação prévia, ou nada roda.** Ela confere os hashes do conjunto de desenvolvimento contra a árvore e, em cada portátil, o hash do APK instalado, a contagem de arquivos do pacote, o espaço livre, a bateria e se nenhum jogo está rodando. Um dispositivo que não esteja pronto significa que nada roda em lugar nenhum. De propósito, não existe opção para coletar só uma parte dos dispositivos.

**A execução.** Os portáteis rodam em paralelo, primeiro com o pacote ativo e depois desativado; em seguida o notebook roda com janela, usando o pacote de PC (nunca o de Android); depois roda a etapa da RTX 5070 no Windows. Cada execução é uma luta de verdade conduzida por um script de controle até um campo de parada.

**Registros e depois uma sessão selada.** `make_rows_record.py` transforma cada log num registro e recusa um log sem linha de conjunto de boot, sem formas, com o estado de pacote errado ou com qualquer linha fatal. Só quando todas as execuções passam é que `devset24.py session` move os registros para a árvore, com um `HARVEST-SESSION.json` selado.

**Leia o resultado.** A tabela de formas sem linha (`facts.shapes` onde `row` é falso) é a lista de pendências. `check-session TREE GAME` deve imprimir `ROWS-SESSION-OK`.

### Exemplo resolvido: um dia da 2.4

| Etapa | O que aconteceu |
|---|---|
| **A falha** | As tabelas de shader mudaram em dois dias e ninguém coletou; as linhas ausentes apareceram horas antes de um congelamento. Desde então, assinar um APK de desenvolvimento roda `harvest_due.sh`, que anuncia sozinho uma coleta pendente. |
| **Coleta DEV 20370** | Yu Yu Hakusho: 28 de 184 linhas de forma não tinham linha de shader. Tenkaichi 3: 8 registros, 2–3 formas sem linha. Ultimate Ninja 5: 40 registros em cinco estados de desempenho. |
| **Linhas escritas** | 10 linhas para Yu Yu Hakusho, 3 linhas para Tenkaichi 3, 3 flags e 7 linhas para Ultimate Ninja 5; `rows_cover` reproduziu a coleta antiga com 0 diferenças e deixou 0 formas sem linha; 649,406,887 verificações do teste de boot, 0 falhas |
| **Registros de boot** | Regravados na Intel Arc para 5 jogos de PS2; Yu Yu Hakusho 274 → 284 pipelines, com um novo fingerprint |
| **Coleta DEV 20371** | Os três jogos com 0 formas sem linha no RP5, no RG Slide, no notebook e na RTX 5070, com o pacote ativo e desativado: `ROWS-SESSION-OK` |
| **Registros de primeira abertura** | Feitos na mesma build para adreno, mali e desktop (Seção 05) |

*Seção 08 · Evidências*

## Provando zero engasgos

Um jogo lançado prova que não compila nada no meio do jogo com quatro registros, cada um feito por uma ferramenta e verificado por um gate:

**1 · Registro de boot.** A linha `LOCKED`, com contagens iguais às do cabeçalho, e 0 criações depois da trava, feito numa GPU real com um fingerprint atual.

**2 · Registros de linhas.** Uma sessão de coleta selada com 0 formas sem linha por classe de dispositivo, com o pacote ativo e desativado.

**3 · Registros de primeira abertura.** Um por classe de dispositivo: todos os jogos preparados e 0 pipelines armazenados no primeiro início de cada jogo depois disso (`make_firstopen_record.py`).

**4 · O gate de engasgos.** `quick_gate.sh` abre cada front end duas vezes, primeiro com os caches vazios e depois de novo; as duas devem mostrar `mid-game pipeline creations: 0`. Uma verificação cruzada com uma camada Vulkan pode confirmar isso no nível do driver.

No Windows, a camada no nível do driver concordou em Infinite World: nenhuma criação de pipeline depois do present 445 de 22,456.

*Seção 09 · Além do que lançamos*

## Indo além: colete mais, automatize tudo

O conjunto de boot garante que nenhum jogo jamais compile no meio do jogo. As linhas decidem quanto de uma luta roda no caminho *rápido*, e as nossas coletas são um conjunto de rotas em quatro dispositivos. Você pode ir além nos dois eixos: coletar de forma mais ampla e automatizar o ciclo inteiro até que nenhuma etapa precise de mãos.

**Colete de forma mais ampla.** - **Muitas rotas por jogo:** deixe a tabela de jogos guardar vários scripts de controle e campos de parada por jogo — cada modo, cenário, personagem, transição de round e golpe especial — em vez de uma única luta. Um campo de parada de Bleach perdia uma transição de round e os seus efeitos, até ser estendido de 8,546 para 11,546.
- **Todos os estados:** cada escala, pacote ativo e desativado, cada estado das opções de desempenho (Ultimate Ninja 5 já coleta cinco).
- **Mais famílias de GPU:** cada nova GPU de portátil é uma classe de dispositivo à parte; acrescente-a à tabela de dispositivos e aos bits de classe.
- **Rotas encontradas jogando:** grave o jogo de uma pessoa ou de um agente como script de controle, para que uma rota encontrada a olho seja repetida nos quatro dispositivos.

**Automatize cada etapa.** - **Já automatizado hoje:** a verificação de coleta pendente na assinatura, o ciclo inteiro nos dispositivos a partir de um comando, as verificações de registros, a sessão selada e os gates de lançamento.
- **Rascunhos de linhas a partir das formas sem linha:** passe as formas sem linha de uma coleta direto para o `rows_cover` e imprima um patch de linhas em rascunho por classe de dispositivo, como o gerador de linhas do PSP já faz para Gundam.
- **Registros de primeira abertura sozinhos:** depois de uma instalação de desenvolvimento, rode a passada de primeira abertura e o primeiro início de cada jogo em todos os dispositivos e grave o registro.
- **Uma única cadeia quando uma coleta estiver pendente:** regravação de boot, conjunto de desenvolvimento, coleta e verificação, atrás de uma única confirmação.
- **Um relatório noturno de desatualização** de todos os jogos.

> **O que não deve ser automatizado**
>
> Coletar mais deixa mais desenhos rápidos; isso nunca substitui o conjunto de boot independente de conteúdo nem a trava. Uma lista do que foi jogado é uma amostra, por mais longa que fique. Mantenha a trava como garantia e use a coleta só para acelerar as coisas.

*Seção 10 · Manual de sobrevivência*

## Armadilhas que custaram horas de verdade

- **1. “Zero compilações” numa execução que nunca saiu dos menus** *(PSP · Ridge Racer 2)* Depois, o jogador topou com 10 construções bloqueantes numa pista que nenhuma coleta tinha visto. Correção: o conjunto de boot independente de conteúdo e a trava.

- **2. Coletas em dispositivos meio prontos** *(2.2)* Uma instalação que falhou e uma cópia de pacote não conferida, e as execuções seguiram assim mesmo: duas coletas desatualizadas numa só noite. Correção: a verificação prévia dentro da ferramenta; um dispositivo que falhe interrompe tudo.

- **3. Uma opção de subconjunto deixou registros desatualizados** *(Ferramenta de coleta)* Coletar só em alguns dispositivos deixou os registros do notebook ficarem desatualizados. A opção foi removida.

- **4. Uma coleta por causa de uma mudança de menu** *(Regras de coleta)* Tempo de dispositivo gasto à toa. Correção: `WHEN-TO-HARVEST.md` e `what_is_stale.sh`.

- **5. Tabelas mudaram e ninguém coletou** *(PS2 · 2.4)* As linhas ausentes apareceram horas antes de um congelamento. Correção: `harvest_due.sh` roda a cada assinatura de APK de desenvolvimento.

- **6. Uma chave de linha sem estado de blend** *(PSP · Gundam)* Todas as linhas eram resolvidas errado nos celulares de blend fixo; o RP5 construiu 280 pipelines e não usou nenhuma das suas linhas.

- **7. Um limite de pipelines** *(PS2 · Tenkaichi 3)* Um limite de 150 pipelines deixou a maior parte dos desenhos no shader geral: 35 vs. 83 fps. O pré-carregamento custa quase nada, então não o limite.

- **8. Registros de boot feitos num adaptador de CPU** *(Todos)* Todos foram removidos; os registros precisam vir de uma GPU real.

- **9. Uma execução que travou marcada como OK** *(RG Slide · 2.4)* A GPU foi perdida no quadro 6,473 de 13,000 e um registro parcial passou. Correção: qualquer linha fatal faz o registro ser recusado.

- **10. O fingerprint não cobria as tabelas de linhas** *(PSP · Gundam)* Um portátil atualizado compilou 28 pipelines no seu primeiro início. O fingerprint agora cobre as tabelas de linhas rápidas.

- **11. A primeira abertura construía um jogo por console** *(2.0)* Os jogos com linhas próprias ficavam de fora, então um primeiro início compilou 372. A passada agora constrói todos os jogos cadastrados.

- **12. Contar no total, não por front end** *(Renderizador)* Um boot abortou com “39 built, 38 declared”. Conte por front end de console.

*Seção 11 · Traga o seu próprio renderizador*

## O que você pode copiar agora mesmo

**A trava.** Um booleano e um abort em volta de cada criação de pipeline e de módulo de shader, chamado uma vez antes do quadro 1. É a garantia mais barata deste livro (impressa na Seção 12).

**Chaves a partir de regras, não do que foi jogado.** Uma chave estática enumerada a partir das regras de registradores do console e das capacidades do dispositivo, compartilhada pelo construtor de boot e pelo caminho de desenho.

**Linhas verificadas offline.** `rows_cover`: rode o próprio comparador de linhas do renderizador sobre as formas da última coleta antes de gastar tempo de dispositivo.

**Gate de engasgos com duas aberturas.** Caches vazios e depois uma segunda abertura; as duas devem informar zero criações no meio do jogo.

*Seção 12 · Código completo e reutilizável do kit de ferramentas Nimbus*

## Código de referência reutilizável (linha a linha)

Cada listagem é um arquivo completo do Nimbus tal como os ports lançados o usam, exceto a primeira, que traz as funções da trava a partir do cabeçalho do renderizador. Comentários que citavam frentes internas, pessoas ou máquinas foram encurtados; nenhuma linha de código foi alterada. Os caminhos são relativos à pasta de ferramentas ou à árvore de código-fonte.

**Listagem — 1. renderer/base/include/nimbus/pipeline_events.hpp lines 119–161 — lock() e o Guard** (C++ · 43 linhas)

```cpp
inline bool locked() { return st().locked.load(std::memory_order_acquire); }
// A creation was attempted (or completed) after the lock: print what it was and abort. Never returns.
[[noreturn]] inline void fatal_after_lock(unsigned front, const char* what, const char* kind, const void* key, size_t n) {
  char hex[2 * 64 + 1];
  key_hex(key, n, hex);
  std::fprintf(stderr,
               "[pipes] FATAL: %s creation after the boot lock (%s, %s, key %s). Nothing may compile after boot: this state is missing "
               "from the boot precompile set. Aborting.\n",
               what, front_name(front < kFronts ? front : kPost), kind ? kind : "-", hex);
  std::fflush(stderr);
  std::abort();
}
// Called BEFORE a creation is attempted (Scope, timed, timed_module): after the lock nothing is even started.
inline void guard(unsigned front, const char* what, const char* kind, const void* key, size_t n) {
  if (locked()) fatal_after_lock(front, what, kind, key, n);
}
// Called once by the glue, after the boot precompile pass has finished on every thread and before frame 1.
inline void lock() {
  auto& s = st();
  if (s.locked.exchange(true, std::memory_order_acq_rel)) return;
  s.lock_ns.store(now_ns());
  uint64_t p = 0, m = 0;
  for (unsigned f = 0; f < kFronts; f++) { p += s.before[f].load() + s.miss[f].load(); m += s.modules[f].load(); }
  std::fprintf(stderr, "[pipes] LOCKED: %" PRIu64 " pipelines and %" PRIu64 " shader modules built at boot; any later creation aborts\n", p, m);
  std::fflush(stderr);
}
// A shader module was created (called by timed_module after the creation; a completion after the lock aborts as well).
inline void module_created(unsigned front, const char* label) {
  auto& s = st();
  if (front >= kFronts) front = kPost;
  if (s.locked.load(std::memory_order_acquire)) fatal_after_lock(front, "shader module", label, nullptr, 0);
  s.modules[front].fetch_add(1, std::memory_order_relaxed);
}
// Wrap EVERY shader-module creation: auto m = timed_module(kGe, "PSP GE uber shader", [&] { return dev.CreateShaderModule(&md); });
template <class F>
inline auto timed_module(unsigned f, const char* label, F&& fn) {
  guard(f, "shader module", label, nullptr, 0);
  auto m = fn();
  module_created(f, label);
  return m;
}
inline uint64_t modules_total() { uint64_t n = 0; for (unsigned f = 0; f < kFronts; f++) n += st().modules[f].load(); return n; }
inline uint64_t modules_front(unsigned f) { return f < kFronts ? st().modules[f].load() : 0; }
```

**Listagem — 2. tools/android/rows_cover/rows_cover.sh — Verificar novas linhas contra uma coleta** (Bash · 30 linhas)

```bash
#!/bin/bash
# rows_cover.sh TREE GAME RECORDS_DIR      (one small compile, a few seconds; changes nothing)
# 2026-11-29 (2.4, DEV 20370 harvest: YYH 10 shapes off the rows, BT3 2): BEFORE a new dev set is built and the four devices are
# harvested again, ask whether the row table of TREE (renderer/base/graphics/gscore/include/gscore/gs_boot.hpp and its splices) gives
# every shape of a harvest's records a fast row. It compiles the tree's own table and runs the renderer's own lookup (exact_row) for each
# shape with the device class of its record, and also compiles the table's static_asserts (malformed or duplicate rows, the YYH count).
#   TREE         a checkout that holds renderer/base/graphics/gscore/include (a sparse checkout is enough)
#   GAME         SLPS25499 | SLUS21678 | SLES55605 | ... (picks the game's row set as gs_hw.cpp does)
#   RECORDS_DIR  the harvest's records: the harvest run's records folder, or TREE/renderer/base/precompile/<GAME>/rows
# Run it on the OLD table first: it must reproduce the harvest ("0 differ from the harvest"); then on the edited table: "0 have no row".
# It is a check of the table, not a harvest: the record of rule 3.7 is still made only by harvest_rows.sh on the four devices.
# Exit 0: every shape has a row. 1: some have none (listed). 2: could not compile or read.
set -u
T=${1:?TREE}; G=${2:?GAME}; R=${3:?RECORDS_DIR}; HERE=$(cd "$(dirname "$(realpath "$0")")" && pwd)
I=$T/renderer/base/graphics/gscore/include; [ -f "$I/gscore/gs_boot.hpp" ] || { echo "rows_cover: no $I/gscore/gs_boot.hpp"; exit 2; }
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT
python3 -I - "$R" > "$W/shapes.inc" <<'PY' || { echo "rows_cover: could not read the records in $R"; exit 2; }
import json, sys, glob
n = 0
for f in sorted(glob.glob(sys.argv[1] + '/*.json')):
    r = json.load(open(f))
    if r.get('format') != 'nimbus.rows-harvest.v1': continue
    name = f.split('/')[-1][:-5]; cls = r['facts'].get('device_class') or r.get('device_class')
    c = {'adreno': 0, 'mali': 1, 'desktop': 2}[cls]
    for s in r['facts']['shapes']:
        print(f'  {{"{name}", {c}, 0x{s["shape"]}u, {s["prog"]}, {s["depth"]}, {s["blend"]}, {1 if s.get("row") else 0}, {s["passes"]}}},'); n += 1
if not n: sys.exit('no nimbus.rows-harvest.v1 record with shapes')
PY
g++ -std=c++20 -fconstexpr-ops-limit=2000000000 -fconstexpr-loop-limit=100000000 -I "$I" -I "$W" "$HERE/rows_cover.cpp" -o "$W/rows_cover" 2> "$W/err" || { echo "rows_cover: the table does not compile (a static_assert of gs_boot.hpp fails?):"; grep -E "error|static assertion" "$W/err" | head -6 | cut -c1-300; exit 2; }
"$W/rows_cover" "$G"
```

**Listagem — 3. tools/android/rows_cover/rows_cover.cpp — O próprio comparador de linhas do renderizador, offline** (C++ · 33 linhas)

```cpp
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// rows_cover.cpp: does the row table of a tree give every harvested fight shape a fast row? Compiled by rows_cover.sh against the
// tree's own gs_boot.hpp, with the shapes of a harvest's records in shapes.inc. The lookup is the renderer's own (exact_row), with the
// device class of each record: adreno = dual source, fixed blend; mali = no dual source, fixed blend; desktop = dual source, per-draw blend.
#include <cstdio>
#include <cstdint>
#include "gscore/gs_precompile.hpp"
using namespace nimbus::gscore;
struct S { const char* rec; int cls; uint32_t spec; int prog, depth, blend, had_row; long passes; };
static const S shapes[] = {
#include "shapes.inc"
};
int main(int argc, char** argv) {
  const char* game = argc > 1 ? argv[1] : "";
  const uint32_t g21 = precompile::game_gs21(game);
  const uint8_t rowset = (g21 & precompile::kGs21Rows) ? 1 : (g21 & precompile::kGs21OwnRows) ? 2 : (g21 & precompile::kGs24YyhRows) ? 3 : 0;   // gs_hw.cpp, where caps.rowset is set
  int off_now = 0, off_before = 0, n = 0, differ = 0;
  for (const S& s : shapes) {
    BootCaps c = kReferenceCaps; c.rowset = rowset; c.dual = s.cls != 1; c.dynamic_blend = s.cls == 2;
    const uint8_t blend = s.blend == 255 ? kDynamicBlend : uint8_t(s.blend);
    const int r = exact_row(uint8_t(s.prog), uint8_t(s.depth), blend, s.spec, c);
    n++; if (!s.had_row) off_before++;
    if (r < 0) { off_now++; std::printf("  NO ROW: %s shape %08x program %d depth %d blend %d passes %ld%s\n", s.rec, s.spec, s.prog, s.depth, s.blend, s.passes, s.had_row ? "  (HAD a row in the harvest: this table lost it)" : ""); }
    if ((r < 0) != (s.had_row == 0)) differ++;
  }
  std::printf("ROWS-COVER %s rowset %u: %d shapes in the records, %d were off the rows in the harvest, %d have no row in this table (%d differ from the harvest)\n",
              game, unsigned(rowset), n, off_before, off_now, differ);
  std::printf("rows %u; reference pipelines of SLPS25499 by this table: %zu, its header says %zu\n", unsigned(kExactCount),
              std::size_t([] { BootCaps c = kReferenceCaps; c.rowset = 3; if (precompile::game_gs21("SLPS25499") & precompile::kGs21NativeRows) c.stencil = false;
                               return boot_draw_pipelines(c) + boot_utility_pipelines(c) + precompile::native_effect_pipelines(precompile::game_gs21("SLPS25499")); }()),
              precompile::kBootPipelinesSLPS25499);
  return off_now ? 1 : 0;
}
```

**Listagem — 4. tools/releases/2.4/make_firstopen_record.py — Registro de primeira abertura** (Python 3 · 107 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""make_firstopen_record.py (2.2; PARITY 3.11, owner 2026-11-16: "shaders are loaded one single time once on initial app launch"; "parity where all games
are loaded at launch ... like it worked in 2.0 ... now we need to do the same for 2.2"; "btk3, gvg, un5 added to first time shader pass").

The proof record of one device class: the app's FIRST-OPEN shader pass prepared EVERY game that has a boot shader set, and the first start of each game
after it compiled nothing.

  make_firstopen_record.py make --class desktop|adreno|mali --device NAME --tree TREE --first-open-log LOG --start ID=LOG [--start ID=LOG ...] --out FILE
  make_firstopen_record.py check RECORD.json --tree TREE [--games ID,ID,...]

--first-open-log  the log of the first-open session (Android: <files>/first-open.log; desktop: the launcher's first-open run), with the renderer's lines
                  "[precompile] <ID> (<core>): boot set built: N pipelines ..." (one per prepared game) and "[precompile] first-open done: ...".
--start ID=LOG    the log of that game's FIRST start after the pass (through the launcher), with the renderer's line
                  "[pipes] pipeline cache <when>: A rows loaded, B not found, C stored (compiled in this start)": the LAST such line of the log is read;
                  C must be 0.
The record carries the shader-table fingerprints of the tree (PS2, PSP, GBA: tests/precompile_gate/verify_precompile.py --fingerprint): a record made with
other tables is STALE. Nothing is taken on trust: check re-reads the numbers from the record only, the gate compares fingerprints and the game list.
"""
import argparse, hashlib, json, re, subprocess, sys, time
from pathlib import Path

FORMAT = 'nimbus.first-open.v1'; CONSOLES = ('PS2', 'PSP', 'GBA'); CLASSES = ('desktop', 'adreno', 'mali')
BUILT = re.compile(r'\[precompile\] (\S+) \([^)]*(?:\([^)]*\))?[^)]*\): boot set built: (\d+) pipelines')
DONE = re.compile(r'\[precompile\] first-open done: (\d+) consoles \(([^)]*)\), (\d+) pipelines built, (\d+) ms')
CACHE = re.compile(r'\[pipes\] pipeline cache [^:]*: (\d+) rows loaded, (\d+) not found, (\d+) stored')

def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()
OWN_KEY_GAMES = ('NPHG00087', 'SLPS25499')   # games whose rows have their own fingerprint key (verify_precompile.py PER_GAME_FP); 2.4: SLPS25499
def tree_fingerprints(tree):
    vp = Path(tree) / 'renderer/base/tests/precompile_gate/verify_precompile.py'; out = {}
    for c in (*CONSOLES, *OWN_KEY_GAMES):
        r = subprocess.run([sys.executable, '-I', str(vp), str(Path(tree) / 'renderer/base'), '--fingerprint', c], capture_output=True, text=True)
        v = r.stdout.strip().splitlines()[-1] if r.stdout.strip() else ''
        if r.returncode != 0 or not re.fullmatch(r'[0-9a-f]{64}', v):
            if c in OWN_KEY_GAMES[1:]: continue   # 2.4: a tree from before SLPS25499 had its own key (then it is required only where the record names the game)
            return None
        out[c] = v
    return out

# 2.2 OWNER WAIVER PATH FOR RULE 3.11 (owner 2026-11-16: "IM FINE WITH THOSE 11 SHARING A SHARED SET AND JUST THE BT3 GVG AND UN5 SPECIALIZED ROWS BEING ADDED AND
# THE OTHER 11 GETTING A WAVER FOR INDIVIDUAL SHADER LOADING AND KEEPING 2.1 FUNCTION EXPANDED WITH THE 3 GAMES FOR 2.2"; TTT/UN5_2_2/OWNER-DECISIONS-2.2.md).
# The same shape as the 3.7 / 3.8 / 3.10 paths: valid only on a candidate, in its OWNER-DECISIONS-2.3.json while the build record holds that file's sha256, with
# HIS words naming the game (its id), the platform and the build. A waived row prints WAIVED (owner), never PASS. The games below
# must have their own rows in the first-open pass.
WAIVER_ROW = 'shaders-rule-311'
NOT_WAIVABLE = ('SLUS21678', 'SLES55605', 'NPJH50107', 'NPHG00087', 'SLPS25499')   # 2.4: owner, YYH needs its own harvest
CLASS_PLATFORMS = {'desktop': ('linux', 'windows'), 'adreno': ('android',), 'mali': ('android',)}
def waiver(cand, game, platform, build):
    """the owner's 3.11 waiver for this game, platform and build, or None"""
    if game in NOT_WAIVABLE or not cand: return None
    cand = Path(cand); recp = cand / 'BUILD-RECORD.json'; p = cand / 'OWNER-DECISIONS-2.3.json'
    try:
        rec = json.loads(recp.read_text()) if recp.is_file() else None
        if not rec or not p.is_file() or hashlib.sha256(p.read_bytes()).hexdigest() != rec.get('owner_decisions_sha256'): return None
        for e in json.loads(p.read_text()).get('exceptions', []):
            if e.get('row') != WAIVER_ROW or e.get('game') != game or e.get('platform') != platform or e.get('build') != build: continue
            q = str(e.get('quote', '')); a = str(e.get('asked', ''))
            if q.strip() and a.strip() and game in q and platform.lower() in q.lower() and build in q: return e
    except (OSError, ValueError): return None
    return None

def check_record(path, fingerprints=None, games=None, cls=None):
    """problems of a record ([] = good): format, class, current shader tables, every wanted game prepared by the pass and started with 0 compiled"""
    try: r = json.loads(Path(path).read_text())
    except (OSError, ValueError) as e: return [f'unreadable ({type(e).__name__})']
    bad = []
    if r.get('format') != FORMAT: return [f'format {r.get("format")!r}, not {FORMAT}']
    if r.get('device_class') not in CLASSES or (cls and r.get('device_class') != cls): bad.append(f'device class {r.get("device_class")!r}' + (f', not {cls}' if cls else ''))
    p = r.get('pass') or {}; st = r.get('starts') or {}
    if fingerprints is not None:
        keys = (*CONSOLES, *(k for k in OWN_KEY_GAMES if k in (games or st)))
        if any(not fingerprints.get(k) or (r.get('fingerprints') or {}).get(k) != fingerprints[k] for k in keys):
            bad.append('STALE: made with other shader tables than the tree has')
    if not isinstance(p.get('games'), dict) or not p.get('done'): bad.append('the first-open pass did not report "first-open done"')
    for g in (games or sorted(set(p.get('games') or {}) | set(st))):
        n = (p.get('games') or {}).get(g)
        if not isinstance(n, int) or n <= 0: bad.append(f'{g}: not prepared by the first-open pass'); continue
        s = st.get(g)
        if not isinstance(s, dict) or not isinstance(s.get('stored'), int): bad.append(f'{g}: no first start after the pass recorded'); continue
        if s['stored'] != 0: bad.append(f'{g}: its first start after the pass compiled {s["stored"]} pipelines (must be 0)')
    return bad

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); sub = ap.add_subparsers(dest='cmd', required=True)
    m = sub.add_parser('make'); m.add_argument('--class', dest='cls', required=True, choices=CLASSES); m.add_argument('--device', required=True); m.add_argument('--tree', required=True)
    m.add_argument('--first-open-log', required=True); m.add_argument('--start', action='append', default=[]); m.add_argument('--out', required=True)
    c = sub.add_parser('check'); c.add_argument('rec'); c.add_argument('--tree', required=True); c.add_argument('--games', default='')
    a = ap.parse_args()
    fp = tree_fingerprints(a.tree)
    if fp is None: sys.exit('the shader-table fingerprints of the tree could not be computed')
    if a.cmd == 'check':
        b = check_record(a.rec, fp, [g for g in a.games.split(',') if g] or None)
        print('ok   ' + a.rec if not b else 'FAIL ' + a.rec + ': ' + '; '.join(b)); return 1 if b else 0
    text = Path(a.first_open_log).read_text(errors='replace'); games = {g: int(n) for g, n in BUILT.findall(text)}; d = DONE.findall(text)
    starts = {}
    for s in a.start:
        g, _, log = s.partition('='); t = Path(log).read_text(errors='replace'); rows = CACHE.findall(t)
        if not rows: sys.exit(f'{log}: no "[pipes] pipeline cache ..." line (not a renderer log of a game start)')
        l, nf, stored = (int(x) for x in rows[-1]); starts[g] = dict(loaded=l, not_found=nf, stored=stored, log=Path(log).name, log_sha256=sha(log))
    rec = dict(format=FORMAT, device_class=a.cls, device=a.device, made=time.strftime('%Y-%m-%d %H:%M:%S %Z'), fingerprints=fp,
               **{'pass': dict(games=games, done=bool(d), consoles=d[-1][1] if d else '', pipelines=int(d[-1][2]) if d else 0, ms=int(d[-1][3]) if d else 0,
                               log=Path(a.first_open_log).name, log_sha256=sha(a.first_open_log))}, starts=starts)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True); Path(a.out).write_text(json.dumps(rec, indent=1, sort_keys=True) + '\n')
    b = check_record(a.out, fp); print(('ok   ' if not b else 'FAIL ') + a.out + ('' if not b else ': ' + '; '.join(b))); return 1 if b else 0

if __name__ == '__main__': sys.exit(main())
```

**Listagem — 5. renderer/base/tests/stutter_gate/quick_gate.sh — Gate de regressão de engasgos** (Bash · 31 linhas)

```bash
#!/bin/bash
# Nimbus 2.0 stutter regression gate, level a1: after any renderer or shader edit, run every front end's gate script with
# the shipped manifests on the machine's own GPU and display, in parallel; fail on ANY pipeline created after the gate.
#
#   quick_gate.sh RENDERER.so MANIFESTS_ROOT TABLE.tsv OUTDIR [JOBS]
#
# TABLE.tsv (tab-separated; '#' comments): game  script  fronts  command-template
#   (the template must use no other curly braces: they are gate_run.py placeholders; write "$var" instead of ${var})
#   command-template = the game's host command with gate_run.py placeholders {out} {work} {launch} {run} and {renderer};
#   fronts = the front ends the script exercises (the GameCube front end, agb, gecore, gscore, post, imgui, movie), for the report.
#   Example rows: the tests/stutter_gate/quick_gate.*.tsv files.
# Each row runs gate_run.py (first launch on empty caches + second launch, proof record, Vulkan-layer cross-check when the layer is
# found in $NIMBUS_VKLAYER). A CPU adapter is never used (owner 2026-11-25); the renderer refuses one.
# Exit 0 = every row PASS. The summary lists each row's mid-game counts and its proof record.
set -u
G=$(readlink -f "$1"); M=$(readlink -f "$2"); T=$(readlink -f "$3"); O=$(mkdir -p "$4" && readlink -f "$4"); J=${5:-4}
D=$(cd "$(dirname "$0")" && pwd)
run_row() {   # game script fronts template
  local g=$1 s=$2 f=$3 t=$4 r="$O/$1-$2-$(printf %s "$4" | md5sum | cut -c1-6)"   # one folder per row (several rows may share a game and script)
  local cmd; cmd=${t//\{renderer\}/$G}
  # shellcheck disable=SC2086
  python3 "$D/gate_run.py" --game "$g" --script "$s" --platform linux --renderer "$G" --manifest "$M/$g" --out "$r" \
     ${NIMBUS_VKLAYER:+--vklayer "$NIMBUS_VKLAYER"} --timeout "${QUICK_GATE_TIMEOUT:-1800}" -- bash -c "$cmd" > "$r.txt" 2>&1
  echo "$g $s [$f]: $(tail -1 "$r.txt")"
}
export -f run_row; export G M O D
grep -v '^\s*#' "$T" | grep -v '^\s*$' | while IFS=$'\t' read -r g s f t; do printf '%s\0%s\0%s\0%s\0' "$g" "$s" "$f" "$t"; done |
  xargs -0 -n 4 -P "$J" bash -c 'run_row "$0" "$1" "$2" "$3"' | tee "$O/summary.txt"
n=$(grep -c "STUTTER GATE PASS" "$O/summary.txt"); all=$(grep -c . "$O/summary.txt")
echo "QUICK STUTTER GATE: $n of $all rows PASS (records under $O)"
[ "$n" = "$all" ] && [ "$all" -gt 0 ]
```

---

*TNRP's Declassified Recomp Survival Guide*

# Parte III · Visual e som

Pacotes de texturas HD feitos a partir do próprio jogo, e o áudio e os vídeos que os acompanham.

---

<!-- Capítulo 6: Como fazer pacotes de texturas HD -->

*Capítulo 6 · Gráficos do jogo e pipeline de assets*

# Como fazer pacotes de texturas HD

Um manual de campo completo e testado em batalha para criar pacotes de texturas HD de produção para um jogo novo em folha recompilado estaticamente — da enumeração estática dos bytes da ROM/disco e da captura do alfa na GPU, passando pelos níveis em cor não pré-multiplicada e pela codificação BC7/ASTC 4×4 com todos os mips, até a verificação ao vivo durante o jogo. Construído a partir das ferramentas, das regras e das cicatrizes duramente conquistadas de 24 ports nativos lançados em quatro gerações de consoles.

GameCube · GX · Game Boy Advance · PPU · PSP · GE · PlayStation 2 · GS · 24 receitas de ports lançados · Inclui código de referência reutilizável

*Seção 01 · Primeiros princípios de engenharia*

## A ordem inegociável do pipeline e as regras dos pacotes

A maioria dos projetos de pacotes de texturas HD fracassa na primeira tarde pelo mesmo motivo: alguém liga um dumper de texturas em tempo de execução, joga algumas fases, alimenta um upscaler de IA com os PNGs que foram parar no disco e publica um zip. O resultado é um pacote impossível de manter, cuja cobertura muda a cada fase nova, cujo alfa quebra máscaras de UI ou efeitos translúcidos e cujos níveis inferiores mostram franjas pretas em volta de cada recorte.

Ao longo de 24 ports nativos entre GameCube, GBA, PSP e PlayStation 2, aprendemos a impor uma ordem rígida de seis etapas. Cada etapa cria um artefato imutável e verificado por hash antes que a próxima etapa possa começar.

*Figura 1 — O pipeline de pacotes de texturas HD em seis etapas. Pular a Etapa 01 (enumeração estática) ou a Etapa 02 (captura do alfa na GPU em execução) causa falhas silenciosas de chave e corrupção de transparência que só são descobertas depois de horas de upscaling na GPU.*

> Rótulos do diagrama: ORDEM DAS OPERAÇÕES DE PONTA A PONTA · NENHUMA ETAPA PODE PULAR A ANTERIOR · 01 · INVENTÁRIO · ROM / disco estático · Decodifique tabelas e bancos. · 0 bytes inexplicados. · Gate: ≥96.5% cob. · 02 · ALFA + CHAVES · Upload em execução · Meça o alfa na GPU · por classe e hash de chave. · Nunca chute o alfa · 03 · CLASSIFICAR · Dedup. e cadeias · UI, retrato, person., · fase, efeito, chão. · Amostras A/B julgadas · 04 · MASTERS 4x · Masters sem perdas · fp32 determinístico. · Pad borda/wrap + preench. · SHA-256 imutável · 05 · NÍVEIS + DDS · RGB não pré-mult. → pacote · Divisão RGB+A 2x/3x. · BC7 / ASTC 4×4 + mips. · Fallback RMS ≤2% · 06 · SELAR + PROVAR · Prova no jogo · texpack-seal-v2 ZIP. · Checagem de chaves na luta. · Verif. PC + 2x-lite · Regra de ouro: Dumps de jogatina NUNCA substituem a Etapa 01. Depois que a Etapa 01 existe, varreduras com save desbloqueado fecham lacunas de paleta/layout definidas em execução — toda captura remete ao inventário.

> **Regras permanentes dos pacotes de produção**
>
> 1. **A enumeração estática vem primeiro — dumps de jogatina nunca são o inventário.** Decodifique primeiro as tabelas, os arquivos e os contêineres comprimidos reais da ROM ou do disco e explique cada byte (“0 inexplicados”). Meça a cobertura como `replaced_keys / whole_static_inventory`. **Abaixo de 96.5% é reprovação.** As varreduras de jogo com save desbloqueado vêm *depois* que o inventário estático existe, apenas para resolver paletas ou layouts definidos em execução — e toda captura de varredura precisa corresponder a um registro do inventário.
> 2. **Capture o alfa real da GPU antes de fazer upscale de qualquer coisa.** Nunca presuma que a faixa de alfa de um jogo vale para outro jogo do mesmo console. Sonde o que ESTE jogo realmente faz upload para a GPU por classe e registre a regra exata junto com o inventário.
> 3. **Um único master 4× imutável; gere 3× e 2× com redimensionamento em cor não pré-multiplicada.** Nunca reconstrua masters a partir de um pacote comprimido e nunca redimensione RGBA pré-multiplicado (o que destrói o RGB oculto sob `alpha = 0`). Redimensione os canais RGB e alfa separadamente com Lanczos.
> 4. **Compressão de GPU do pacote inteiro, pré-carregada, com cadeias de mips completas.** Entregue os pacotes de PC como **BC7 (DXGI 98)** e os pacotes de Android como **ASTC 4×4 (DXGI 134)** dentro de contêineres DDS DX10 com cadeias de mips completas geradas offline — zero geração de mips sob demanda ou decodificação de PNG durante o jogo.
> 5. **A regra de exceção de 2% RMS por textura.** Cada textura comprimida é medida contra o seu master tanto em RGB quanto em alfa (`RMS ≤ 0.02`, ou seja, `PSNR ≥ 33.98 dB`; pacotes do GBA por tile usam `3%`). Se um degradê difícil ou um elemento de UI passar do limite, *apenas essa textura* sai como um DDS RGBA8 sem compressão, marcado e com todos os mips (`NPSP v3, word 56 = 1`). Nunca coloque PNGs soltos dentro de um pacote comprimido e nunca deixe uma textura difícil travar o pacote inteiro.
> 6. **Cinco entregáveis padrão + 2×-lite para portáteis.** Gere PC 2×, PC 3×, PC 4× (BC7), Android 2×-lite (ASTC 4×4) e Android completo (2×/3×/4× ASTC 4×4 mesclados). Só o pacote `-Android-2x-lite` vai para portáteis com pouca memória.

*Seção 02 · Extração e inventário estático*

## Enumeração estática, dump e contabilidade de bytes

Ao começar um jogo novo em folha, a sua primeira tarefa não é rodar um upscaler — é montar um **inventário completo e relacionável** de cada textura gravada no disco ou no cartucho. Siga o código de carregamento real do jogo (já elevado na sua recompilação estática!) de trás para frente, desde a chamada que vincula a textura, passando pela descompressão e pelas leituras de arquivos, até os offsets exatos em bytes.

**Cinco tabelas de inventário relacionáveis.** - `ranges.tsv` — Contêiner, membro, offset em bytes, tamanho gravado, tamanho decodificado, formato e finalidade. Ordene pelo offset inicial e verifique que há zero lacunas inexplicadas.
- `images.tsv` — Ocorrência, índice da imagem, tamanho nativo, tamanho gravado, pitch de linha, paleta, recorte e SHA-256 do RGBA decodificado.
- `keys.tsv` — Nome exato de busca do renderizador mapeado para o ID da imagem deduplicada, a variante de paleta e a política de fallback.
- `class.tsv` — ID da imagem mapeado para a classe de conteúdo (`ui`, `logo`, `portrait`, `skin`, `stage`, `art`, `effect`, `ground`), a cadeia de upscale, o modo de padding e a política de alfa.
- `LAYOUT.tsv` (GBA) — Caminho da folha, posição nativa 1× `(x, y)` e hash esperado do tile 8×8.

**Três visões a guardar por asset.** 1. **Bytes nativos gravados** — Os bytes exatos entregues à GPU do console antes da decodificação. Fazer hash de um PNG decodificado produz a chave errada no GC/PSP/PS2.
2. **PNG RGBA nativo decodificado** — Arte de referência para deduplicação, classificação, inspeção do alfa e upscaling.
3. **Metadados de posição e geometria** — Stride de linha, dimensões com padding, recorte de sub-retângulo dentro de um atlas e vínculos de paleta. Dois registros podem compartilhar um mesmo master visual e ainda precisar de chaves diferentes porque o pitch gravado deles é diferente.

**Deduplique duas vezes:** deduplique a arte RGBA decodificada antes do upscaling (nunca pague duas vezes tempo de GPU por pixels idênticos), mas mantenha cada chave e cada ocorrência distinta em `keys.tsv`.

### Como fazer dump e extração estática em cada console

**GameCube · gxtex, extrator estático de ISO.** Percorra os arquivos da ISO (`.act`, `.acb`, `.cdd`, `TPL`, ou pacotes próprios do disco) com um pequeno plugin por jogo em `gxtex`. Decodifique com um gêmeo em Python do decodificador de texturas do GX e confira contra um dump ao vivo em execução (`--validate`) para pegar qualquer asset construído dinamicamente ou não mapeado.

```bash
python3 -m gxtex extract --iso GAME.iso --game GAMEID   --out static/ --validate runtime_dump/ --report extract-report.json
```

**GBA · Mapa da ROM inteira (o padrão Taiketsu).** Mapeie primeiro a ROM inteira do cartucho: rastreie tabelas de ponteiros (tabelas de lutadores, tabelas de animação, fluxos de tile/mapa/paleta comprimidos em LZ77/BIOS) e classifique cada região da ROM até que todos os bytes inexplicados estejam explicados. Monte um mapa de referência 1× `NAGBMAP1` que garanta `missing=0, invalid_layout=0`, depois rode varreduras com save desbloqueado para ligar as combinações dinâmicas de paleta/OAM de volta ao inventário estático.

```bash
python3 tools/agb/agb_rom_inventory.py GAME.gba --out inv/
python3 tools/agb/agb_assets_build.py --original-root static/   --image-root static/ --scale 1 --output yardstick.nagbmap
```

**PSP · Percorredor de arquivos + conferência de chaves do renderizador.** Identifique o contêiner do UMD (arquivos AFS, um único `PACKFILE.BIN`, FPK/PRS ou tabelas de blocos do EBOOT) e decodifique o formato nativo (GIM, TIM2, RHG, RTS/RCS). Sempre confira as chaves extraídas contra a própria biblioteca C de chaves/decodificação do renderizador (`tex_decode.c` / `nge_tex_make_key`) e verifique que há zero bytes de arquivo não contabilizados.

```bash
python3 build_static.py GAME.iso static/ --ge-check libtex_decode.so
# Cross-check runtime fight keys with a miss-log probe pack:
# NIMBUS_PSP_TEX_MISS_MAX=100000
```

**PS2 · Contêiner do disco + planos de índice.** Desempacote o contêiner do disco (AFS+BPE, CVM/CCS embaralhado, FPIX/XPIX/TIM2, LGTX/EBTX ou bancos #AMT) em PNGs decodificados únicos, `keys.tsv`, e `images.tsv` (incluindo tanto as chaves da Regra B com alfa zerado quanto `key_full`). Salve planos de índice de paleta de 8 bits (`.idx.png`) quando o jogo troca CLUTs em tempo de execução, para que variantes tardias de paleta possam passar por bake sem extrair tudo de novo.

```bash
python3 build_static.py disc/ static/
# Verify static keys against live 3D gameplay upload logs
# before running GPU upscaling.
```

*Seção 03 · Identidade no momento do desenho e contrato de alfa*

## Chaves no momento do desenho, hashing e captura do alfa na GPU

Uma textura de substituição só aparece na tela se o nome do arquivo corresponder à **chave de busca exata** que o renderizador monta no momento do desenho. Sempre calcule as chaves a partir dos bytes nativos do hardware *antes* do upscaling: uma textura de `128×64` vira `512×256` em 4×, mas a chave de busca dela continua levando `128x64`.

*Figura 2 — Contratos de chave de textura no momento do desenho nas quatro famílias de consoles. Sempre calcule as chaves a partir dos bytes nativos brutos do hardware ANTES de qualquer upscaling, redimensionamento ou correção de cor.*

> Rótulos do diagrama: COMO CADA CONSOLE MONTA SUA CHAVE DE SUBSTITUIÇÃO NO MOMENTO DO DESENHO · GAMECUBE (GX · esquema tex1_) · tex1_{W}x{H}_{xxh64(base_blocks)}[_{xxh64(tlut[lo..hi])}]_{gxFmt} · Hash dos blocos em tiles completos do nível 0 (8×8 / 8×4 / 4×4, 32 B ou 64 B). · Indexado (C4/C8/C14X2): hash da fatia contígua da TLUT [min_idx .. max_idx], inclusive. · PSP (GE · KEYS-V2) · tex1_{SW}x{SH}_{xxh64(active_rows)}[_{xxh64(clut_bank)}]_{psm}[s] · Com swizzle ('s'): blocos de 16 B × 8 linhas (SW=pitch, SH=ceil8). Linear: linhas justas. · Emita fallback sem CLUT SÓ quando 2+ paletas compartilham os mesmos texels. · PLAYSTATION 2 (GS · Regra A vs Regra B) · tex1_{W}x{H}_{xxh64(payload)}[_{xxh64(clut)}]_{psm}[@{full_clut}] · Regra A: Hash da CLUT inteira. Regra B: CLUT com bytes de alfa zerados + variante @full_clut. · Ordem de busca: key@full_clut → key → fallback sem CLUT. Só DDS alinhado a blocos. · GAME BOY ADVANCE (PPU · mapa de tiles NAGBMAP1) · fnv1a64(8x8_RGBA_zero_transparent) [+ 4 vizinhos] → DDS do tile · Expanda o tile para RGBA 8×8, zere os 4 bytes onde A=0, hash de 256 B (4 espelhamentos). · Divida as folhas em DDS por tile (8·N)² para que as cadeias de mips nunca vazem entre tiles.

### Armadilhas de stride e padding no hash das chaves

Um dos bugs mais comuns ao escrever um extrator para um jogo novo é fazer hash de bytes de pixel contíguos em vez de linhas com o pitch do hardware. Suponha que uma textura linear de 8 bits tenha `13` pixels de largura com um pitch de linha de `16` bytes: há `3` bytes de padding sem uso no fim de cada linha. Se o seu extrator fizer hash de `13 × height` bytes contíguos a partir do offset 0, a linha 1 faz hash desses 3 bytes de padding e desalinha todas as linhas seguintes. Nas texturas com swizzle do PSP, o pitch de linha recebe padding até `16` bytes e a altura é arredondada para cima até um múltiplo de `8` linhas — no Ridge Racer 2, **292 de 5,445 chaves** diferiam das dimensões gravadas ingênuas exatamente por esse motivo.

### Capturando o alfa real da GPU antes do upscaling

Nunca presuma que o formato de disco de um console é igual ao seu formato de upload para a GPU. Meça o alfa nos uploads ao vivo **deste jogo** em execução, antes de queimar uma única hora de GPU fazendo upscale de masters:

- **GameCube:** O opaco é `255`. O alfa não opaco passa por upscale assim: copie o alfa para o RGB, rode o modelo e pegue o canal 0 (alfa binário recortado de novo em `128`). Os formatos GX `0–3` (I4/I8/IA4/IA8) são forçados a tons de cinza. **Correção crucial do HUD:** upscalers de IA frequentemente produzem alfa `252–254` em bordas sólidas, o que reprova testes de alfa de UI estritos com `alpha == 255` — faça o bake de `alpha ≥ 252 → 255` (`alpha_snap: 252`) no pacote.
- **GBA:** O alfa dos tiles no hardware é estritamente binário `{0, 255}` (índice de paleta 0 transparente). Verifique com uma sonda de alfa de upload em quadros ao vivo, garanta `np.isin(alpha, (0, 255))` antes da codificação e recorte o alfa em `128` depois da redução com Lanczos.
- **PSP:** *O alfa varia muito de jogo para jogo!* Alguns títulos (Tenkaichi Tag Team, Shin Budokai) fazem upload de `128` como opaco e esperam que os pacotes mantenham o alfa máximo por imagem `M = 128`. Outros (Bleach: Heat the Soul 7) gravam `0..128` no disco em paletas TIM2, trocam as entradas T8 `8–15 ↔ 16–23` em cada bloco de 32 entradas e reescalam para `min(255, a * 255 // 128)` antes do upload para a GPU (assim, os valores de disco `129..254` saturam em `255`). **Como provar isso em 2 minutos:** vincule um pequeno pacote de sonda pelo launcher com `NIMBUS_PSP_TEX_MISS_MAX=100000`, colete as chaves desenhadas ao vivo e teste regras candidatas de conversão de paleta contra essa lista de falhas até a taxa de acerto chegar a ~99.5%+.
- **PlayStation 2:** O GS usa `0x80` como opaco (`1.0`). Imponha as duas invariantes de alfa do PS2 em todo master e todo nível: **Regra (a)** nunca sobrescreva o RGB sob `orig_alpha == 0`; **Regra (b)** preserve a paridade do MSB (bit 7) `(hd_a >= 0x80) == (orig_a >= 0x80)` em todo texel.

*Figura 4 — A geometria do alfa no GS do PlayStation 2 e o contrato de bake offline implementado em ps2_fixup.py (reimplementação idêntica bit a bit da correção em tempo de execução do renderizador do PS2, para que os pacotes sejam pré-carregados com zero trabalho de CPU em execução).*

> Rótulos do diagrama: ESCALA DE ALFA DO GRAPHICS SYNTHESIZER DO PS2 (0x80 = OPACO) E REGRAS DE BAKE OFFLINE · 0x00 .. 0x7F (MSB = 0) · 0x80 .. 0xFF (MSB = 1) · 0x00 transparente · 0x01–0x7F translúcido · 0x80 = 1.0 opaco (limite do MSB do GS!) · INVARIANTES DE BAKE OFFLINE DO PS2 (ps2_fixup.py) · Regra (a) RGB com alfa 0: Nunca reescreva o RGB sob orig_alpha == 0 (restauração bilinear · a partir dos texels originais com a0=True, para as máscaras de efeito ficarem limpas). · Regra (b) Paridade do MSB: (hd_a >= 0x80) == (orig_a >= 0x80) em todo texel: · orig>=0x80 && hd<0x80 → clamp 0x80 | orig<0x80 && hd>=0x80 → clamp 0x7F · Mips: RGB ponderado pelo alfa; alfa do texel superior esquerdo com a regra MSB ativa. · Por que cruzar o MSB quebra jogos de PS2: · Muitos shaders do PS2 testam o bit 7 (AEM / alpha-test / máscara de contorno). Um desvio de · 1 LSB do upscaler de 0x80 para 0x7F fura modelos sólidos.

*Seção 04 · Preservação da arte e inferência*

## Classificação, upscaling com IA e regras de padding

Passar todas as texturas de um jogo por um único upscaler genérico ou derrete a tipografia do HUD, nítida pixel a pixel, ou deixa os personagens em cel shading com aspecto oleoso e plástico. Separe o seu inventário nativo deduplicado em classes conferidas à mão, julgue 40–150 amostras representativas em folhas de contato A/B lado a lado e fixe os pesos exatos do modelo (por SHA-256) antes de rodar o lote completo.

| Classe de conteúdo | Receita de cadeia lançada | Ferramentas e modelos externos (apenas citados) | Padding e tratamento de bordas |
|---|---|---|---|
| **UI, HUD, logos, glifos** | `pp` (4× limpo) ou `pp-checker` | PyTorch + Spandrel rodando `4x-PixelPerfectV4` | **Padding de borda (replicação)** — o padding com wrap vaza traços entre bordas opostas dos glifos! |
| **Retratos e arte do elenco** | `b50` (50% modelo + 50% vizinho mais próximo 4×) | `4xHDCube4Compact` (PyTorch + Spandrel) | Padding de borda; preserva a espessura do traço desenhado à mão sem suavizar demais. |
| **Personagens, fases, arte, efeitos** | `b18s` (0.823 modelo + 0.177 orig., alfa suave) | `4xHDCube4Compact` (sprites do GBA: `pp60rb40` + B18) | Padding automático por eixo (wrap em texturas que se repetem, borda em recortes); preenchimento de RGB obrigatório sob os recortes. |
| **Chão e superfícies naturais** | `gtav` (blend de 0.823 do modelo) | `4xTextures_GTAV_rgt-s_dither` (fundos do GBA: `dd-usv2` + B18) | Padding com wrap de `min(16, axis)` para que tiles de chão contínuos nunca mostrem emendas nas bordas dos blocos. |
| **Rampas toon e arte de execução** | **Excluir (passagem direta 1×)** | Nenhum — deixe os texels originais 1× do hardware servirem | Rampas toon 1D (ex.: 876 rampas no BT3, 17 no UN5) e faixas/textos tingidos em execução nunca pertencem a pacotes estáticos. |

> **Upscaling determinístico em várias GPUs e preenchimento de cor em recortes**
>
> Use inferência em tiles (tiles com miolo de `256 px` e com `32 px` de contexto de sobreposição; reduza o miolo pela metade até `32` em caso de OOM), `fp32` determinístico (semente 0), e verifique uma amostra compartilhada entre as GPUs antes de dividir uma execução entre elas — as nossas partes na RTX 5070 e na RTX 2080 SUPER bateram dentro de `≤ 1/255` por canal. Sempre espalhe as cores visíveis das bordas sob os pixels transparentes em folhagens e decalques recortados antes do upscaling: no Ridge Racer 2, pular o preenchimento de cor nos recortes deslocou as bordas de alfa das setas da pista em `+2.56 px`; adicionar o preenchimento por vazamento de cor reduziu o deslocamento para `-0.41 px`.
>
> *As ferramentas de terceiros citadas acima (PyTorch, Spandrel, Pillow, NumPy, pesos de modelo Real-ESRGAN/ESRGAN, codificadores Compressonator/BC7 e astcenc) são ferramentas externas — o código-fonte delas nunca é reproduzido aqui.*

*Seção 05 · Níveis e empacotamento com compressão de GPU*

## Níveis em cor não pré-multiplicada, divisão de tiles do GBA e empacotamento DDS

Depois que os seus masters 4× passarem na validação e os hashes SHA-256 deles estiverem registrados, gere os níveis inferiores (`3×` e `2×`) a partir dos masters 4× — nunca de um zip comprimido antigo nem de um WebP com perdas. No GameCube, no PSP e no PS2, nunca chame diretamente o `RGBA.resize()` do Pillow: separe `RGB` e `A` em canais separados primeiro, para que o RGB oculto sob `alpha = 0` sobreviva intacto.

*Figura 3 — Redimensionamento em cor não pré-multiplicada com canais separados vs redimensionamento de RGBA pré-multiplicado. Essa única correção reparou o RGB oculto em 4,104 masters do Budokai, 6,079 masters do Budokai 2, 1,812 masters do Sagas e 25,690 masters do Taiketsu.*

> Rótulos do diagrama: POR QUE NÍVEIS INFERIORES REDIMENSIONAM RGB E ALFA À PARTE (“REPARO NÃO PRÉ-MULTIPLICADO”) · ✗ ERRADO: Pillow RGBA.resize((2W, 2H), LANCZOS) · O Pillow pré-multiplica RGB × alfa internamente antes de reamostrar: · Borda do master 4x · RGB=(255,210,80) · A=0 (RGB oculto) · → · Pré-multiplicação · RGB × 0 = (0,0,0) · → · Saída 2x / 3x · Franja preta! · O RGB oculto sob A=0 vira preto; a filtragem bilinear e os · shaders que leem RGB independente do alfa mostram emendas escuras e perda de cor. · ✓ CERTO: separar canais → redimensionar à parte → juntar · Preserve o RGB não pré-multiplicado e a política exata de alfa (repair.py): · rgb = im.convert('RGB') · .resize(sz, LANCZOS) · + · a = im.getchannel('A') · .resize(sz, LANCZOS) · → · putalpha · Limpo! · O RGB oculto sobrevive intacto; o alfa binário é recortado em 128 quando preciso; · verificado exigindo 100% de concordância byte a byte do canal alfa no reparo.

### Isolamento por tile no GBA e preenchimento do RGB oculto

No Game Boy Advance, codificar folhas inteiras de sprites ou de fundos como BC7/ASTC faz tiles 8×8 vizinhos vazarem uns nos outros através dos níveis de mip e das fronteiras dos blocos 4×4. Em vez disso, o `gba_tile_split.py` recorta cada tile `(8·N)²` referenciado da sua folha, faz o bake de qualquer curva de LUT de cor de 5 bits linear por partes (`lut_id`) offline, verifica que o alfa é estritamente binário `{0, 255}` e deduplica pelo SHA-256 dos pixels após o bake; depois, preenche cada texel `alpha = 0` com o RGB do texel visível mais próximo dentro do **mesmo bloco 4×4** para que o codificador de blocos não desperdice nenhum bitrate ajustando o ruído de ringing do Lanczos.

*Figura 5 — Por que os pacotes do GBA dividem as folhas em texturas DDS por tile e preenchem os texels transparentes com o RGB visível mais próximo do mesmo bloco (gba_tile_split.py) antes da compressão BC7 / ASTC 4×4.*

> Rótulos do diagrama: PACOTES DE TILES DA REGRA 3.8 DO GBA: ISOLANDO TILES 8×8 E PREENCHENDO RGB OCULTO PARA BC7/ASTC · 1. Folha master (4× = 32 px/tile) · Tile A · Tile B · Tile C · Tile D · Codificar folhas inteiras · deixa os mips menores · vazarem o Tile B no Tile A · através de blocos 4×4. · → · 2. gba_tile_split.py (DDS por tile) · • Recorta o tile (8·N)² exato da folha · • Bake da curva LUT de cor (lut_id → 0) · • Garante alfa binário {0, 255} · • Dedup. por pixels após bake (SHA-256) · tiles/<hh>/<hash16>.dds + map.nagbmap · Cada tile tem a sua própria cadeia de mips completa e isolada. · → · 3. RGB oculto do vizinho no bloco 4×4 · A=0 recebe o RGB do bloco · Texels com A=0 herdam o RGB · do texel com A>0 mais próximo · no MESMO bloco 4×4. · Zero mudança em pixels visíveis; · elimina o desperdício no BC7/ASTC!

### Formato DDS DX10 final e fallback de 2% por textura

Os quatro consoles compartilham um único contêiner DDS DX10 final, gerado por `texpack.py` + `texpack_codec` (wrapper C++ compilado sobre codificadores BC7/ASTC). Cada textura leva uma cadeia de mips completa até `1×1` (RGB ponderado pelo alfa; alfa do canto superior esquerdo para a regra MSB do PS2, alfa médio nos demais) e metadados NPSP nas palavras reservadas do cabeçalho `32..68` (alfa máximo após o bake, magic `0x5053504E`, versão `2` comprimido / `3` exceção original, dimensões lógicas, alfa máximo/mínimo decodificado medido e flags de bake do PS2).

*Figura 6 — O contrato do DDS DX10 final e o gate de exceção de 2% RMS por textura. Um degradê difícil ou uma faixa de UI cai sozinho no fallback como DDS RGBA8 marcado com todos os mips, sem nunca segurar nem inchar o resto do pacote.*

> Rótulos do diagrama: GATE DE QUALIDADE POR TEXTURA E CONTRATO DO DDS DX10 FINAL (texpack.py) · PNG do nível + bake · • GC: alfa≥252 → 255 · • PS2: hd_fix + MSB · • Cadeia de mips completa · Comprimir + medir · PC: BC7 (DXGI 98, q=2) · Android: ASTC 4×4 (134) · Confere decode U8 + FP16 · Gate por textura · RMS de RGB ≤ 2% (≥33.98 dB) · RMS de alfa ≤ 2% · e W%4==0, H%4==0* · PASSA · Sai como DDS DX10 comprimido · NPSP v2 · word56=0 · DXGI 98 or 134 · FALHA · Sai como DDS marcado com pixels originais · NPSP v3 · word56=1 · RGBA8 (DXGI 28) · SÓ esta textura cai no fallback; nunca PNG. · *Texturas não alinhadas a 4×4 no GC/PS2/GBA saem como DDS marcado com pixels originais (“block alignment”), contadas à parte das exceções de qualidade de 2% RMS.

```bash
# 1. Build the C++ BC7/ASTC codec helper once:
cmake -S tools/texpack -B build-texpack -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-texpack

# 2. Encode one tier (resumable via textures.jsonl):
python3 tools/texpack/texpack.py build masters-4x.zip   --output out/pc-4x --report rep/pc-4x   --format bc7 --quality 2 --codec build-texpack/texpack_codec   --profile gc --tier 4 --jobs 8 --resume

# 3. For Android ASTC 4x4 (measures both U8 and FP16 Vulkan decode against 2% RMS):
python3 tools/texpack/texpack.py build masters-4x.zip   --output out/android-2x --report rep/android-2x   --format astc4 --quality 60 --codec build-texpack/texpack_codec   --profile gc --tier 2 --jobs 8 --resume

# 4. Seal reproducibly and package as a 1980-01-01 stored ZIP:
python3 tools/texpack/texpack_seal.py out/pc-4x rep/pc-4x
python3 tools/texpack/texpack_dist.py dist/GameHD-PC-4x.zip out/pc-4x GameHD
```

*Seção 06 · Reprodutibilidade e prova ao vivo*

## Selagem reproduzível, cobertura e prova ao vivo

Um zip que termina de ser gerado *não* é prova de que o pacote funciona. Todo pacote precisa passar por quatro verificações objetivas antes de ser publicado:

1. **Selagem determinística e readback (`texpack_seal.py` + `texpack_dist.py`):** Todo DDS no disco precisa bater com o `output_sha256` do seu journal. Remova todos os campos que dependem da execução (`generated`, `host`, `elapsed_seconds`, caminhos locais) para `seal.json`, carimbe `"sealed": "texpack-seal-v2"`, verifique se `"game"` e `"keys_version"` aparecem dentro dos primeiros 16 KB do `manifest.json` (para que o scanner rápido do launcher os encontre), grave membros `ZIP_STORED` ordenados com timestamp fixo `1980-01-01 00:00:00` e modo `0644`, e depois leia o zip inteiro de volta, byte a byte. As mesmas entradas produzem exatamente o mesmo SHA-256 em qualquer máquina, em qualquer dia.
2. **Verificação pacote-vs-masters e do carregador de chaves:** Verifique que cada chave de saída remete ao master original registrado (isso pega variantes de paleta erradas que compartilham uma chave — como aconteceu em 6 texturas do Tenkaichi 3) e rode a verificação real do carregador C++ contra o zip extraído (100% das buscas positivas acertam, 100% das sondas negativas falham).
3. **Cobertura estática do inventário inteiro (≥ 96.5%):** Calcule `replaced_in_pack / static_inventory_total` e informe os dois números explicitamente. Confira contra chaves registradas em uma luta ou corrida real (ex.: 334/334 chaves estáticas de corrida no Ridge Racer 2; 99.517% de taxa de acerto em desenhos reservados no Taiketsu).
4. **Prova real no launcher (PC + Android 2×-lite):** Nunca teste por variável de ambiente nem por inicialização direta do host (isso esconde links quebrados no manifesto do launcher!). Vincule o zip pela interface real do launcher, comece uma luta ou corrida real (menus não são prova), confirme zero trabalho de textura HD sob demanda na thread do renderizador e inspecione visualmente as bordas da UI, os recortes de alfa e os trajes tanto no PC quanto em um portátil Android rodando `-Android-2x-lite`.

*Seção 07 · Manual de sobrevivência*

## 14 armadilhas com cicatrizes de batalha que quebram pacotes de texturas

Cada armadilha abaixo aconteceu de verdade durante as nossas produções dos 24 jogos e custou horas reais antes de virar uma verificação automática. Leia esta lista antes de começar o seu primeiro upscale.

- **1. Dumps de jogatina disfarçados de extração** *(GBA / TriBA)* Fazer dump de texturas durante o jogo deixa de fora salas não visitadas, trajes alternativos e fases de chefe — a contagem cresce a cada execução (+5,570 de uma única demo ociosa!) sem denominador. Sempre monte primeiro o inventário estático da ROM/disco (cobertura ≥96.5%).

- **2. Copiar a regra de alfa de outro jogo** *(Bleach vs Tag Team)* O Tag Team faz upload de 128 como opaco, então o pacote dele mantém 128. O Bleach grava 128 no disco, mas reescala com `min(255, a*255//128)` antes do upload para a GPU. Aplicar a regra de 128 do Tag Team ao Bleach deixou os personagens semitransparentes e quebrou todas as chaves de paleta.

- **3. Redimensionamento pré-multiplicado apagando o RGB oculto** *(GC e GBA)* O `Image.resize()` padrão em RGBA pré-multiplica pelo alfa, deixando preto o RGB oculto sob `A=0` e criando franjas escuras nos níveis inferiores. Sempre separe os canais RGB e L (alfa) e redimensione-os à parte (`repair.py`).

- **4. Alfa 252–254 do upscaler reprovando no teste de alfa da UI** *(Budokai 1)* Upscalers neurais deixam 252–254 em bordas opacas. Shaders de UI do GameCube que testam `alpha == 255` descartam esses pixels, abrindo buracos serrilhados. Faça o bake de `alpha ≥ 252 → 255` via `alpha_snap: 252` no perfil de pacote do GC.

- **5. Padding com wrap vazando entre bordas de glifos** *(Tag Team)* O padding com wrap funciona para tiles de chão contínuos, mas em glifos de texto e ícones de HUD ele copia traços da borda direita para a borda esquerda. Sempre use padding de replicação/borda para UI, logos, retratos e glifos.

- **6. Largura/altura gravada ≠ tamanho da chave no renderizador** *(RR2 e Another Road)* Texturas do PSP que não são potência de dois fazem padding do pitch de linha até 16 B e da altura até 8 linhas. Fazer hash dos tamanhos gravados ingênuos perdeu 292 chaves no Ridge Racer 2 e 218 no Another Road. Confira as chaves com a própria função de chave do renderizador.

- **7. Falta de vazamento de cor sob o alfa recortado** *(Ridge Racer 2)* Recortes de folhagem e de setas da pista com RGB preto sob `A=0` deslocam as bordas quando passam por upscale e mipmapping (`+2.56 px` de deslocamento de borda). Espalhar o RGB visível sob os texels transparentes reduziu o deslocamento para `-0.41 px`.

- **8. Corte rígido do alfa suave em 128** *(Tag Team)* O blend B18 padrão aplicava limiar ao alfa em 128, destroçando degradês suaves de fumaça, aura e brilho. Reserve os cortes rígidos de alfa só para os tiles do GBA com alfa binário; use o `b18s` de alfa suave no PSP e no PS2.

- **9. Excesso de fallbacks sem CLUT no PSP** *(Pipeline do PSP)* Só escreva uma chave de fallback sem paleta quando *duas ou mais paletas* compartilham exatamente os mesmos texels. Adicionar fallbacks a texturas de paleta única mascara bugs de paleta e causa trocas de traje erradas.

- **10. Cruzamento do bit 7 (MSB) do alfa no PS2 e RGB com A=0** *(IW, SDBZ, BT3, UN5)* Um desvio de 1 LSB do upscaler de `0x80` para `0x7F` inverte o bit 7 do GS e fura modelos ou quebra as passadas de contorno. Faça o bake do `ps2_fixup.hd_fix` offline e refine os blocos cujo decode BC7/ASTC cruza `0x80`.

- **11. Vazamento de mip nas folhas do GBA e ringing do BC7** *(SABA e KirBA)* Folhas de sprites comprimidas vazam tiles 8×8 vizinhos a partir do mip 1+. Divida as folhas em texturas DDS isoladas por tile (`gba_tile_split.py`) e preencha os texels `A=0` com o RGB visível mais próximo do mesmo bloco 4×4.

- **12. Tratar a regra dos 2% como reprovação do pacote inteiro** *(Shin Budokai)* Ter 186 texturas acima de 2% RMS NÃO reprova o pacote — essas 186 saem como exceções DDS RGBA8 sem compressão e marcadas, enquanto os ~90% restantes continuam comprimidos. Informe a contagem de exceções; nunca afrouxe a regra nem reprove o pacote inteiro.

- **13. Reconstruir masters a partir de pacotes ou WebP** *(SSW, BT3, UN5)* Reconstruir masters 4× a partir de um nível inferior ou de WebP com perdas bateu com só 1 de 346 imagens no Supersonic Warriors. Os masters são fontes sagradas, sem perdas e fixadas por hash; gere sempre cada nível e cada DDS diretamente dos masters originais.

- **14. Passar tamanhos não alinhados a 4×4 para codecs de GPU** *(GC e PS2)* O WebGPU e o carregador do PS2 rejeitam dimensões de bloco com padding em texturas cuja largura ou altura lógica não é múltipla de 4. Encaminhe automaticamente as texturas de nível 0 não alinhadas para DDS RGBA8 marcado com pixels originais (`block alignment`).

*Seção 08 · Referência de campo dos 24 ports nativos*

## Matriz de referência de campo dos pacotes de texturas dos 24 jogos

Antes de projetar um pipeline para um jogo novo, encontre abaixo o título lançado mais parecido com o seu (mesmo console e, depois, mesma família de arquivo/contêiner ou mesmo comportamento de alfa) e adote as configurações e as lições já comprovadas dele.

### GameCube · 3 ports lançados (GD7E70 · GZ3E70 · GZEE70)

| Console | Jogo e ID | Fonte estática e escala | Contrato de chave | Contrato de alfa | Receita de modelo e lição principal |
|---|---|---|---|---|---|
| [GameCube] | **DBZ: Budokai**GD7E70 | ISO estática (.act/.acb/.cdd/TPL; 5,281 únicas) | `tex1_ + TLUT [lo..hi]` | Opaco 255 + snap ≥252; níveis RGB não pré-multiplicados | 4xHDCube4Compact (fp16); alfa do HUD 252–254 corrigido e 4,104 masters com RGB oculto reparados |
| [GameCube] | **DBZ: Budokai 2**GZ3E70 | ISO estática (.act/.acb/.cdd; 6,677 únicas) | `tex1_ + TLUT [lo..hi]` | Opaco 255 + snap ≥252; níveis RGB não pré-multiplicados | 4xHDCube4Compact; 6,079 masters com RGB oculto reparados por Lanczos com canais separados |
| [GameCube] | **DBZ: Sagas**GZEE70 | Arquivo estático do disco + união com execução (4,167 únicas) | `tex1_ + TLUT [lo..hi]` | Opaco 255 + snap ≥252; níveis RGB não pré-multiplicados | 4xHDCube4Compact (tile 256+32, wrap-pad 16); pacotes BC7 e ASTC 4×4 |

### Game Boy Advance · 10 ports lançados (2 TNRP · 3 SABA · 2 KirBA · 3 TriBA)

| Console | Jogo e ID | Fonte estática e escala | Contrato de chave | Contrato de alfa | Receita de modelo e lição principal |
|---|---|---|---|---|---|
| [GBA] | **DBZ: Taiketsu (modelo)**BDBE70 | Mapa estático da ROM inteira + tabela de animação @0x6fc9c0 + varreduras | `8×8 RGBA FNV-1a (A=0 zeroed) · NAGBMAP1` | Binário {0,255}; reparo RGB não pré-multiplicado (25,690 masters) | Padrão GBA: contabilidade de bytes da ROM, levantamento de desenhos reservados 99.517%, blend B18 0.823 |
| [GBA] | **DBZ: Supersonic Warriors**AZJE70 | Tabela estática de lutadores @0x608004 + LZ77 + dumps | `8×8 RGBA FNV-1a · NAGBMAP1 (23,456 char)` | Binário {0,255}; níveis RGB não pré-multiplicados | Cadeias por classe (pp, pp-checker, hdcube-blend, gtav); sem blend B18 |
| [GBA] | **Sonic Advance**ASOE78 | Inventário estático da ROM (68,441 tiles, limite de 96.75%) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binário {0,255} verificado por sonda em execução | spr: pp60rb40+B18; bg/metatiles: dd-usv2+B18; DDS por tile + RGB oculto do vizinho mais próximo |
| [GBA] | **Sonic Advance 2**A2NE78 | Inventário estático da ROM (120,015 tiles, limite de 98.11%) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binário {0,255} verificado por sonda em execução | 11,328 folhas mescladas; 5 unidades single-pak com index.tsv próprio; sample40 pré-aprovado |
| [GBA] | **Sonic Advance 3**B3SE78 | Inventário estático da ROM (121,937 tiles, limite de 98.37%) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binário {0,255} verificado por sonda em execução | 16,080 arquivos mesclados (9,677 spr / 6,403 bg); cobertura de pacote de 98.27% |
| [GBA] | **Kirby: Amazing Mirror**B8KE01 | Inventário estático da ROM (143,272 não uniformes) + varreduras | `8×8 RGBA FNV-1a + 364 4-neighbor contexts` | Binário {0,255} (verificado com agb_alpha_probe) | Pegou bug de contagem da máscara de carga de 11 bits; 820,348 entradas de tile simples + 364 com contexto |
| [GBA] | **Kirby: Nightmare in Dream Land**A7KE01 | Inventário estático da ROM (124,514 tiles, 96.67% posicionados) | `8×8 RGBA FNV-1a + 635 4-neighbor contexts` | Binário {0,255} (alfa de upload auditado) | 33 fluxos single-pak separados; trilhos procedurais de Air Grind excluídos explicitamente |
| [GBA] | **Zelda: A Link to the Past**AZLE01 | Pacote antigo de folhas do GBA (as lições levaram à regra estática) | `8×8 RGBA FNV-1a · NAGBMAP1 + LUT curve` | Binário {0,255}; LUT de cor do ALTTP com bake | Ensinou por que a extração por jogatina não se estabiliza — originou a regra de inventário estático ≥96.5% |
| [GBA] | **Zelda: Four Swords**AZLE01 | Cartucho AZLE01 compartilhado (rota multijogador separada) | `8×8 RGBA FNV-1a · NAGBMAP1 + FS LUT` | Binário {0,255}; LUT de cor FS_TMC com bake | Cartucho multijogo exige contabilidade de rotas separada e dedupe de tiles com LUT após bake |
| [GBA] | **Zelda: The Minish Cap**BZME01 | Pacote antigo de folhas do GBA (em par com ALTTP/FS) | `8×8 RGBA FNV-1a · NAGBMAP1 + TMC LUT` | Binário {0,255}; LUTs FS_TMC_DARK/BRIGHT | Demonstrou o bake de LUT de cor de 5 bits linear por partes antes da compressão em blocos |

### PlayStation Portable · 6 ports lançados

| Console | Jogo e ID | Fonte estática e escala | Contrato de chave | Contrato de alfa | Receita de modelo e lição principal |
|---|---|---|---|---|---|
| [PSP] | **Gundam vs. Gundam NEXT PLUS (modelo)**NPJH50107 | 4 AFS → XOR por palavra → .pzz → GIM (3,456 únicas, 0 falhas) | `KEYS-V2 swizzled 16×8 pitch (0 fallbacks)` | 0..255 completo (M=255; nunca 0x80) | Padrão PSP 2.2/2.4: C1 + chão gtav_b18s; BC7/ASTC pré-carregado; 37/3,453 exc. de 2% |
| [PSP] | **Bleach: Heat the Soul 7**NPHG00087 | 707 FPK → PRS → TIM2/TTD (3,580 únicas, 0 não contab.) | `KEYS-V2 tight linear rows + GE palette banks` | Disco 0..128 → GE min(255, a*255//128) + troca T8 | Ensinou a lição nº 1 sobre alfa: meça primeiro o upload ao vivo para a GPU com um pacote de sonda de log de falhas |
| [PSP] | **DBZ: Tenkaichi Tag Team**ULUS10537 | PACKFILE.BIN único (14,097 entradas, 71,391 zlib) | `KEYS-V2 level-0 TSIZE; multi-palette fallback` | M por imagem mantido (muitos 128 opacos); b18s suave | Ensinou o b18s de alfa suave (não o corte rígido em 128) e o padding de borda em faixas de glifos |
| [PSP] | **DBZ: Shin Budokai**ULUS10081 | 5 AFS → bancos #AMT + EBOOT (1,524 únicas) | `KEYS-V2 stride×padded rows (9 fallbacks)` | M por imagem do Tag Team mantido (b18s suave) | Ensinou a regra de 2% por textura (186 exceções informadas, nunca tratadas como reprovação do pacote) |
| [PSP] | **DBZ: Shin Budokai Another Road**ULUS10234 | 8 AFS → bancos #AMB/#AMT (2,431 únicas, 0 não contab.) | `KEYS-V2 stride×padded rows (32 fallbacks)` | M por imagem do Tag Team mantido (b18s suave) | Pegou cedo 218 chaves com stride errado; provou 99.54% de acertos em desenhos ao vivo via canonicalizador |
| [PSP] | **Ridge Racer 2**UCES00422 | Tabela de blocos do EBOOT → RRP.DAT byte-LZ → .RTS/.RCS | `KEYS-V2 padded pitch & ceil-8 height (5,445)` | M por imagem mantido; preenchimento de RGB obrigatório nos recortes | 292 chaves NPOT diferiam do tamanho gravado; o preenchimento de cor nos recortes eliminou o deslocamento de borda |

### PlayStation 2 · 5 ports lançados

| Console | Jogo e ID | Fonte estática e escala | Contrato de chave | Contrato de alfa | Receita de modelo e lição principal |
|---|---|---|---|---|---|
| [PS2] | **Ultimate Ninja 5 (modelo)**SLES55605 | DATA.CVM embaralhado → gzip → CCS (9,962 únicas) | `KEYS-V2 Rule B (alpha-0 CLUT) + @fullclut` | ps2-un5: msb=2, own_alpha, a0=off; 0x80 opaco | Modelo PS2 2.2/2.4: bake hd_fix offline, 17 rampas puladas, zips reproduzíveis byte a byte |
| [PS2] | **Yu Yu Hakusho Forever**SLPS25499 | DATA.DAT (839 entradas) → LZ LGTX/EBTX (2,682 únicas) | `KEYS-V2 Rule A (full CLUT, 2,625 keys)` | Regras (a) e (b) do PS2; 0x80 opaco | Verificação ao vivo em luta 3D (1,901 quadros / 591,759 desenhos de textura com upload) |
| [PS2] | **DBZ: Budokai Tenkaichi 3**SLUS21678 | AFS + BPE → TexFile/TexEntry (13,225 únicas, 0 não contab.) | `KEYS-V2 Rule B (876 toon ramps pass-through)` | ps2-bt3: msb=2 + own_alpha dentro de ±8, a0=off | 6 bugs de paleta com chave compartilhada pegos pela verificação pacote-vs-masters; entre GPUs ≤1/255 |
| [PS2] | **DBZ: Infinite World**SLUS21842 | Bancos #AMT USR do disco (2,788 bancos, 8,465 únicas) | `KEYS-V2 Rule A + 106 CLUT-free fallbacks` | ps2-iw: msb=1 + a0=on (7,427 texturas com clamp) | 1,086 texturas com alfa 0 em todos os texels preservadas; 4,722 originais recortados tratados sem problemas |
| [PS2] | **Super Dragon Ball Z**SLUS21442 | Cifra GAME.DAT / INFO.DAT → FPIX/XPIX/TIM2 (1,443) | `KEYS-V2 Rule A + 5 CLUT-free fallbacks` | ps2-sdbz: regras (a) e (b), msb=1 + a0=on (579) | Primeiro pacote de PS2 com bake limpo das regras (a) e (b); o validador aceita o valor de clamp 0x7F |

*Seção 09 · Código completo e reutilizável do kit de ferramentas Nimbus*

## Módulos de referência reutilizáveis (linha a linha, em ordem de leitura)

Abaixo está o kit de ferramentas Nimbus reutilizável, completo e autocontido, necessário para fazer hash de chaves, gerar níveis em cor não pré-multiplicada, dividir tiles do GBA, fazer o bake das correções do GS do PS2, validar pacotes DDS DX10 com o gate de 2% RMS por textura e selar zips de lançamento reproduzíveis para um **jogo novo em folha** nos quatro consoles. Dependências de terceiros (`numpy`, `Pillow`, codificadores BC7/ASTC) são citadas, nunca reproduzidas; todos os caminhos específicos de jogo são parametrizados.

**Listagem — 1. xxh64.py — Hasher de chaves XXH64 em Python puro (semente 0)** (Python 3 · 26 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""XXH64 (seed 0 by default) in plain Python, for checking small inputs (palettes) offline. Written from the published XXH64 algorithm
(the xxHash specification); checked in tests against the specification's test vectors."""
M = (1 << 64) - 1
P1, P2, P3, P4, P5 = 0x9E3779B185EBCA87, 0xC2B2AE3D27D4EB4F, 0x165667B19E3779F9, 0x85EBCA77C2B2AE63, 0x27D4EB2F165667C5
def _rotl(x, r): return ((x << r) | (x >> (64 - r))) & M
def _round(acc, lane): acc = (acc + lane * P2) & M; acc = _rotl(acc, 31); return (acc * P1) & M
def _merge(acc, v): acc ^= _round(0, v); return (acc * P1 + P4) & M
def xxh64(data, seed=0):
    b = bytes(data); n = len(b); i = 0
    if n >= 32:
        v1, v2, v3, v4 = (seed + P1 + P2) & M, (seed + P2) & M, seed & M, (seed - P1) & M
        while i + 32 <= n:
            v1 = _round(v1, int.from_bytes(b[i:i + 8], 'little')); v2 = _round(v2, int.from_bytes(b[i + 8:i + 16], 'little'))
            v3 = _round(v3, int.from_bytes(b[i + 16:i + 24], 'little')); v4 = _round(v4, int.from_bytes(b[i + 24:i + 32], 'little')); i += 32
        h = (_rotl(v1, 1) + _rotl(v2, 7) + _rotl(v3, 12) + _rotl(v4, 18)) & M
        for v in (v1, v2, v3, v4): h = _merge(h, v)
    else: h = (seed + P5) & M
    h = (h + n) & M
    while i + 8 <= n: h ^= _round(0, int.from_bytes(b[i:i + 8], 'little')); h = (_rotl(h, 27) * P1 + P4) & M; i += 8
    if i + 4 <= n: h ^= (int.from_bytes(b[i:i + 4], 'little') * P1) & M; h = (_rotl(h, 23) * P2 + P3) & M; i += 4
    while i < n: h ^= (b[i] * P5) & M; h = (_rotl(h, 11) * P1) & M; i += 1
    h ^= h >> 33; h = (h * P2) & M; h ^= h >> 29; h = (h * P3) & M; h ^= h >> 32
    return h
def hexdigest(data, seed=0): return '%016x' % xxh64(data, seed)
```

**Listagem — 2. gx.py — Tamanho de blocos do GX no GameCube, faixa contígua da TLUT e nomes de chave tex1_** (Python 3 · 88 linhas)

```python
"""GX texture format facts, buffer-size rules, and the tex1_ naming used by the GXRuntime renderer's texture dump
(gxcore_draw.cpp sagas_texture_dump / texture_replacement.cpp compute_referenced_tlut_hash)."""
from .xxh64 import xxh64

I4, I8, IA4, IA8, RGB565, RGB5A3, RGBA8, C4, C8, C14X2, CMPR = 0, 1, 2, 3, 4, 5, 6, 8, 9, 10, 14
TL_IA8, TL_RGB565, TL_RGB5A3 = 0, 1, 2

FORMAT_NAMES = {I4: 'I4', I8: 'I8', IA4: 'IA4', IA8: 'IA8', RGB565: 'RGB565', RGB5A3: 'RGB5A3', RGBA8: 'RGBA8',
                C4: 'C4', C8: 'C8', C14X2: 'C14X2', CMPR: 'CMPR'}
TLUT_NAMES = {TL_IA8: 'IA8', TL_RGB565: 'RGB565', TL_RGB5A3: 'RGB5A3'}

# (block width, block height) in texels; every block is 32 bytes except RGBA8 (64)
BLOCK = {I4: (8, 8), C4: (8, 8), CMPR: (8, 8),
         I8: (8, 4), IA4: (8, 4), C8: (8, 4),
         IA8: (4, 4), RGB565: (4, 4), RGB5A3: (4, 4), RGBA8: (4, 4), C14X2: (4, 4)}

def is_ci(fmt):
    return fmt in (C4, C8, C14X2)

def tex_buffer_size(w, h, fmt, mips=False, max_lod=0):
    """GXGetTexBufferSize."""
    bw, bh = BLOCK.get(fmt, (1, 1))
    bits = 64 if fmt == RGBA8 else 32
    if not mips:
        return bits * ((w + bw - 1) // bw) * ((h + bh - 1) // bh)
    total = 0
    while max_lod:
        total += bits * ((w + bw - 1) // bw) * ((h + bh - 1) // bh)
        if w == 1 and h == 1:
            return total
        w = 1 if w < 2 else w // 2
        h = 1 if h < 2 else h // 2
        max_lod -= 1
    return total

def referenced_range(fmt, base):
    """(lo, hi) palette indices referenced by the base-level bytes, or None (lo > hi)."""
    if fmt == C4:
        if not base:
            return None
        lo = min(min(b & 0xF, b >> 4) for b in set(base))
        hi = max(max(b & 0xF, b >> 4) for b in set(base))
    elif fmt == C8:
        if not base:
            return None
        lo, hi = min(base), max(base)
    else:
        vals = [((base[i] << 8) | base[i + 1]) & 0x3FFF for i in range(0, len(base) - 1, 2)]
        if not vals:
            return None
        lo, hi = min(vals), max(vals)
    return (lo, hi) if lo <= hi else None

def texture_name(w, h, fmt, data, tlut=None, ext='png'):
    """Renderer dump name for a texture, or None when the renderer would not dump it (CI without enough TLUT).
    data: texel bytes starting at the base level (may extend past it); tlut: palette bytes from the TLUT
    address on (as much as is available)."""
    base = bytes(data[:tex_buffer_size(w, h, fmt)])
    th = xxh64(base)
    if is_ci(fmt):
        if tlut is None:
            return None
        r = referenced_range(fmt, base)
        if r is None:
            return None
        lo, hi = r
        if 2 * (hi + 1) > len(tlut):
            return None
        lh = xxh64(bytes(tlut[2 * lo:2 * (hi + 1)]))
        return f'tex1_{w}x{h}_{th:016x}_{lh:016x}_{fmt}.{ext}'
    return f'tex1_{w}x{h}_{th:016x}_{fmt}.{ext}'

def parse_name(name):
    """tex1_ name -> dict(w, h, texhash, tluthash|None, fmt) or None."""
    stem = name.rsplit('/', 1)[-1].split('.', 1)[0]
    p = stem.split('_')
    if len(p) not in (4, 5) or p[0] != 'tex1':
        return None
    try:
        w, h = (int(v) for v in p[1].split('x'))
        return {'w': w, 'h': h, 'texhash': p[2], 'tluthash': p[3] if len(p) == 5 else None, 'fmt': int(p[-1])}
    except ValueError:
        return None
```

**Listagem — 3. repair.py — Geração de níveis inferiores em cor não pré-multiplicada com alfa separado (4x → 3x / 2x)** (Python 3 · 185 linhas)

```python
#!/usr/bin/env python3
"""Rebuild lower GX texture tiers without alpha-premultiplying their RGB.

Sources are read only. Candidate packs are immutable: masters and unchanged
lower images are hardlinks, never opened for writing. Never edit them in place.
"""
import argparse
from concurrent.futures import ProcessPoolExecutor
import hashlib
from io import BytesIO
import json
import os
from pathlib import Path
import re
import shutil
import sys
import time

import numpy as np
from PIL import Image, __version__ as pillow_version

def sha(data):
    return hashlib.sha256(data).hexdigest

def read_image(path):
    before = path.stat
    data = path.read_bytes
    with Image.open(BytesIO(data)) as opened:
        if opened.mode != 'RGBA':
            raise ValueError(f'Expected RGBA master/tier: {path}: {opened.mode}')
        image = opened.copy
    after = path.stat
    if (before.st_size, before.st_mtime_ns) != (after.st_size, after.st_mtime_ns):
        raise ValueError(f'Source changed while reading: {path}')
    return image, {'sha256': sha(data), 'bytes': len(data), 'mtime_ns': after.st_mtime_ns}

def resize_channels(master, size, binary):
    """Straight RGB and independent alpha; never resize an RGBA image."""
    rgb = master.convert('RGB').resize(size, Image.Resampling.LANCZOS)
    alpha = master.getchannel('A').resize(size, Image.Resampling.LANCZOS)
    if binary:
        alpha = alpha.point(lambda x: 255 if x >= 128 else 0)
    rgb.putalpha(alpha)
    return rgb

def binary_alpha(image):
    histogram = image.getchannel('A').histogram
    return not any(histogram[1:255])

def hidden_count(image):
    a = np.asarray(image)
    return int(np.count_nonzero((a[:, :, 3] == 0) & np.any(a[:, :, :3] != 0, axis=2)))

def process(job):
    source, destination, name = job
    source = Path(source)
    destination = Path(destination) if destination else None
    m = re.match(r'^tex1_(\d+)x(\d+)_', name)
    if not m:
        raise ValueError(f'Unrecognized texture key: {name}')
    width, height = map(int, m.groups)
    master, metadata = read_image(source / '4x' / name)
    if master.size != (width * 4, height * 4):
        raise ValueError(f'Wrong master dimensions: {name}: {master.size}')
    result = {'name': name, 'master': metadata, 'master_hidden_rgb_pixels': hidden_count(master), 'tiers': {}}
    for tier in (2, 3):
        old, oldmeta = read_image(source / f'{tier}x' / name)
        size = (width * tier, height * tier)
        if old.size != size:
            raise ValueError(f'Wrong lower dimensions: {name}: {old.size}')
        # Infer the existing threshold policy from both the master and lower
        # tier, then REQUIRE exact alpha agreement. This also handles masters
        # whose originally continuous alpha happened to saturate to 0/255.
        binary = binary_alpha(master) and binary_alpha(old)
        repaired = resize_channels(master, size, binary)
        if repaired.getchannel('A').tobytes != old.getchannel('A').tobytes:
            raise ValueError(f'Alpha-policy mismatch; source must be reviewed: {tier}x/{name}')
        changed = repaired.tobytes != old.tobytes
        entry = {'source': oldmeta, 'rgb_changed': changed, 'binary_alpha': binary,
                 'alpha_identical': True, 'old_hidden_rgb_pixels': hidden_count(old),
                 'new_hidden_rgb_pixels': hidden_count(repaired)}
        if changed:
            encoded = BytesIO
            repaired.save(encoded, format='PNG', compress_level=6)
            payload = encoded.getvalue
            entry.update(bytes=len(payload), sha256=sha(payload), storage='new-png')
            if destination:
                # Conservative reserve against concurrent builds. Individual
                # jobs are bounded; at most --workers writes race this check.
                if shutil.disk_usage(destination).free < len(payload) + 2 * 1024**3:
                    raise OSError('Less than 2 GiB reserve; refusing further output')
                with (destination / f'{tier}x' / name).open('xb') as stream:
                    stream.write(payload)
        else:
            entry.update(bytes=oldmeta['bytes'], sha256=oldmeta['sha256'], storage='source-hardlink')
            if destination:
                os.link(source / f'{tier}x' / name, destination / f'{tier}x' / name)
        result['tiers'][str(tier)] = entry
    if destination:
        os.link(source / '4x' / name, destination / '4x' / name)
    return result

def main:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('source', type=Path)
    p.add_argument('--output', type=Path, help='Fresh candidate directory; omit for audit only')
    p.add_argument('--report', required=True, type=Path)
    p.add_argument('--sample', type=int, default=0, help='Deterministic hash-ranked sample, audit only')
    p.add_argument('--workers', type=int, default=4)
    args = p.parse_args
    if args.workers < 1 or args.sample < 0:
        p.error('workers must be positive and sample nonnegative')
    source = args.source.resolve(strict=True)
    if args.report.resolve.is_relative_to(source):
        p.error('Reports must not be written into the source tree')
    if args.report.exists or args.report.with_suffix('.jsonl').exists:
        p.error('Report already exists; choose a fresh report path')
    names = sorted(x.name for x in (source / '4x').glob('*.png'))
    if not names:
        p.error('No PNG masters')
    for tier in (2, 3):
        if set(names) != {x.name for x in (source / f'{tier}x').glob('*.png')}:
            p.error(f'{tier}x filename set differs from 4x')
    if args.output and args.sample:
        p.error('Sampling is audit only')
    total = len(names)
    if args.sample:
        names = sorted(names, key=lambda s: sha(s.encode))[:args.sample]
    destination = args.output.absolute if args.output else None
    if destination:
        if destination.resolve.is_relative_to(source) or source.is_relative_to(destination.resolve):
            p.error('Output and source must be separate trees')
        destination.mkdir(parents=True, exist_ok=False)
        for tier in (2, 3, 4):
            (destination / f'{tier}x').mkdir
        (destination / 'IMMUTABLE-CANDIDATE.txt').write_text(
            '4x masters and pixel-identical lower tiers are hardlinks to the source.\n'
            'Do not edit ANY candidate image in place: replace files with new inodes.\n'
            f'Source: {source}\n', encoding='utf-8')
    args.report.parent.mkdir(parents=True, exist_ok=True)
    started = time.monotonic
    records = []
    with args.report.with_suffix('.jsonl').open('x') as log:
        with ProcessPoolExecutor(max_workers=args.workers) as executor:
            for record in executor.map(process, [(str(source), str(destination) if destination else None, n) for n in names], chunksize=1):
                records.append(record)
                log.write(json.dumps(record, sort_keys=True) + '\n')
                log.flush
                if len(records) % 100 == 0:
                    print(f'{source.name}: {len(records)}/{len(names)}', flush=True)
    tiers = {}
    for tier in ('2', '3'):
        entries = [r['tiers'][tier] for r in records]
        tiers[tier] = {'images': len(entries), 'rgb_changed': sum(e['rgb_changed'] for e in entries),
                       'hidden_rgb_restored_images': sum(e['new_hidden_rgb_pixels'] > e['old_hidden_rgb_pixels'] for e in entries),
                       'source_bytes': sum(e['source']['bytes'] for e in entries),
                       'destination_logical_bytes': sum(e['bytes'] for e in entries),
                       'new_storage_bytes': sum(e['bytes'] for e in entries if e['rgb_changed']),
                       'alpha_identical_images': sum(e['alpha_identical'] for e in entries)}
    summary = {'schema': 1, 'source': str(source), 'destination': str(destination) if destination else None,
               'method': 'independent RGB/L alpha LANCZOS, existing binary threshold 128, exact alpha gate',
               'source_images': total, 'audited_images': len(records), 'tiers': tiers,
               'masters_hidden_rgb_images': sum(r['master_hidden_rgb_pixels'] > 0 for r in records),
               'master_logical_bytes': sum(r['master']['bytes'] for r in records), 'master_new_storage_bytes': 0,
               'estimated_full_new_storage_bytes': round(sum(t['new_storage_bytes'] for t in tiers.values) * total / len(records)),
               'python': sys.version.split[0], 'pillow': pillow_version, 'elapsed_seconds': round(time.monotonic - started, 2)}
    args.report.write_text(json.dumps(summary, indent=2) + '\n')
    if destination:
        metadata = json.loads((source / 'manifest.json').read_text)
        metadata['repair'] = summary
        (destination / 'manifest.json').write_text(json.dumps(metadata, indent=2) + '\n')
        if (source / 'README.txt').exists:
            shutil.copyfile(source / 'README.txt', destination / 'UPSTREAM-README.txt')
    print(json.dumps(summary, indent=2), flush=True)

if __name__ == '__main__':
    main
```

**Listagem — 4. gba_tile_split.py — Divisor de tiles NAGBMAP1 do GBA, bake de LUT e preenchimento de RGB oculto por bloco 4×4** (Python 3 · 198 linhas)

```python
#!/usr/bin/env python3
"""GBA tier -> one texture per unique HD tile, the input form of texpack.py's gba profile for a rule 3.8 tile pack.

A GBA tier is master sheets addressed by a NAGBMAP1 map (renderer/base/native/sagas/agb_assets.cpp open_source). Encoded as
sheets, a sheet's mip levels blend neighbouring tiles, so a loader cannot give each tile its own chain (sheet mip-bleed rule).
This writes every distinct replacement tile as its own PNG and a map that points each entry at it:

  OUT/<N>x/tiles/<hh>/<hash16>.png   one (8*N)^2 RGBA tile, cropped from its sheet as agb_assets.cpp crops it, the entry's
                                     lut_id curve baked in (agb_assets.cpp apply_lut, before any reduction: gba #2374);
                                     deduplicated by the resulting pixels (never by the plain lookup hash)
  OUT/<N>x/map.nagbmap               NAGBMAP1, the same entries in the same order; image = the tile, x = y = 0, lut_id = 0
                                     (baked); flips unchanged (applied at sampling: plain = entry flips, context = display flips)
  OUT/<N>x/split.json                counts and hashes
  OUT/../manifest.json               the pack source's manifest (texpack.py build needs one): game id, the masters list hash,
                                     one row per tier split so far

Hidden RGB (offline codec fix-up): a texel with alpha 0 is never shown (GBA shader: alpha 0 = empty) and has zero
weight in every mip (gecore append_pack_mips weights RGB by alpha) and in the old run-time reduction (agb_compositor.cpp), but its
RGB still costs the block codec: Lanczos ringing divided by a tiny alpha leaves pure red / green / white under alpha 0, and BC7 /
ASTC must fit those beside the real colours. --hidden-rgb nearest (the default) gives every alpha-0 texel the RGB of the nearest
alpha > 0 texel in its own 4x4 block, else in the tile (all zero for a fully transparent tile). Visible texels and every alpha
value stay bit-identical; --hidden-rgb keep leaves the crop as it is.

Nothing is resampled; the sheets and the input map are only read. Usage:
  gba_tile_split.py --map TIER/map.nagbmap --images TIER_IMAGE_ROOT --out OUT/<N>x --game-id ID --title NAME --pack-name STEM --masters-tsv masters-4x.tsv [--jobs N]
"""
import argparse, hashlib, json, os, struct, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from PIL import Image

ENTRY = struct.Struct('<QQIHHBB6x')

def rep5(c): return (c << 3) | (c >> 2)

def build_lut256(xs, ys):
    """agb_assets.cpp build_lut256: piecewise-linear 8-bit curve through the knots, C integer rounding."""
    n, out = len(xs), []
    for v in range(256):
        if v <= xs[0]: out.append(ys[0]); continue
        if v >= xs[n - 1]: out.append(ys[n - 1]); continue
        k = 0
        while k + 1 < n and xs[k + 1] < v: k += 1
        dx, dy, t = xs[k + 1] - xs[k], ys[k + 1] - ys[k], v - xs[k]
        num = dy * t
        q = (num + dx // 2) // dx if num >= 0 else -((-num + dx // 2) // dx)
        out.append(max(0, min(255, ys[k] + q)))
    return bytes(out)

def lut_id5(dst5): return build_lut256([rep5(i) for i in range(32)], [rep5(d) for d in dst5])

def lut_alttp(src5, dst5): return build_lut256([rep5(s) for s in src5[:26]] + [255], [rep5(d) for d in dst5[:26]] + [255])

ID5 = list(range(32))
BRIGHTEN1 = list(range(1, 32)) + [31]
FS_TMC_DARK = [0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 30, 31]
FS_TMC_BRIGHT = [0, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 30, 31, 31, 31]
ALTTP1 = [0, 3, 4, 5, 6, 7, 8, 9, 11, 13, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 31, 31, 31, 31, 31]
ALTTP2 = [0, 0, 1, 2, 3, 4, 5, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 27, 28, 29, 29, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31]
LUT256 = [lut_id5(ID5), lut_id5(BRIGHTEN1), lut_id5(FS_TMC_DARK), lut_id5(FS_TMC_BRIGHT), lut_alttp(ALTTP1, ID5), lut_alttp(ALTTP1, ALTTP2)]
# agb_assets.cpp static_asserts (the same knots), so a drift from the runtime table stops here
assert LUT256[1][rep5(20)] == rep5(21) and LUT256[1][rep5(28)] == rep5(29) and LUT256[1][255] == 255
assert LUT256[2][rep5(2)] == 0 and LUT256[2][rep5(27)] == rep5(25) and LUT256[3][rep5(1)] == rep5(4)
assert LUT256[4][rep5(3)] == rep5(1) and LUT256[4][rep5(30)] == rep5(25) and LUT256[4][255] == 255
assert LUT256[5][rep5(3)] == 0 and LUT256[5][rep5(30)] == rep5(30) and LUT256[5][255] == 255

def apply_lut(rgba, lut_id):
    """agb_assets.cpp apply_lut: an id outside the table is identity; alpha-0 texels keep their RGB."""
    if not lut_id or lut_id >= len(LUT256): return rgba
    t = np.frombuffer(LUT256[lut_id], np.uint8)
    out = rgba.copy
    vis = out[..., 3] != 0
    out[..., :3][vis] = t[out[..., :3][vis]]
    return out

def read_map(path):
    data = Path(path).read_bytes
    magic, scale, np_, nc, ni = struct.unpack_from('<8s4I', data)
    if magic != b'NAGBMAP1': sys.exit(f'{path}: not NAGBMAP1')
    at, entries = 24, []
    for _ in range(np_ + nc):
        entries.append(list(ENTRY.unpack_from(data, at))); at += ENTRY.size
    paths = []
    for _ in range(ni):
        n, = struct.unpack_from('<I', data, at); at += 4
        paths.append(data[at:at + n].decode('utf-8')); at += n
    if at != len(data): sys.exit(f'{path}: {len(data) - at} trailing bytes')
    return scale, np_, nc, entries, paths, hashlib.sha256(data).hexdigest

def fill_hidden(tile):
    """alpha-0 texels take the RGB of the nearest alpha > 0 texel of their 4x4 block, else of the tile (squared distance, lowest
    index on a tie); a tile with no visible texel becomes all zero. Alpha and visible texels are untouched."""
    vis = tile[..., 3] != 0
    if vis.all: return tile
    out = tile.copy
    if not vis.any:
        out[...] = 0; return out
    side = tile.shape[0]
    yy, xx = np.mgrid[0:side, 0:side]
    vy, vx = yy[vis], xx[vis]
    hy, hx = yy[~vis], xx[~vis]
    d = (hy[:, None] - vy[None, :]) ** 2 + (hx[:, None] - vx[None, :]) ** 2
    same_block = ((hy[:, None] >> 2) == (vy[None, :] >> 2)) & ((hx[:, None] >> 2) == (vx[None, :] >> 2))
    d = np.where(same_block, d, d + (1 << 20))   # a visible texel of the same block always wins over one outside it
    pick = d.argmin(1)
    out[hy, hx, :3] = tile[vy[pick], vx[pick], :3]
    return out

def crop_sheet(job):
    """Every (x, y, lut) crop of one sheet -> [(entry indices, sha256, rgba bytes)]."""
    root, rel, side, scale, wants, hidden = job
    im = np.asarray(Image.open(Path(root) / rel).convert('RGBA'))
    out = []
    for (x, y, lut), idx in wants.items:
        px, py = x * scale, y * scale
        if py + side > im.shape[0] or px + side > im.shape[1]:
            raise SystemExit(f'{rel}: tile ({x},{y}) outside the {im.shape[1]}x{im.shape[0]} sheet')
        tile = apply_lut(im[py:py + side, px:px + side], lut)
        if not np.isin(tile[..., 3], (0, 255)).all:   # the renderer's compressed-alpha rule rests on this (agb_compositor_shader.h hd_load)
            raise SystemExit(f'{rel}: tile ({x},{y}) has alpha other than 0 / 255')
        if hidden == 'nearest': tile = fill_hidden(tile)
        tile = np.ascontiguousarray(tile)
        b = tile.tobytes
        out.append((idx, hashlib.sha256(b).hexdigest, b))
    return out

def main:
    ap = argparse.ArgumentParser
    ap.add_argument('--map', type=Path, required=True)
    ap.add_argument('--images', type=Path, required=True)
    ap.add_argument('--out', type=Path, required=True, help='the tier folder to write, <...>/<N>x (must not exist)')
    ap.add_argument('--game-id', required=True)
    ap.add_argument('--title', required=True, help='the brand-clean game name the launcher shows ("game" in the manifest)')
    ap.add_argument('--pack-name', required=True, help='the pack stem, e.g. SABA-Speedster-Advance-1')
    ap.add_argument('--masters-tsv', type=Path, required=True, help='the 4x masters record the tier was made from')
    ap.add_argument('--hidden-rgb', choices=('nearest', 'keep'), default='nearest', help='RGB under alpha 0 (see above)')
    ap.add_argument('--jobs', type=int, default=os.cpu_count or 4)
    a = ap.parse_args
    scale, np_, nc, entries, paths, map_sha = read_map(a.map)
    if a.out.name != f'{scale}x': sys.exit(f'--out must end in {scale}x (the map scale)')
    if a.out.exists: sys.exit(f'{a.out} exists; write a new folder')
    side = 8 * scale
    per_sheet = {}
    for i, (tile, ctx, image, x, y, flips, lut) in enumerate(entries):
        per_sheet.setdefault(image, {}).setdefault((x, y, lut), []).append(i)
    a.out.mkdir(parents=True)
    tiles, entry_tile, written = {}, [None] * len(entries), 0
    jobs = [(str(a.images), paths[img], side, scale, wants, a.hidden_rgb) for img, wants in sorted(per_sheet.items)]
    with ProcessPoolExecutor(a.jobs) as pool:
        for result in pool.map(crop_sheet, jobs, chunksize=8):
            for idx, h, b in result:
                if h not in tiles:
                    rel = f'tiles/{h[:2]}/{h[:16]}.png'
                    tiles[h] = (len(tiles), rel)
                    dst = a.out / rel
                    dst.parent.mkdir(parents=True, exist_ok=True)
                    Image.frombytes('RGBA', (side, side), b).save(dst, optimize=False)
                    written += 1
                for i in idx: entry_tile[i] = tiles[h][0]
    rels = [None] * len(tiles)
    for h, (n, rel) in tiles.items: rels[n] = rel
    if len(set(r[-20:] for r in rels)) != len(rels): sys.exit('tile name collision on 16 hex digits')
    with open(a.out / 'map.nagbmap', 'wb') as f:
        f.write(struct.pack('<8s4I', b'NAGBMAP1', scale, np_, nc, len(rels)))
        for (tile, ctx, image, x, y, flips, lut), t in zip(entries, entry_tile):
            f.write(ENTRY.pack(tile, ctx, t, 0, 0, flips, 0))
        for rel in rels:
            e = rel.encode; f.write(struct.pack('<I', len(e)) + e)
    lut_entries = sum(1 for e in entries if e[6])
    report = {'tool': 'gba_tile_split.py', 'scale': scale, 'side': side, 'plain': np_, 'contexts': nc, 'source_images': len(paths),
              'source_map_sha256': map_sha, 'unique_tiles': len(rels), 'entries_with_lut': lut_entries, 'hidden_rgb': a.hidden_rgb,
              'map_sha256': hashlib.sha256((a.out / 'map.nagbmap').read_bytes).hexdigest,
              'tile_bytes_rgba8': len(rels) * side * side * 4}
    (a.out / 'split.json').write_text(json.dumps(report, indent=2) + '\n')
    mf = a.out.parent / 'manifest.json'
    man = json.loads(mf.read_text) if mf.exists else {'game': a.title, 'game_id': a.game_id, 'pack': a.pack_name, 'form': 'gba-tiles-v1 (gba_tile_split.py): one texture per unique tile',
                                                          'masters_tsv_sha256': hashlib.sha256(a.masters_tsv.read_bytes).hexdigest, 'tiers': {}}
    if man['game_id'] != a.game_id or man['masters_tsv_sha256'] != hashlib.sha256(a.masters_tsv.read_bytes).hexdigest:
        sys.exit(f'{mf}: another game or masters record')
    man['tiers'][f'{scale}x'] = report
    mf.write_text(json.dumps(man, indent=2) + '\n')
    print(json.dumps(report))

if __name__ == '__main__':
    main
```

**Listagem — 5. ps2_fixup.py — Clamp offline idêntico bit a bit do MSB do alfa do GS do PS2, restauração de RGB com A=0 e cadeias de mips** (Python 3 · 83 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""PS2 HD fix-up, done offline: a bit-exact port of the run-time steps of the shared PS2 renderer, so the pack builder can bake them.

Source of truth (read-only, <NIMBUS_ROOT>): renderer/base/graphics/gscore/src/gs_hw.cpp
  hd_fix          :2045-2085  (struct HdJob :2016; the job is set up in select_texture :1872-1874)
  hd_build_mips   :2027-2042
Every integer step below follows those lines; tests/test_ps2_fixup.py checks this port against a C++ build of the SAME function bodies
(tests/hd_fix_ref.cpp, the lines copied verbatim) on random inputs.

Inputs are numpy arrays:
  px    (h, w, 4) uint8   the pack image (straight RGBA, GS alpha scale: 0x80 = opaque), level 0, logical size = key size x tier
  orig  (oh, ow, 4) uint8 the original texture's texels as the renderer decodes them (decode_upload_tex): offline, the extraction's PNG of
                          the key's disc palette (rows in stored order = GS order: GS row-order contract)
Settings (what select_texture gives the job, by game flag):
  msb       0 off, 1 MSB clamp, 2 the original's alpha    (kGs21KeyColours games: 2; others: NIMBUS_PS2_HD_ALPHA_MSB, default 1)
  own_alpha bool   (kGs21KeyColours && GSCORE_BT3_HD_RGB default on: True for SLUS21678 and SLES55605)
  a0        bool   alpha-0 RGB restore (NIMBUS_PS2_HD_A0_RGB default on, but off for a kGs21KeyColours game: job->a0 = hd_a0 && !(kc && bt3_hd_rgb))
"""
import numpy as np

def hd_fix(px, orig, msb, own_alpha, a0):
    """returns (fixed px copy, info dict): info = msb (after the 2 -> 1 decision), changed, a0px, max_alpha, min_alpha"""
    px = np.array(px, dtype=np.uint8, copy=True)
    h, w = px.shape[:2]
    info = {'msb_in': msb, 'msb': msb, 'changed': 0, 'a0px': 0, 'orig_alo': None, 'orig_ahi': None, 'hd_alo': None, 'hd_ahi': None}
    if orig is not None and orig.size:
        oh, ow = orig.shape[:2]
        oa = orig[..., 3].astype(np.int64)
        if msb == 2 and own_alpha:   # :2051-2056
            olo, ohi = int(oa.min), int(oa.max); ha = px[..., 3]; hlo, hhi = int(ha.min), int(ha.max)
            info.update(orig_alo=olo, orig_ahi=ohi, hd_alo=hlo, hd_ahi=hhi)
            if abs(ohi - hhi) <= 8 and abs(olo - hlo) <= 8: msb = 1
        info['msb'] = msb
        x = np.arange(w, dtype=np.int64); y = np.arange(h, dtype=np.int64)
        ox = np.minimum(ow - 1, ((x * 2 + 1) * ow) // (w * 2))                     # :2058 (uint64 division of non-negatives)
        fx = ((x * 2 + 1) * ow * 128) // w - 128                                    # int64; the numerator is positive, so C++ '/' = floor
        x0 = np.maximum(0, fx >> 8); x1 = np.minimum(ow - 1, x0 + (fx >= 0)); wx = np.where(fx < 0, 0, fx & 255)
        oy = np.minimum(oh - 1, ((y * 2 + 1) * oh) // (h * 2))                     # :2060
        fy = ((y * 2 + 1) * oh * 128) // h - 128
        y0 = np.maximum(0, fy >> 8); y1 = np.minimum(oh - 1, np.maximum(0, fy >> 8) + (fy >= 0)); wy = np.where(fy < 0, 0, fy & 255)
        ov = orig[oy[:, None], ox[None, :]]                                         # (h, w, 4): the nearest original texel (centre)
        ova = ov[..., 3].astype(np.int64)
        if a0:   # :2066-2074
            m = ova == 0
            if m.any:
                c00 = orig[y0[:, None], x0[None, :]].astype(np.int64); c10 = orig[y0[:, None], x1[None, :]].astype(np.int64)
                c01 = orig[y1[:, None], x0[None, :]].astype(np.int64); c11 = orig[y1[:, None], x1[None, :]].astype(np.int64)
                WX = wx[None, :, None]; WY = wy[:, None, None]
                top = c00[..., :3] * (256 - WX) + c10[..., :3] * WX; bot = c01[..., :3] * (256 - WX) + c11[..., :3] * WX
                rgb = ((top * (256 - WY) + bot * WY + 32768) >> 16).astype(np.uint8)
                px[..., :3][m] = rgb[m]; info['a0px'] = int(m.sum)
        if msb:   # :2075-2079
            a = px[..., 3].astype(np.int64)
            if msb == 2: na = ova
            else:
                om = ova >= 0x80
                na = np.where(om & (a < 0x80), 0x80, np.where(~om & (a >= 0x80), 0x7F, a))
            info['changed'] = int((na != a).sum); px[..., 3] = na.astype(np.uint8)
    info['max_alpha'] = int(px[..., 3].max); info['min_alpha'] = int(px[..., 3].min)   # :2083
    return px, info

def hd_build_mips(px, msb):
    """levels 1.. of gs_hw.cpp hd_build_mips (:2027-2042): RGB = alpha-weighted mean of the 2x2 (plain mean where all four alpha are 0);
    alpha = the top-left texel's when msb != 0 (the MSB / slot-number rule), else the plain mean. Returns a list of (h, w, 4) uint8."""
    out = []; src = px.astype(np.int64); h, w = src.shape[:2]
    while w > 1 or h > 1:
        nw, nh = max(1, w // 2), max(1, h // 2)
        xs = np.arange(nw); ys = np.arange(nh)
        X0 = np.minimum(2 * xs, w - 1); X1 = np.minimum(2 * xs + 1, w - 1); Y0 = np.minimum(2 * ys, h - 1); Y1 = np.minimum(2 * ys + 1, h - 1)
        q = [src[Y0[:, None], X0[None, :]], src[Y0[:, None], X1[None, :]], src[Y1[:, None], X0[None, :]], src[Y1[:, None], X1[None, :]]]
        a = [t[..., 3] for t in q]; asum = a[0] + a[1] + a[2] + a[3]
        d = np.zeros((nh, nw, 4), dtype=np.int64)
        for ch in range(3):
            c = sum(q[k][..., ch] * a[k] for k in range(4)); cu = sum(q[k][..., ch] for k in range(4))
            d[..., ch] = np.where(asum > 0, (c + asum // 2) // np.maximum(asum, 1), (cu + 2) // 4)
        d[..., 3] = q[0][..., 3] if msb else (asum + 2) // 4
        d = d.astype(np.uint8); out.append(d); src = d.astype(np.int64); w, h = nw, nh
    return out

def append_pack_mips(px):
    """levels 1.. of the PSP rule (PSP mip-chain reference append_pack_mips): RGB alpha-weighted, alpha the plain mean; for comparison only"""
    return hd_build_mips(px, 0)
```

**Listagem — 6. texpack.py (contrato central) — Validador de DDS DX10, gate de 2% RMS, reescritor de sidecar e planejador de variantes do PS2** (Python 3 · 186 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""tools/texpack: the shared Nimbus pack builder (full preload, compressed packs.

generalised by a PROFILE (profiles/<name>.json):
  psp      PSP reference behaviour unchanged: same policy, codec arguments, DDS bytes, journal rows, summary and manifest (tests/test_texpack.py
           runs both on the same inputs and compares). PSP packs (Gundam vs. Gundam NEXT PLUS and the other PSP games).
  ps2-un5  Naruto Shippuden: Ultimate Ninja 5 (SLES55605): the run-time steps of the PS2 renderer's HD path are BAKED here
           (ps2_fixup.py = gs_hw.cpp hd_fix; the codec's PS2 profile = hd_build_mips), palette variants become their own files, the PS2
           header words 60 / 64 / 68 are written, a pack-root ps2-bake.tsv records each bake, the report labels resident sizes "calculated".
Commands:
  build   SOURCES... --output DIR --report DIR --format bc7|astc4 --codec CODEC [--profile NAME] [--jobs N] [--resume] [--tier N]
          (--tier N: only tier N of the sources: a master zip that holds 2x / 3x / 4x gives three one-tier packs, each naming that master)
          [ps2: --orig DIR --keys keys.tsv --images images.tsv [--extra-palettes FILE.jsonl --indices DIR] [--release-name NAME]]
  merge   PACK... --output DIR --report DIR          one multi-tier pack from finished one-tier packs of the same profile and format
          (byte copies, every DDS re-validated; summary = the tiers' summaries)
Contract, journal, strict resume and the quality rule: README.md. Never executes pack data.
"""
import argparse, concurrent.futures, hashlib, io, json, math, os, re, shutil, struct, subprocess, sys, tempfile, threading, time, zipfile
from pathlib import Path, PurePosixPath
HERE = Path(__file__).resolve.parent
sys.path.insert(0, str(HERE))

# PER-TEXTURE QUALITY RULE, unchanged from the GvG builder: the quality check is PER TEXTURE, about 2% RMS against
# the master, colour and alpha each; a texture that fails ships its ORIGINAL pixels in a marked full-mip DDS; one texture never withholds the
# pack. Never tighten this, add a per-pixel or endpoint rule, or make a failure fatal without explicit review.
RMS_MAX = 0.02
PSNR_MIN = -20 * math.log10(RMS_MAX)   # 33.98 dB

def load_profile(name):
    p = Path(name) if name.endswith('.json') else HERE / 'profiles' / (name + '.json')
    prof = json.loads(p.read_text); prof['_file'] = str(p); prof['_sha256'] = hashlib.sha256(p.read_bytes).hexdigest; return prof

def psnr(sse, count): return None if not sse else 10 * math.log10(65025 * count / sse)
def within_rms(sse, pixels, rms_max=RMS_MAX):
    floor = -20 * math.log10(rms_max)   # a profile may carry the owner's own bound ("rms_max"); RMS_MAX otherwise
    rgb = psnr(sum(sse[:3]), pixels * 3); alpha = psnr(sse[3], pixels) if len(sse) > 3 else None
    return (rgb is None or rgb >= floor) and (alpha is None or alpha >= floor)
def digest(path):
    with Path(path).open('rb') as f: return hashlib.file_digest(f, 'sha256').hexdigest

def validate(path, fmt, ps2=False):
    """the finished-DDS contract (DX10 DDS validator, plus the PS2 words when ps2); returns the resident payload bytes"""
    b = Path(path).read_bytes
    if len(b) < 148: raise ValueError('truncated DDS')
    u = lambda off: struct.unpack_from('<I', b, off)[0]
    w, h, lw, lh = u(16), u(12), u(44), u(48)
    original = u(128) == 28
    levels = max(w, h).bit_length
    size = sum(max(1, w >> m) * max(1, h >> m) * 4 if original else ((max(1, w >> m) + 3) // 4) * ((max(1, h >> m) + 3) // 4) * 16 for m in range(levels))
    physical = (w == lw and h == lh) if original else (w == (lw + 3) & ~3 and h == (lh + 3) & ~3)
    metadata = (u(40) == 3 and u(56) == 1) if original else (u(40) == 2 and u(56) == 0 and u(128) == {'bc7': 98, 'astc4': 134}[fmt])
    if (original and (not u(8) & 8 or u(20) != w * 4)): raise ValueError('original-pixel DDS pitch is invalid')
    if (u(0) != 0x20534444 or u(4) != 124 or u(76) != 32 or not u(80) & 4 or u(84) != 0x30315844 or u(136) != 0 or u(112) != 0 or u(24) > 1 or not u(8) & 0x20000
            or w > 16384 or h > 16384 or u(36) != 0x5053504e or not metadata or u(28) != levels or not lw or not lh or not physical
            or u(32) > 255 or u(52) > 255 or u(132) != 3 or u(140) != 1 or len(b) != 148 + size):
        raise ValueError('invalid finished DDS contract: ' + str(path))
    if ps2:
        if not u(68) & 1 or u(60) > u(52) or not (u(64) & 0xffff) or not (u(64) >> 16): raise ValueError('invalid PS2 words 60/64/68: ' + str(path))
    elif u(60) or u(64) or u(68): raise ValueError('PSP DDS carries PS2 words: ' + str(path))
    return size

# ------------------------------------------------------------------------------------------------ sources
TIER_PNG = re.compile(r'(?:^|/)([1-9][0-9]*x/(?:[^/]+/)*tex1_[^/]+\.png)$', re.IGNORECASE)
ANY_TIER_PNG = re.compile(r'(?:^|/)([1-9][0-9]*x/(?:[^/]+/)*[^/]+\.png)$', re.IGNORECASE)   # profiles with "path_keys" (GBA sheets: <set>/<hash>.png)
def scan_sources(sources, ap, pattern=None):
    pattern = pattern or TIER_PNG
    entries = {}; source_manifest = []; pack_manifests = []
    for src in sources:
        source_manifest.append({'path': str(src), 'sha256': digest(src) if src.is_file else None})
        if src.is_file:
            with zipfile.ZipFile(src) as archive:
                names = [i.filename for i in archive.infolist if not i.is_dir]
                for n in names:
                    if PurePosixPath(n).name == 'manifest.json': pack_manifests.append(json.loads(archive.read(n)))
        else:
            if any(p.is_symlink for p in src.rglob('*')): ap.error('source symlinks unsupported')
            names = [p.relative_to(src).as_posix for p in src.rglob('*') if p.is_file]
            for n in names:
                if PurePosixPath(n).name == 'manifest.json': pack_manifests.append(json.loads((src / n).read_text))
        for name in names:
            if '..' in PurePosixPath(name).parts or '\\' in name: ap.error('unsafe source name')
            match = pattern.search(name)
            if not match: continue
            rel = match[1]
            if rel in entries: ap.error('duplicate texture path: ' + rel)
            entries[rel] = (src, name)
    return entries, source_manifest, pack_manifests

def read_sidecar(sources, rel):
    """a non-texture file of the sources by its tier-relative name (profile "sidecars", e.g. 2x/map.nagbmap); None when no source has it"""
    for src in sources:
        if src.is_file:
            with zipfile.ZipFile(src) as archive:
                hit = [n for n in archive.namelist if n == rel or n.endswith('/' + rel)]
                if len(hit) > 1: raise ValueError('several ' + rel + ' in ' + str(src))
                if hit: return archive.read(hit[0])
        else:
            hit = [p for p in src.rglob(PurePosixPath(rel).name) if p.is_file and p.as_posix.endswith('/' + rel)]
            if len(hit) > 1: raise ValueError('several ' + rel + ' in ' + str(src))
            if hit: return hit[0].read_bytes
    return None

def nagbmap_dds(data):
    """a GBA tile map (NAGBMAP1: magic8, scale, plain, context, images u32; 32-byte entries; images x (u32 length, path): agb_assets.cpp open_source)
    with every image path's .png turned into .dds: the same entries naming the finished DDS sheets"""
    if data[:8] != b'NAGBMAP1': raise ValueError('not a NAGBMAP1 map')
    scale, n_plain, n_context, n_images = struct.unpack_from('<4I', data, 8); pos = 24 + 32 * (n_plain + n_context); out = [data[:pos]]
    for _ in range(n_images):
        n, = struct.unpack_from('<I', data, pos); path = data[pos + 4:pos + 4 + n]; pos += 4 + n
        if len(path) != n or not path.lower.endswith(b'.png'): raise ValueError('map image path is not a .png: ' + repr(path[:80]))
        path = path[:-4] + b'.dds'; out.append(struct.pack('<I', len(path)) + path)
    if pos != len(data): raise ValueError('map has bytes after its image table')
    return b''.join(out)
SIDECAR_REWRITE = {'nagbmap-dds': nagbmap_dds}

_zips = threading.local
def read_source(entries, rel):
    src, name = entries[rel]
    if src.is_file:   # one open archive per worker thread: a master zip of 100,000 members (the GBA sheets) is not re-indexed for every texture
        if not hasattr(_zips, 'open'): _zips.open = {}
        if src not in _zips.open: _zips.open[src] = zipfile.ZipFile(src)
        return _zips.open[src].read(name)
    return (src / name).read_bytes

# ------------------------------------------------------------------------------------------------ PS2 bake inputs
def read_tsv(path):
    lines = Path(path).read_text.splitlines; hdr = lines[0].split('\t')
    return [dict(zip(hdr, l.split('\t'))) for l in lines[1:] if l]

def ps2_plan(a, prof, entries, ap):
    """per output: (output rel, source rel, orig spec, variant clut or '', bake clut). orig spec = ('png', name) or ('pal', index-plane, palette)"""
    keys = {r['key']: r for r in read_tsv(a.keys)}
    variants = {}
    import csv
    csv.field_size_limit(10 ** 9)
    with open(a.images, newline='') as f:
        rd = csv.reader(f, delimiter='\t'); hdr = next(rd); ix = {k: i for i, k in enumerate(hdr)}
        for row in rd:
            k, png, full = row[ix['key']], row[ix['png']], row[ix['key_full']]
            if not k or not png or k not in keys: continue
            fc = full.split('_')[3] if full.count('_') == 4 else ''
            variants.setdefault(k, {}).setdefault(png, set).add(fc)
    extra = {}
    if a.extra_palettes:
        for line in Path(a.extra_palettes).read_text.splitlines:
            if not line.strip: continue
            e = json.loads(line); k = e['key']; fc = e['full_clut'].lower; pal = bytes.fromhex(e['palette'])
            if k not in keys: ap.error('extra palette for a key the pack does not have: ' + k)
            need = {'19': 1024, '20': 64}.get(k.rsplit('_', 1)[1])
            if need is None or len(pal) != need or not re.fullmatch(r'[0-9a-f]{16}', fc): ap.error('extra palette: a T8 key takes 256, a T4 key 16 RGBA entries, full_clut 16 hex: ' + k)
            import xxh64
            if xxh64.hexdigest(pal) != fc: ap.error(f'extra palette: full_clut {fc} is not the xxh64 of the palette given ({xxh64.hexdigest(pal)}): {k}')
            import xxh64 as _x; cc = bytearray(pal); cc[3::4] = bytes(len(pal) // 4)
            if _x.hexdigest(bytes(cc)) != k.split('_')[3]: ap.error(f'extra palette: its colours-only hash is not the key\'s CLUT part (rule B): {k}')
            extra.setdefault(k, {})[fc] = pal
    plan = []
    for rel in sorted(entries):
        tier_dir = PurePosixPath(rel).parts[0]; key = PurePosixPath(rel).stem
        if key not in keys: ap.error('a source texture has no keys.tsv row: ' + rel)
        owner = keys[key]['png']; vs = variants.get(key, {})
        owner_cluts = sorted(vs.get(owner, {''}))
        if len(owner_cluts) != 1: ap.error(f'{key}: the owner PNG has {len(owner_cluts)} full CLUT hashes')
        bake = owner_cluts[0]
        out = PurePosixPath(rel).with_suffix('.dds').as_posix
        plan.append((out, rel, ('png', owner), '', bake))
        seen = {bake}
        for png in sorted(vs):
            if png == owner: continue
            for fc in sorted(vs[png]):
                if fc in seen: continue
                seen.add(fc); plan.append((PurePosixPath(rel).parent.joinpath(f'{key}@{fc}.dds').as_posix, rel, ('png', png), fc, fc))
        for fc in sorted(extra.get(key, {})):
            if fc in seen: continue
            if not a.indices: ap.error('extra palettes need --indices (the index planes of the textures)')
            seen.add(fc); plan.append((PurePosixPath(rel).parent.joinpath(f'{key}@{fc}.dds').as_posix, rel, ('pal', key, extra[key][fc].hex), fc, fc))
    return plan

def orig_rgba(a, spec, np, Image):
    if spec[0] == 'png':
        return np.asarray(Image.open(a.orig / spec[1]).convert('RGBA'), dtype=np.uint8)
    # the key's index plane (DIR/<key>.idx.png: 8-bit grey, one CLUT index per texel, written by tools/texpack/un5_index_planes.py) + the palette
    idx = np.asarray(Image.open(Path(a.indices) / (spec[1] + '.idx.png')), dtype=np.uint8)
    pal = np.frombuffer(bytes.fromhex(spec[2]), dtype=np.uint8).reshape(-1, 4)
    if int(idx.max) >= len(pal): raise ValueError('index plane names an entry the palette lacks: ' + spec[1])
    return pal[idx]
```

**Listagem — 7. Contratos de perfil por console (gc / gba / gba-tiles / psp / ps2)** (JSON · 54 linhas)

```json
{
  "gc": {
    "name": "gc",
    "console": "gc",
    "policy": "gc-fullmip-original-exceptions-v1-rms2",
    "max_jobs": 12,
    "alpha_snap": 252,
    "unaligned_original": true,
    "keys_version_optional": true
  },
  "gba": {
    "name": "gba",
    "console": "gba",
    "policy": "gba-fullmip-original-exceptions-v1-rms2",
    "max_jobs": 12,
    "path_keys": true,
    "unaligned_original": true,
    "keys_version_optional": true,
    "sidecars": {
      "map.nagbmap": "nagbmap-dds"
    }
  },
  "gba-tiles": {
    "name": "gba-tiles",
    "console": "gba",
    "policy": "gba-tiles-fullmip-original-exceptions-v1-rms3",
    "rms_max": 0.03,
    "max_jobs": 12,
    "path_keys": true,
    "unaligned_original": true,
    "keys_version_optional": true,
    "sidecars": {
      "map.nagbmap": "nagbmap-dds"
    }
  },
  "psp": {
    "name": "psp",
    "console": "psp",
    "policy": "psp-fullmip-original-exceptions-v3-rms2",
    "max_jobs": 12
  },
  "ps2-un5": {
    "name": "ps2-un5",
    "console": "ps2",
    "policy": "ps2-fullmip-original-exceptions-v1-rms2",
    "max_jobs": 6,
    "fixup": {
      "msb": 2,
      "own_alpha": true,
      "a0": false
    },
    "msb_refine": true
  }
}
```

**Listagem — 8. texpack_seal.py — Selador determinístico e reproduzível de pacotes (texpack-seal-v2)** (Python 3 · 101 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Seal a finished pack so its zip is REPRODUCIBLE (Nimbus build contract: the same inputs give the same zip sha256 on any machine, any day).

  texpack_seal.py PACK_DIR REPORT_DIR [--journal JOURNAL.jsonl]

1. Every DDS in PACK_DIR is checked against the build journal (REPORT_DIR/textures.jsonl, or --journal): the same file set, every file's
   sha256 equal to its row's output_sha256. Nothing is re-encoded.
2. manifest.json is rewritten without anything that depends on the run rather than on the inputs: build_summary.elapsed_seconds, the
   source archives' local paths (their names and sha256 stay), the "generated" date and "host" copied from the source PNG pack's manifest
   (top level and in source_pack_metadata), a merged pack's merged_from (local folders, the parts' unsealed manifest hashes). The removed values go to REPORT_DIR/seal.json (the run record),
   never into the pack. The manifest gets "sealed": "texpack-seal-v2". Key order is kept (the launcher reads "game" and "keys_version"
   from the first 16 KB), JSON indent 2, a final newline: the same input manifest always gives the same bytes.
3. ps2-bake.tsv (PS2) is written from the journal, one row per DDS sorted by file, no run-dependent field. v2 (2026-11-16): pack_alpha_lo /
   pack_alpha_hi are the BAKED texels' range (what the PS2 preload uses for a draw's alpha bounds); source_alpha_* the upscale before the
   fix-up (the builder's own table had put that range under pack_alpha_*: wrong for the 41 fixed-up textures per tier, 5 of them variants
   whose maximum is 255).
texpack.py (the builder) is not changed by this, so a sealed pack stays resumable by its journal (extra palettes); seal again after a resume.
texpack_dist.py refuses to zip an unsealed pack.
"""
import hashlib, json, sys
from pathlib import Path, PurePosixPath

SEAL = 'texpack-seal-v2'
RUN_KEYS_TOP = ('generated', 'host')

def sha(p):
    with open(p, 'rb') as f: return hashlib.file_digest(f, 'sha256').hexdigest

# ps2-bake.tsv, the contract the PS2 preload reads (renderer/base/native/sagas/ps2_pack_preload.hpp: columns file, pack_alpha_lo, pack_alpha_hi
# by name): pack_alpha_lo / pack_alpha_hi = the alpha range of the BAKED texels (the image the codec was given: after the fix-up, before
# compression, level 0; under the MSB mip rule no mip holds another alpha). source_alpha_lo / _hi = the upscaled PNG before the fix-up.
BAKE_COLS = ['file', 'key', 'tier', 'variant_clut', 'bake_clut', 'owner_bake_class', 'msb_in', 'msb_out', 'alpha_changed_texels', 'a0_texels',
             'orig_alpha_lo', 'orig_alpha_hi', 'pack_alpha_lo', 'pack_alpha_hi', 'source_alpha_lo', 'source_alpha_hi', 'decoded_alpha_lo',
             'decoded_alpha_hi', 'storage', 'msb_flips', 'alpha_class', 'msb_flips_uncovered', 'output_sha256']
def bake_table(jrows, dds):
    out = ['\t'.join(BAKE_COLS)]
    for d in dds:
        r = jrows[d]; b = r['bake']
        cls = '-' if b['variant_clut'] else ('msb1-any-palette-keeping-msb' if b['msb_out'] == 1 else 'msb2-exact-for-bake-palette-only' if b['msb_out'] == 2 else 'msb0')
        out.append('\t'.join(str(x) for x in [d, b['key'], r['tier'], b['variant_clut'] or '-', b['bake_clut'] or '-', cls, b['msb_in'], b['msb_out'], b['alpha_changed_texels'],
                                               b['a0_texels'], b['orig_alpha_lo'], b['orig_alpha_hi'], b['baked_alpha_lo'], b['baked_alpha_hi'], b['pack_alpha_lo'], b['pack_alpha_hi'],
                                               r.get('decoded_alpha_min'), r['decoded_alpha_max'], r['storage_format'], r.get('msb_flips'), r.get('alpha_class'), r.get('msb_flips_uncovered'), r['output_sha256']]))
    return '\n'.join(out) + '\n'

def main:
    a = sys.argv[1:]; jpath = None
    if '--journal' in a: i = a.index('--journal'); jpath = Path(a[i + 1]); del a[i:i + 2]
    derivs = []
    while '--derived' in a: i = a.index('--derived'); derivs.append(json.loads(Path(a[i + 1]).read_text)); del a[i:i + 2]   # derive_tiers.py records (2.2 masters rule)
    pack, rep = Path(a[0]), Path(a[1]); jpath = jpath or rep / 'textures.jsonl'
    rows = {}
    for l in jpath.read_text.splitlines:
        if l.strip: r = json.loads(l); rows[r['output']] = r['output_sha256']
    dds = sorted(p.relative_to(pack).as_posix for p in pack.rglob('*.dds'))
    if set(dds) != set(rows): sys.exit(f'DDS set differs from the journal: {len(set(dds) - set(rows))} not in the journal, {len(set(rows) - set(dds))} missing')
    bad = [d for d in dds if sha(pack / d) != rows[d]]
    if bad: sys.exit(f'{len(bad)} DDS differ from their journal rows, e.g. {bad[:3]}')
    bake = pack / 'ps2-bake.tsv'
    if bake.is_file:   # v2: the table is written here from the journal (the builder's own table named the PRE-fix-up range pack_alpha_*)
        jrows = {}
        for l in jpath.read_text.splitlines:
            if l.strip: r = json.loads(l); jrows[r['output']] = r
        if any('bake' not in jrows[d] for d in dds): sys.exit('a DDS has no bake record in the journal: not a PS2 pack')
        bake.write_text(bake_table(jrows, dds))
    mp = pack / 'manifest.json'; m = json.loads(mp.read_text); removed = {}
    for k in RUN_KEYS_TOP:
        if k in m: removed[k] = m.pop(k)
    s = m.get('build_summary') or {}
    if 'elapsed_seconds' in s: removed['build_summary.elapsed_seconds'] = s.pop('elapsed_seconds')
    if 'merged_from' in s: removed['build_summary.merged_from'] = s.pop('merged_from')   # local folders and the parts' unsealed manifest hashes: run record only
    if derivs:   # pack provenance rule: a pack names ONLY its original 4x master; tiers derived from it name the master and carry the derivation record
        mast = {d['master']['sha256']: d['master']['file'] for d in derivs}
        if len(mast) != 1: sys.exit('the derivation records name more than one master')
        msha, mname = next(iter(mast.items)); src = m.get('source_archives') or []
        for x in src:
            if not isinstance(x, dict) or (x.get('sha256') not in (None, msha)): sys.exit(f'source {x} is neither the master nor a derived folder')
        removed['source_archives'] = src; m['source_archives'] = [{'name': mname, 'sha256': msha}]
        m['derivation'] = [{k: v for k, v in d.items if k != 'outputs_list'} for d in derivs]
    elif isinstance(m.get('source_archives'), list) and any('path' in x for x in m['source_archives'] if isinstance(x, dict)):
        removed['source_archives'] = m['source_archives']
        m['source_archives'] = [{'name': x.get('name') or PurePosixPath(str(x.get('path', ''))).name, 'sha256': x.get('sha256')} for x in m['source_archives']]   # a merged pack: a part sealed before the merge already carries its name
    for i, x in enumerate(m.get('source_pack_metadata') or []):
        for k in RUN_KEYS_TOP:
            if isinstance(x, dict) and k in x: removed[f'source_pack_metadata[{i}].{k}'] = x.pop(k)
    s2 = m.get('build_summary') if isinstance(m.get('build_summary'), dict) else {}
    if not (m.get('resident_basis') or s2.get('resident_basis') or s2.get('resident_label')):   # PSP profile (PSP manifest): state the basis (pack verification contract)
        m['resident_basis'] = 'calculated'; added = True
    else: added = False
    m['sealed'] = SEAL
    text = json.dumps(m, indent=2) + '\n'
    if '"game"' not in text[:16384] or ('"keys_version"' not in text[:16384] and 'pack_profile' not in m): sys.exit('the sealed manifest lacks "game" / "keys_version" in its first 16 KB')
    before = sha(mp); mp.write_text(text)
    rec = {'seal': SEAL, 'pack': str(pack), 'added_resident_basis': added, 'manifest_sha256_before': before, 'manifest_sha256_after': sha(mp), 'dds_checked': len(dds), 'removed': removed}
    prev = json.loads((rep / 'seal.json').read_text) if (rep / 'seal.json').is_file else None
    if prev and prev.get('removed') and not removed: rec['removed'] = prev['removed']; rec['note'] = 'already sealed; first seal record kept'
    (rep / 'seal.json').write_text(json.dumps(rec, indent=2) + '\n')
    print(f'sealed {pack}: {len(dds)} DDS equal to the journal; manifest {before[:12]} -> {rec["manifest_sha256_after"][:12]}; removed {sorted(removed)}')

if __name__ == '__main__':
    main
```

**Listagem — 9. texpack_dist.py — Empacotador reproduzível de ZIP sem compressão com data 1980-01-01 e readback exato byte a byte** (Python 3 · 54 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""One release zip of a finished pack, in the shape the launcher's pack link reads (launcher/trilogy_mode.inc pack_scan / probe_pack:
a folder with tier folders and manifest.json; the manifest's first "keys_version" and "game" within its first 16 KB).

  texpack_dist.py OUT.zip PACK_DIR ARC_ROOT [--add FILE=ARCNAME ...] [--check-platform linux|windows|android --packrule PATH]
REPRODUCIBLE: the pack must be sealed (texpack_seal.py: no run-dependent field in the files); members sorted by name, all STORED, fixed
time 1980-01-01, mode 0644, create_system 3: the same files give the same zip sha256 on any machine on any day. Written to OUT.zip.part
and renamed. Then the zip is read back: every member's CRC, every DDS byte-equal to the pack folder, and (with --check-platform) the 3.8
gate's pack part run on the zip itself. Prints the zip's size and sha256.
"""
import hashlib, json, os, sys, zipfile
from pathlib import Path

def main:
    a = sys.argv[1:]; adds = []; plat = None; packrule = None
    while '--add' in a: i = a.index('--add'); adds.append(a[i + 1].split('=', 1)); del a[i:i + 2]
    if '--check-platform' in a: i = a.index('--check-platform'); plat = a[i + 1]; del a[i:i + 2]
    if '--packrule' in a: i = a.index('--packrule'); packrule = a[i + 1]; del a[i:i + 2]
    out, pack, root = Path(a[0]), Path(a[1]), a[2]
    if out.exists: sys.exit(f'{out} exists: choose a new name')
    files = sorted(p for p in pack.rglob('*') if p.is_file)
    head = (pack / 'manifest.json').read_bytes[:16384]
    if b'"game"' not in head or (b'"keys_version"' not in head and 'pack_profile' not in json.loads((pack / 'manifest.json').read_text)): sys.exit('manifest.json lacks "game" / "keys_version" in its first 16 KB (the launcher reads only those)')
    if json.loads((pack / 'manifest.json').read_text).get('sealed') != 'texpack-seal-v2': sys.exit('the pack is not sealed: run texpack_seal.py PACK REPORT first (reproducible zips)')
    # REPRODUCIBLE (Nimbus build contract:: members sorted by name, every member STORED (no compressor version can change a byte), fixed time
    # 1980-01-01 00:00:00, fixed mode 0644 regular file, create_system 3, no extra fields: the same files give the same zip on any machine.
    members = sorted([(root + '/' + p.relative_to(pack).as_posix, p) for p in files] + [(root + '/' + arc, Path(src)) for src, arc in adds])
    if len({m[0] for m in members}) != len(members): sys.exit('duplicate member names')
    with zipfile.ZipFile(str(out) + '.part', 'w', allowZip64=True) as z:
        for arc, p in members:
            zi = zipfile.ZipInfo(arc, date_time=(1980, 1, 1, 0, 0, 0)); zi.compress_type = zipfile.ZIP_STORED; zi.create_system = 3; zi.external_attr = 0o100644 << 16
            z.writestr(zi, p.read_bytes)
    os.replace(str(out) + '.part', out)
    with zipfile.ZipFile(out) as z:
        bad = z.testzip
        if bad: sys.exit('CRC error in ' + bad)
        names = set(z.namelist); n = 0
        for p in files:
            arc = root + '/' + p.relative_to(pack).as_posix
            if arc not in names: sys.exit('missing member ' + arc)
            if p.suffix.lower == '.dds':
                if z.read(arc) != p.read_bytes: sys.exit('member differs ' + arc)
                n += 1
    if plat:
        sys.path.insert(0, str(Path(packrule).parent)); import pack_check
        r = pack_check.check_pack(out, plat); print(('ok   ' if r['ok'] else 'FAIL ') + 'pack_check pack part on the zip: ' + '; '.join(r['why']) if r['why'] else 'ok')
    h = hashlib.sha256
    with open(out, 'rb') as f:
        for blk in iter(lambda: f.read(1 << 20), b''): h.update(blk)
    print(f'{out.name}\t{out.stat.st_size}\t{h.hexdigest}\t{len(files) + len(adds)} members, {n} DDS byte-equal to the pack folder, testzip ok')

if __name__ == '__main__':
    main
```

---

<!-- Capítulo 7: Som e vídeos -->

*Capítulo 7 · Som e vídeos*

# Som e vídeos

Um port com a imagem certa e o som errado continua parecendo quebrado. Este capítulo mostra como os nossos ports reproduzem exatamente o hardware de áudio de cada console, com aritmética inteira sobre tempo virtual, para que o som seja idêntico num PC e num celular. Ele mostra por que o áudio faz parte do determinismo e de todo save state, como o decodificador certo é escolhido por uma ferramenta, e não por um nome de arquivo, e como os vídeos continuam sendo do próprio jogo enquanto uma camada compartilhada coloca quadros HD no lugar.

GameCube · mixer do DSP · GBA · PWM + PSG · PSP · SAS + codecs · PS2 · SPU2 + IOP · Pacotes de vídeos HD · Inclui código de referência reutilizável

*Seção 01 · Primeiros princípios de engenharia*

## O som faz parte do estado do jogo

Os jogos esperam pelo próprio som. Um sequenciador avança pelo relógio de áudio, uma cutscene espera uma fala terminar, um loop de streaming decide o que carregar em seguida pelo ponto a que a reprodução já chegou. Por isso o áudio não é algo que você possa tocar “mais ou menos certo”: se o modelo se desvia, o jogo se desvia, e dois dispositivos numa partida online discordam. Todo modelo de áudio deste capítulo segue quatro regras:

**Aritmética inteira.** O processador de som do PS2, as vozes do PSP, o mixer do GameCube e o decodificador de streams do disco usam só aritmética inteira, com os deslocamentos escritos por extenso para que o tratamento de números negativos de nenhum compilador possa mudar uma amostra. Os decodificadores de áudio comprimido do PSP usam ponto flutuante, mas numa ordem fixa, com a contração desligada e as tabelas armazenadas como padrões de bits, e por isso são idênticos bit a bit em qualquer lugar.

**Tempo virtual.** Nada lê o relógio do host. O processador de E/S do PS2 roda só a partir do escalonador da CPU principal, a uma amostra a cada 6,144 ciclos da CPU principal (48 kHz). A saída do PSP acorda em tempos virtuais exatos a 44.1 kHz. O som do GBA é conduzido por marcas de tempo em ciclos vindas do host.

**Em todo save state.** Toda voz, envelope, buffer circular e registro de decodificador é salvo e restaurado. Um estado inicial captura tudo isso, por isso **qualquer mudança num modelo de som significa refazer todos os estados iniciais**.

**Erro explícito, nunca silêncio.** Um microcódigo não suportado, um componente de áudio ausente ou um formato desconhecido interrompe a execução com uma mensagem. Um fallback silencioso já escondeu um componente ausente até que uma comparação de digest com outra plataforma o revelou.

*Figura 1 — Exato até o último passo: só o reamostrador do dispositivo fica fora do jogo determinístico.*

> Rótulos do diagrama: DO CÓDIGO GUEST AO ALTO-FALANTE · EXATO ATÉ O ÚLTIMO PASSO · 01 · CÓDIGO GUEST · O sequenciador, streamer · e mixer do jogo, elevados · 02 · MODELO DO HARDWARE · Inteiros, tempo virtual, · salvo em todo estado · 03 · BUFFER DO HOST · Cerca de 40 ms na fila, · um hash de cada amostra · 04 · DISPOSITIVO · Reamostrado à taxa do · dispositivo; único passo inexato · Tudo até o buffer do host é idêntico bit a bit em x86-64 e arm64, e o hash do buffer prova isso.

*Seção 02 · GameCube*

## GameCube: o DSP, modelado de forma nativa

No GameCube, os mixers, o streaming e o sequenciador de música do próprio jogo são código guest recompilado. O que o host fornece de forma nativa é o DSP com que o jogo conversa: a mailbox, o microcódigo que o jogo envia, o mixer de vozes que esse microcódigo teria executado, a temporização do DMA da memória de amostras e o decodificador do áudio transmitido direto do disco.

**Identifique o microcódigo, depois atenda a ele.** O jogo envia o microcódigo do DSP pela mailbox. O host calcula o hash dele e o procura num catálogo de 30 impressões digitais conhecidas, agrupadas em cinco famílias. Só a família que os nossos jogos usam está implementada; qualquer outra interrompe a execução. Budokai e Sagas enviam um microcódigo de 7,872 bytes, Budokai 2 envia outro de 7,936 bytes, e os dois são atendidos pelo mesmo mixer.

**O mixer.** 160 amostras por lista de comandos (5 ms a 32 kHz), 9 barramentos, decodificação ADPCM com um preditor de 11 bits limitado a ±32,767, um reamostrador polifásico de 4 taps e um compressor, com um caminho vetorial para ganhar velocidade. A mensagem de lista concluída volta após um número fixo de ciclos, como voltaria a do DSP real.

**Áudio transmitido do disco.** Um quadro de disco de 32 bytes vira 28 amostras estéreo por meio de quatro filtros ADPCM e um deslocamento explícito com arredondamento para baixo (mostrado na Seção 11). O host lê o disco através de um cache de 32 KiB.

**Por que a thread de trabalho fica desligada.** Mixar numa segunda thread foi testado. O prazo dela era medido em ciclos do guest, e o salto de ociosidade avança o tempo do guest em blocos, então a thread da CPU esperou 41,622 vezes (3.2 s) e perdeu 9.3% de velocidade. Ela continua desligada por padrão.

*Seção 03 · Game Boy Advance*

## Game Boy Advance: PWM, FIFOs e PSG

O som do GBA é totalmente nativo: duas FIFOs de direct sound de 32 bytes, alimentadas por DMA quando ficam quase vazias, estouros de timer vindos do host que cadenciam a saída das amostras, e os quatro canais de tom clássicos (dois de onda quadrada, onda, ruído), avançados por eventos em vez de amostra por amostra. O período do PWM dá 32,768 Hz por padrão. Todo o estado é um blob versionado de 537 bytes dentro do snapshot da máquina, e carregá-lo verifica cada campo. Um host que entrega um tempo anterior ao último recebe um erro, não um palpite.

*Seção 04 · PSP*

## PSP: vozes, codecs e um componente separado

**Saída e vozes.** Oito canais de saída mais uma segunda saída, num relógio de 44.1 kHz, com um buffer circular de 16,384 quadros e conversão exata entre nanossegundos e quadros. O processador de vozes roda 32 vozes no formato ADPCM do console, com reamostragem linear em fração de 12 bits. Uma saída bloqueante acorda num tempo virtual exato (mostrado na Seção 11).

**Os formatos comprimidos.** Os jogos guardam músicas e vozes nos formatos de áudio comprimido do próprio console: um mais antigo e simples e um mais novo. O formato simples tem um decodificador clean-room na árvore. O mais novo é decodificado pelo nosso próprio código de síntese com um componente compilado à parte, que é compilado por plataforma na máquina de build e nunca vai para o controle de versão.

**Uma ferramenta decide, não um nome de arquivo.** Quem decide se um jogo precisa do componente é uma ferramenta de necessidade, com base em dois tipos de evidência: o código do jogo chama o decodificador *e* o disco contém dados nesse formato, procurados também dentro de contêineres. Um jogo que precisa do componente e não o tem para de forma explícita; o silêncio só é permitido por uma chave de desenvolvimento.

**Medido.** Tag Team: 8,318 de 8,318 streams decodificados com 0 erros, no máximo 1 LSB de diferença da referência, cerca de 710× o tempo real em x86 e 284× no RP5. Another Road: 1,439 de 1,439 streams no formato mais novo, com PCM idêntico byte a byte em x86 e arm64.

*Seção 05 · PlayStation 2*

## PlayStation 2: SPU2 e o processador de E/S

No PS2, os drivers de som rodam no processador de E/S como módulos carregados do disco. Esses módulos são elevados como o executável principal, religados a partir do disco do próprio jogador e verificados por hash quando o jogo os carrega. Abaixo deles fica um modelo nativo, só com inteiros, do processador de som: dois cores de 24 vozes, 2 MB de memória de amostras, envelopes ADSR, ADPCM, uma tabela de interpolação gaussiana de 512 entradas e reverb com um filtro de 39 taps em meia taxa. Um bloco de estatísticas conta tudo o que o modelo não cobre, para que uma lacuna fique visível em vez de silenciosa.

| Medido | Resultado |
|---|---|
| Entre plataformas | O mesmo hash de áudio em todos os 55 pontos de verificação em x86, Windows e arm64 |
| Tabela de interpolação | 512 de 512 entradas coincidem com a tabela publicada |
| Custo | Todo o caminho de áudio fica abaixo de 0.5% de um quadro de luta |
| Uma correção do latch | Um hash de 42,000 quadros de Infinite World inalterado pela correção do latch de loop |

*Seção 06 · Saída*

## Do modelo ao alto-falante

Todo console entrega suas amostras ao sink de áudio do renderizador compartilhado: um stream por canal, reamostrado à taxa do dispositivo, descartando blocos se mais de 150 ms chegarem a ficar na fila. Os hosts do PS2 e do PSP cadenciam seus próprios buffers circulares antes dele: cerca de 40 ms na fila, com teto de 120 ms, e silêncio pré-carregado uma vez depois de uma falta de dados. O buffer circular do PS2 é esvaziado a cada 4 ms em uma thread própria e calcula o hash de toda amostra que emite, e é assim que se prova a identidade entre arquiteturas.

> **Android em segundo plano**
>
> Quando o app vai para o segundo plano, os streams de áudio são fechados, não pausados: um stream pausado mantinha acordado o caminho de áudio do dispositivo. Na volta há um fade-in de 10 ms.

*Seção 07 · Vídeo full-motion*

## Vídeos: o jogo os reproduz, nós trocamos os quadros

Nunca substituímos o reprodutor de vídeo de um jogo. O jogo recompilado continua lendo, decodificando e cronometrando o próprio vídeo e tocando o próprio som. O host só informa **qual vídeo e qual quadro** estão na tela, e o renderizador troca essa imagem inteira pelo quadro HD correspondente de um pacote de vídeos. Se o quadro HD estiver mais de dois quadros atrasado, o original aparece no lugar, então um dispositivo lento nunca trava o jogo.

| Console | No disco | Como o host sabe o quadro |
|---|---|---|
| [GameCube] | Um formato de vídeo licenciado, decodificado pelo próprio código nativo do jogo | Varre a tabela de arquivos em busca de intervalos de vídeo no boot; encontra a struct do reprodutor na RAM pela largura, altura e contagem de quadros e lê o número do quadro a cada campo |
| [PSP] | H.264 no contêiner de vídeo do console, decodificado pela nossa camada de sistema com um decodificador de código aberto | Um quadro mostra a imagem P exatamente quando usa como textura o buffer em que P foi decodificada; nada é contado nem adivinhado |
| [PS2] | Streams MPEG-2, decodificados pelo próprio código do jogo na unidade de processamento de imagem modelada | Quadro = a k-ésima imagem inteira convertida desde o início do vídeo, mostrada quando o upload gráfico lê o buffer dela |
| [GBA] | Sem vídeo | Uma varredura da ROM inteira prova isso |

Para manter os save states exatos enquanto um vídeo toca, a camada do PSP realimenta, depois de um carregamento, os bytes desde o último quadro-chave. No PS2, os relatórios de vídeo entram na fila junto com a imagem a que pertencem, então cada relatório é aplicado exatamente àquela imagem.

*Seção 08 · Vídeos HD*

## Pacotes de vídeos HD

**Como um pacote é feito.** Extraia todos os vídeos em quadros PNG e áudio sem perdas. Faça upscale de 4× com um único modelo numa só passada e depois codifique duas vezes: AV1 para PC e HEVC para Android. As contagens de quadros devem ser iguais às do disco, e o PSNR em RGB deve chegar a 36 dB no primeiro quadro, no do meio e no último. Cutscenes menores podem ser centralizadas antes num quadro preto de tamanho cheio.

**Como um pacote é vinculado.** Um manifesto nomeia o jogo e cada vídeo, com seus quadros, tamanho e taxa. O launcher tem um slot de vídeo por jogo e aceita um pacote apenas pelo id de jogo do manifesto, nunca pelo nome do arquivo. O desktop aceita o pacote AV1, o Android o pacote HEVC, e cada um recusa o outro.

**A regra.** Todo jogo com vídeos tem vídeos HD, decodificados em hardware no Android, e os vídeos de um jogo nunca rodam abaixo do tempo real em nenhum dispositivo suportado. AV1 por software custou 79 ms (RP5) e 152 ms (RG Slide) de CPU por quadro; HEVC por hardware, 5.6 e 33.7 ms. É por isso que o Android usa HEVC.

**Calibração no Android.** Ao carregar o pacote, o reprodutor decodifica um quadro de duas formas e usa o caminho mais rápido só se as duas forem iguais byte a byte. O decodificador de um portátil gravava um formato em tiles que o reprodutor lia como linear, gerando uma imagem verde piscando, até a calibração pegar o problema.

| Jogo | Vídeos | Quadros |
|---|---|---|
| [GC] Sagas | 52 | 57,999 (pacote em 2560×1920, AV1 1.30 GB) |
| [PS2] Yu Yu Hakusho Forever | 77 | 83,436 |
| [PS2] Infinite World | 38 | 56,845 |
| [PS2] Ultimate Ninja 5 | 11 | 25,654 |
| [PSP] Ridge Racer 2 | 14 | 39,185 (quatro introduções em idiomas diferentes compartilham um arquivo: idênticas pixel a pixel ao longo de 1,710 quadros) |

*Seção 09 · Manual de sobrevivência*

## Armadilhas que custaram horas de verdade

- **1. Cinco horas de tentativa e erro** *(PSP · Bleach)* A decodificação joint stereo foi adivinhada por cinco horas, sem que as referências fossem lidas. Cinco bits depois do ganho lateral são uma contagem tonal, não preenchimento. Leia o formato primeiro.

- **2. Um codec decidido por uma contagem de arquivos** *(PSP · Bleach)* Os streams foram lidos como o formato mais novo; a ferramenta de necessidade dizia que era o simples. Pergunte à ferramenta.

- **3. Um fallback silencioso** *(PSP · Ridge Racer 2)* Músicas e vozes ficavam mudas nos pacotes de teste de Linux e Windows; só uma divergência de digest em relação ao Android revelou isso. Componentes ausentes agora param a execução de forma explícita.

- **4. Vídeos escondidos dentro de um contêiner** *(PSP · Gundam)* A ferramenta de necessidade olhava só os arquivos de vídeo do nível superior, então o jogo foi lançado sem o componente de áudio e parava em todo vídeo nos desktops. Agora ela procura também dentro de contêineres.

- **5. Um estado inicial feito antes de uma correção de som** *(PS2 · Super DBZ)* A correção do loop entrou, mas o Quick Play continuou repetindo palavras até o estado inicial ser refeito. Refaça todos os estados depois de qualquer mudança de som.

- **6. Sons de reprodução única que tocavam em loop para sempre** *(PS2 · SPU2)* O latch de loop era limpo no key-on atrasado em vez de na escrita do registrador.

- **7. Nenhum efeito sonoro chegava a começar** *(PSP · vozes)* A condição “tocada até o fim”, sozinha, fazia toda voz parecer ocupada; uma flag de fim de reprodução única precisa encerrar a voz mesmo quando o loop está ativado.

- **8. Dados reais usam filtros que a especificação não usa** *(PSP · Ridge Racer 2)* Bytes de cabeçalho gravados no buffer circular de vozes pareciam filtros ADPCM acima de 4 e paravam uma corrida após 7m44s. Agora eles são decodificados como filtro 0 e contados.

- **9. Um vídeo que terminou cedo demais duas vezes** *(GC e PS2)* Os reprodutores leem adiantado, então um vídeo termina 20 campos depois que seu número de quadro para, e não quando as leituras do disco param. No PS2, a chamada de fim chegou a cortar o último quadro, até os relatórios passarem a entrar na fila com suas imagens.

- **10. Vídeos HD que nunca apareciam** *(PSP · Ridge Racer 2)* O ponto de entrada do PSP nunca foi exportado, e todo nome de vídeo recebia a extensão errada no final. Nomes que já têm extensão agora são usados como estão.

*Seção 10 · Traga o seu próprio jogo*

## O que você pode copiar agora mesmo

**Saída em tempo virtual.** Uma saída de áudio bloqueante que acorda num tempo virtual exato em vez de usar o relógio do host: determinística por construção.

**Envelopes inteiros.** O envelope de um processador de som como tabelas de inteiros e uma máquina de estados: idêntico em qualquer CPU.

**Troque quadros, não reprodutores.** Deixe o jogo reproduzir o próprio vídeo e informar o quadro; troque só a imagem. A temporização e o som do jogo nunca mudam.

**Pacotes verificados pelo manifesto.** Aceite um pacote pelo id de jogo que está dentro dele, nunca pelo nome do arquivo, e recuse o codec errado para a plataforma.

*Seção 11 · Código completo e reutilizável do kit de ferramentas Nimbus*

## Código de referência reutilizável (linha a linha)

Cada listagem é um arquivo completo do Nimbus ou um trecho marcado com seus números de linha. Comentários que citavam revisores internos ou um produto foram encurtados; nenhuma linha de código foi alterada. Os caminhos são relativos à árvore de código-fonte.

**Listagem — 1. runtime/nimbus-psp-hle/src/audio_hle/audio_out.c — Saída determinística em tempo virtual** (C · 142 linhas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// sceAudio: 8 normal channels (sceAudioChReserve / sceAudioOutputBlocking) and the Output2 channel (index 8).
// Model (deterministic, virtual time): every channel owns a queue of 44.1 kHz stereo frames. A blocking output copies the block into
// the queue at call time (so the guest buffer is free at once, as with the HLE-1 rule), applies the volume, and returns when at most
// `lead_blocks` blocks of this size are still queued. Queues are consumed one frame per output frame (nimbus_psp_audio_advance), so in
// steady state one call takes sample_count/44100 s of virtual time; the first `lead_blocks` calls return at once.
#include "audio_internal.h"

static int valid_count(uint32_t n) { return n >= 64 && n <= AUD_MAX_BLOCK && (n % 64u) == 0; }

static int enqueue_block(NimbusPspCtx* c, NimbusPspAudio* a, AudChan* ch, uint32_t vl, uint32_t vr, uint32_t buf, const char* who, int nonblock) {
  uint32_t n = ch->sample_count;
  uint32_t bytes = n * (ch->mono ? 2u : 4u);
  const uint8_t* src = NULL;
  if (buf) {
    src = aud_ptr(c, buf, bytes);
    if (!src) return aud_stop(c, a, 0, who, "sample buffer 0x%08x (%u bytes) is not guest memory", buf, bytes);
  }
  if (nonblock && ch->qlen + n > AUD_QCAP) { AUD_RET(c, 0); return NIMBUS_PSP_RUN; }   /* non-blocking output into a full queue: the block is dropped (UNVERIFIED) */
  if (ch->qlen + n > AUD_QCAP) return aud_stop(c, a, 1, who, "output queue overflow (%u queued + %u): more than 3 blocks in flight", ch->qlen, n);
  nimbus_psp_audio_advance(a, a->cfg.host.now_ns(a->cfg.host.user));
  for (uint32_t i = 0; i < n; i++) {
    int32_t l = 0, r = 0;                                   /* buf == NULL: a silent block (the game does this) */
    if (src) {
      if (ch->mono) { int16_t s = (int16_t)(uint16_t)(src[i * 2] | src[i * 2 + 1] << 8); l = r = s; }
      else {
        l = (int16_t)(uint16_t)(src[i * 4] | src[i * 4 + 1] << 8);
        r = (int16_t)(uint16_t)(src[i * 4 + 2] | src[i * 4 + 3] << 8);
      }
    }
    int64_t pl = ((int64_t)l * vl) / 0x8000, pr = ((int64_t)r * vr) / 0x8000;   /* C division: truncates toward zero, symmetric */
    uint32_t w = (ch->qhead + ch->qlen + i) % AUD_QCAP;
    ch->q[w * 2] = aud_clamp16(pl); ch->q[w * 2 + 1] = aud_clamp16(pr);
  }
  ch->qlen += n;
  uint64_t lead = (uint64_t)a->cfg.lead_blocks * n;
  uint64_t need = ch->qlen > lead ? ch->qlen - lead : 0;
  AUD_RET(c, 0);
  if (!need || nonblock) return NIMBUS_PSP_RUN;
  uint64_t wake = nimbus_psp_audio_frames_to_ns(a->out.frames_out + need);
  return a->cfg.host.sleep_until(a->cfg.host.user, c, wake);
}

/* sceAudioOutput2Reserve(sampleCount) */
int aud_sceAudioOutput2Reserve(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudChan* ch = &a->out.ch[AUD_CH_OUT2];
  uint32_t n = AUD_A0(c);
  if (!n || (n % 64u)) { AUD_RET(c, AUD_E_NOT_ALIGNED); return NIMBUS_PSP_RUN; }
  if (!valid_count(n)) return aud_stop(c, a, 1, "sceAudioOutput2Reserve", "sampleCount %u > %u not supported", n, AUD_MAX_BLOCK);
  if (ch->reserved) { AUD_RET(c, AUD_E_CH_BUSY); return NIMBUS_PSP_RUN; }
  ch->reserved = 1; ch->mono = 0; ch->sample_count = n; ch->qhead = ch->qlen = 0; ch->vol_l = ch->vol_r = 0x8000;
  AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
int aud_sceAudioOutput2Release(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudChan* ch = &a->out.ch[AUD_CH_OUT2];
  if (!ch->reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  memset(ch, 0, offsetof(AudChan, q)); ch->vol_l = ch->vol_r = 0x8000; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
/* sceAudioOutput2OutputBlocking(vol, buf): vol 0..0x8000 (0x8000 = unity) */
int aud_sceAudioOutput2OutputBlocking(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudChan* ch = &a->out.ch[AUD_CH_OUT2];
  uint32_t vol = AUD_A0(c);
  if (!ch->reserved) { AUD_RET(c, AUD_E_CH_NOT_INIT); return NIMBUS_PSP_RUN; }
  if (vol > 0x8000u) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  return enqueue_block(c, a, ch, vol, vol, AUD_A1(c), "sceAudioOutput2OutputBlocking", 0);
}

/* sceAudioChReserve(channel, sampleCount, format): channel -1 = first free; format 0 stereo, 0x10 mono. Returns the channel. */
int aud_sceAudioChReserve(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudOut* o = &a->out;
  int32_t chn = (int32_t)AUD_A0(c); uint32_t n = AUD_A1(c), fmt = AUD_A2(c);
  if (chn < -1 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  if (fmt != 0 && fmt != 0x10) { AUD_RET(c, AUD_E_INVALID_FORMAT); return NIMBUS_PSP_RUN; }
  if (!n || (n % 64u)) { AUD_RET(c, AUD_E_NOT_ALIGNED); return NIMBUS_PSP_RUN; }
  if (!valid_count(n)) return aud_stop(c, a, 1, "sceAudioChReserve", "sampleCount %u > %u not supported", n, AUD_MAX_BLOCK);
  if (chn == -1) { for (int i = 0; i < 8; i++) if (!o->ch[i].reserved) { chn = i; break; } if (chn < 0) { AUD_RET(c, AUD_E_NO_CHANNELS); return NIMBUS_PSP_RUN; } }
  else if (o->ch[chn].reserved) { AUD_RET(c, AUD_E_CH_BUSY); return NIMBUS_PSP_RUN; }
  AudChan* ch = &o->ch[chn];
  memset(ch, 0, offsetof(AudChan, q));
  ch->reserved = 1; ch->mono = fmt == 0x10; ch->sample_count = n; ch->vol_l = ch->vol_r = 0x8000;
  AUD_RET(c, chn); return NIMBUS_PSP_RUN;
}
int aud_sceAudioChRelease(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  memset(ch, 0, offsetof(AudChan, q)); ch->vol_l = ch->vol_r = 0x8000; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
/* sceAudioOutputBlocking(channel, vol, buf): vol 0..0xFFFF, 0x8000 = unity (both sides) */
int aud_sceAudioOutputBlocking(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t vol = AUD_A1(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_CH_NOT_INIT); return NIMBUS_PSP_RUN; }
  if (vol > 0xFFFFu) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  return enqueue_block(c, a, ch, vol, vol, AUD_A2(c), "sceAudioOutputBlocking", 0);
}
/* sceAudioChangeChannelVolume(channel, volL, volR) */
int aud_sceAudioChangeChannelVolume(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  if (AUD_A1(c) > 0xFFFFu || AUD_A2(c) > 0xFFFFu) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  ch->vol_l = AUD_A1(c); ch->vol_r = AUD_A2(c); AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
/* sceAudioGetChannelRestLength(channel): frames still queued */
int aud_sceAudioGetChannelRestLength(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  nimbus_psp_audio_advance(a, a->cfg.host.now_ns(a->cfg.host.user));
  AUD_RET(c, a->out.ch[chn].qlen); return NIMBUS_PSP_RUN;
}
int aud_sceAudioSetChannelDataLen(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t n = AUD_A1(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  if (!a->out.ch[chn].reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  if (!n || (n % 64u)) { AUD_RET(c, AUD_E_NOT_ALIGNED); return NIMBUS_PSP_RUN; }
  if (!valid_count(n)) return aud_stop(c, a, 1, "sceAudioSetChannelDataLen", "sampleCount %u outside 64..%u not supported", n, AUD_MAX_BLOCK);
  a->out.ch[chn].sample_count = n; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
int aud_sceAudioChangeChannelConfig(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t fmt = AUD_A1(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  if (!a->out.ch[chn].reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  if (fmt != 0 && fmt != 0x10) { AUD_RET(c, AUD_E_INVALID_FORMAT); return NIMBUS_PSP_RUN; }
  a->out.ch[chn].mono = fmt == 0x10; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}

/* sceAudioOutputPannedBlocking(channel, leftVol, rightVol, buf) / sceAudioOutputPanned (same arguments, does not wait): each side
 * 0..0xFFFF, 0x8000 = unity; a mono channel feeds both sides from the one sample. Pan is two independent gains (no extra pan law). */
static int panned(NimbusPspCtx* c, const char* who, int nonblock) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t vl = AUD_A1(c), vr = AUD_A2(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_CH_NOT_INIT); return NIMBUS_PSP_RUN; }
  if (vl > 0xFFFFu || vr > 0xFFFFu) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  return enqueue_block(c, a, ch, vl, vr, AUD_A3(c), who, nonblock);
}
int aud_sceAudioOutputPannedBlocking(NimbusPspCtx* c) { return panned(c, "sceAudioOutputPannedBlocking", 0); }
int aud_sceAudioOutputPanned(NimbusPspCtx* c) { return panned(c, "sceAudioOutputPanned", 1); }
```

**Listagem — 2. runtime/nimbus-ps2-hle/src/ps2_spu2.c lines 330–453 — Envelopes inteiros** (C · 124 linhas)

```c
/* ------------------------------------------------------------- envelope */
/* psx-spx "SPU Envelope": one engine for ADSR and volume sweeps.
 *   shift = rate>>2; step = (inc ? 7-(rate&3) : -8+(rate&3)) << max(0,11-shift)
 *   cycles = 1 << max(0,shift-11)
 *   exponential increase and level > 0x6000: cycles *= 4
 *   exponential decrease: step = (step*level) >> 15
 *   every `cycles` ticks: level += step, saturate 0..0x7FFF                                       */
/* envelope engine tables, generated from the formula below: step magnitude (<< max(0,11-shift))
 * and cycle count (1 << max(0,shift-11)) per 7-bit rate */
static const int32_t g_env_inc[128] = {
    14336, 12288, 10240, 8192, 7168, 6144, 5120, 4096,
    3584, 3072, 2560, 2048, 1792, 1536, 1280, 1024,
    896, 768, 640, 512, 448, 384, 320, 256,
    224, 192, 160, 128, 112, 96, 80, 64,
    56, 48, 40, 32, 28, 24, 20, 16,
    14, 12, 10, 8, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
};
static const int32_t g_env_dec[128] = {
    -16384, -14336, -12288, -10240, -8192, -7168, -6144, -5120,
    -4096, -3584, -3072, -2560, -2048, -1792, -1536, -1280,
    -1024, -896, -768, -640, -512, -448, -384, -320,
    -256, -224, -192, -160, -128, -112, -96, -80,
    -64, -56, -48, -40, -32, -28, -24, -20,
    -16, -14, -12, -10, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
};
static const uint32_t g_env_cyc[128] = {
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 4, 4, 4, 4,
    8, 8, 8, 8, 16, 16, 16, 16,
    32, 32, 32, 32, 64, 64, 64, 64,
    128, 128, 128, 128, 256, 256, 256, 256,
    512, 512, 512, 512, 1024, 1024, 1024, 1024,
    2048, 2048, 2048, 2048, 4096, 4096, 4096, 4096,
    8192, 8192, 8192, 8192, 16384, 16384, 16384, 16384,
    32768, 32768, 32768, 32768, 65536, 65536, 65536, 65536,
    131072, 131072, 131072, 131072, 262144, 262144, 262144, 262144,
    524288, 524288, 524288, 524288, 1048576, 1048576, 1048576, 1048576,
};
static inline int32_t env_advance(int32_t level, uint32_t* cnt, uint32_t rate, int dec, int ex)
{
    uint32_t cyc = g_env_cyc[rate];
    int32_t step = dec ? g_env_dec[rate] : g_env_inc[rate];
    if (ex) {
        if (!dec) {
            if (level > 0x6000) cyc <<= 2;
        } else {
            step = asr(step * level, 15);
        }
    }
    if (++*cnt < cyc) return level;
    *cnt = 0;
    level += step;
    if (level < 0) level = 0;
    if (level > 0x7FFF) level = 0x7FFF;
    return level;
}

static void sweep_write(Ps2Spu2* s, Sweep* w, uint16_t v)
{
    w->reg = v;
    if (!(v & 0x8000u)) {
        int32_t cur = s16((uint32_t)v << 1);  /* fixed volume: 15-bit signed value * 2 */
        int32_t lv = cur < 0 ? -cur : cur;
        w->cur = (int16_t)cur;
        w->level = lv > 0x7FFF ? 0x7FFF : lv;
    } else {
        w->cnt = 0;
        if (v & 0x1000u) s->st.sweep_phase_neg++;
    }
}
static inline void sweep_tick(Sweep* w)
{
    uint32_t r = w->reg;
    if (!(r & 0x8000u)) return;
    w->level = env_advance(w->level, &w->cnt, r & 0x7Fu, (int)((r >> 13) & 1u), (int)((r >> 14) & 1u));
    w->cur = (int16_t)((r & 0x1000u) ? -w->level : w->level);
}

static inline void adsr_tick(Voice* vo)
{
    switch (vo->phase) {
    case PH_ATTACK:
        vo->env = env_advance(vo->env, &vo->envcnt, (vo->adsr1 >> 8) & 0x7Fu, 0, (int)(vo->adsr1 >> 15));
        if (vo->env >= 0x7FFF) { vo->phase = PH_DECAY; vo->envcnt = 0; }
        break;
    case PH_DECAY:
        vo->env = env_advance(vo->env, &vo->envcnt, ((vo->adsr1 >> 4) & 0xFu) << 2, 1, 1);
        if (vo->env <= (int32_t)(((vo->adsr1 & 0xFu) + 1u) << 11)) { vo->phase = PH_SUSTAIN; vo->envcnt = 0; }
        break;
    case PH_SUSTAIN:
        vo->env = env_advance(vo->env, &vo->envcnt, (vo->adsr2 >> 6) & 0x7Fu,
                              (int)((vo->adsr2 >> 14) & 1u), (int)(vo->adsr2 >> 15));
        break;
    default: /* release */
        if (vo->env > 0)
            vo->env = env_advance(vo->env, &vo->envcnt, (vo->adsr2 & 0x1Fu) << 2, 1, (int)((vo->adsr2 >> 5) & 1u));
        break;
    }
}
```

**Listagem — 3. runtime/nimbus-gcdev/nimbus_gcdev.c lines 1–94 — Decodificador ADPCM de streams do disco** (C · 94 linhas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
#include "nimbus_gcdev.h"

#include <string.h>

/* --- small numeric helpers ------------------------------------------- */

/* Divide by 2^bits rounding toward negative infinity, for either sign.
   Written out so the result does not depend on how a compiler shifts
   negative values. */
static inline __attribute__((always_inline)) int64_t gcdev_shift_down(int64_t value, unsigned bits)
{
    if (value >= 0 || bits == 0u)
        return value >> bits;
    return -(((-value - 1) >> bits) + 1);
}

static inline __attribute__((always_inline)) int32_t gcdev_limit_sample(int64_t value)
{
    if (value > 32767)
        return 32767;
    if (value < -32768)
        return -32768;
    return (int32_t)value;
}

static inline __attribute__((always_inline)) int32_t gcdev_limit_prediction(int64_t value)
{
    if (value > 2097151)
        return 2097151;
    if (value < -2097152)
        return -2097152;
    return (int32_t)value;
}

/* One step of the card serial generator. Inputs and outputs stay in
   unsigned 64-bit arithmetic. */
static uint64_t gcdev_card_step(uint64_t state)
{
    return (state * UINT64_C(0x41C64E6D) + UINT64_C(0x3039)) >> 16;
}

/* --- DTK stream decoding --------------------------------------------- */

static inline __attribute__((always_inline)) int32_t gcdev_prediction(unsigned filter, int32_t newest, int32_t older)
{
    int64_t wide;

    switch (filter) {
    case 1u:
        wide = (int64_t)newest * 60;
        break;
    case 2u:
        wide = (int64_t)newest * 115 - (int64_t)older * 52;
        break;
    case 3u:
        wide = (int64_t)newest * 98 - (int64_t)older * 55;
        break;
    default:
        wide = 0;
        break;
    }
    return gcdev_limit_prediction(gcdev_shift_down(wide + 32, 6u));
}

static inline __attribute__((always_inline)) int16_t gcdev_one_sample(unsigned filter, unsigned shift, unsigned nibble,
                                int32_t *newest, int32_t *older)
{
    int32_t forecast = gcdev_prediction(filter, *newest, *older);
    int32_t placed = (nibble < 8u) ? (int32_t)(nibble << 12)
                                   : (int32_t)(nibble << 12) - 65536;
    int32_t stepped = (int32_t)gcdev_shift_down(placed, shift);
    int32_t current = (int32_t)((int64_t)stepped * 64 + forecast);

    *older = *newest;
    *newest = current;
    return (int16_t)gcdev_limit_sample(gcdev_shift_down(current, 6u));
}

void nimbus_dtk_decode(NimbusDtkHistory *h, const uint8_t frame[32], int16_t out[56])
{
    unsigned left_filter = (unsigned)(frame[0] >> 4);
    unsigned left_shift = (unsigned)(frame[0] & 0x0F);
    unsigned right_filter = (unsigned)(frame[1] >> 4);
    unsigned right_shift = (unsigned)(frame[1] & 0x0F);
    unsigned i;

    for (i = 0u; i < 28u; i++) {
        uint8_t packed = frame[4u + i];
        out[2u * i] = gcdev_one_sample(left_filter, left_shift,
                                       (unsigned)(packed & 0x0F), &h->l1, &h->l2);
        out[2u * i + 1u] = gcdev_one_sample(right_filter, right_shift,
                                            (unsigned)(packed >> 4), &h->r1, &h->r2);
    }
```

**Listagem — 4. renderer/base/native/sagas/movie_player.cpp lines 67–119 — Carregando um pacote de vídeos** (C++ · 53 linhas)

```cpp
std::size_t MoviePlayer::load_pack(const std::string& dir) {
  std::ifstream f(dir + "/manifest.json");
  if (!f) return 0;
  std::stringstream ss; ss << f.rdbuf(); const std::string j = ss.str();
  if (j.find("nimbus.movies.v1") == std::string::npos) return 0;
  std::size_t p = j.find("\"movies\"");
  while (p != std::string::npos && (p = j.find('{', p)) != std::string::npos) {
    const std::size_t e = j.find('}', p); if (e == std::string::npos) break;
    const std::string name = json_value(j, p, e, "name"), file = json_value(j, p, e, "file");
    if (!name.empty() && !file.empty()) {
      Entry en; en.name = name; en.file = file;
      en.frames = std::uint32_t(std::strtoul(json_value(j, p, e, "frames").c_str(), nullptr, 10));
      en.width = std::uint32_t(std::strtoul(json_value(j, p, e, "width").c_str(), nullptr, 10));
      en.height = std::uint32_t(std::strtoul(json_value(j, p, e, "height").c_str(), nullptr, 10));
      const std::uint32_t fn = std::uint32_t(std::strtoul(json_value(j, p, e, "fps_num").c_str(), nullptr, 10)), fd = std::uint32_t(std::strtoul(json_value(j, p, e, "fps_den").c_str(), nullptr, 10));
      if (fn && fd) { en.fps_num = fn; en.fps_den = fd; }
      // the key is the disc file's basename as the host reports it: an entry name with an extension is used as it is ("RRS2_OP.pmf",
      // "OPENING.PSS"); Sagas' names have none and stand for its disc movie files ("ch01/ch01_1" -> "ch01_1.bik"). (2.2 MOVIE: before, every key got
      // ".bik", so Ridge Racer 2's "RRS2_OP.pmf" became "rrs2_op.pmf.bik" and never matched.)
      const std::size_t slash = name.find_last_of('/');
      const std::string base = lower(slash == std::string::npos ? name : name.substr(slash + 1));
      by_name_[base.find('.') == std::string::npos ? base + ".bik" : base] = en;
    }
    p = e + 1;
  }
  dir_ = dir;
  if (!by_name_.empty() && !worker_.joinable()) worker_ = std::thread([this] { decode_main(); });
  std::fprintf(stderr, "[movies] HD pack %s: %zu movies\n", dir.c_str(), by_name_.size());
  return by_name_.size();
}

void MoviePlayer::set_frame(const char* name, int frame) {
  std::string key = name ? lower(name) : std::string();
  if (!key.empty() && (!by_name_.count(key) || !enabled_.load(std::memory_order_relaxed))) key.clear();  // no HD version (or off): the original shows
  const auto now = std::chrono::steady_clock::now();
  {
    std::lock_guard l(mutex_);
    if (key != want_) {
      report_end_locked(); want_ = key; ready_.clear();
#if !defined(__ANDROID__)
      if (key.empty()) std::vector<Decoded>().swap(spare_);   // 2.4: no movie: the deeper desktop buffer's memory is not kept idle
#endif
    }
    else if (!key.empty() && rep_.last >= 0 && frame < rep_.last) report_end_locked();   // the game went back (a replay): one line per play
    if (!key.empty() && frame >= 0) {
      if (rep_.key.empty()) { rep_.key = key; rep_.first = rep_.last = frame; rep_.t_first = rep_.t_last = now; rep_.first_hd = -1; }
      else if (frame > rep_.last) { rep_.last = frame; rep_.t_last = now; }
    }
    want_frame_ = key.empty() ? -1 : frame;
    showing_ = !key.empty();
  }
  cv_.notify_all();
}
```

**Listagem — 5. launcher/tests/movie_pack_test.c — As regras do slot de vídeo do launcher** (C · 106 linhas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
/* movie_pack_test (2.0 PLUMB, HD movies column): the movie link is a column of the slot table (any game can have a SK_MOV row), and Find My Files recognises a movie pack
 * by its structure and by the game its manifest.json names, never by file or folder names. Synthetic packs only (a few bytes of "video"); zips written by python3.
 * Build with ASan/UBSan like the other launcher tests (build_psp_probe_test.sh). */
#define main launcher_main_unused
#include "../nimbus_launcher.c"
#undef main
#include <assert.h>
#include <stdarg.h>
static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static void sh(const char* fmt, ...) { char c[4000]; va_list a; va_start(a, fmt); vsnprintf(c, sizeof c, fmt, a); va_end(a); int r = system(c); (void)r; }
static void load_games_fixture(void) {
    ngames = 0; FILE* f = fopen("../games.tsv", "r"); if (!f) f = fopen("games.tsv", "r"); assert(f); char line[512];
    while (ngames < MAXG && fgets(line, sizeof line, f)) { char* t = strtok(line, "\t"); if (!t || line[0] == '#') continue; Game* g = &games[ngames++]; memset(g, 0, sizeof *g); snprintf(g->id, sizeof g->id, "%s", t); }
    fclose(f);
}
static int mslot(const char* json) { return movie_slot_from_manifest(json, strlen(json)); }
static void write_pack(const char* root, const char* manifest) {   /* a folder pack: manifest.json + movies/intro.ivf (2 MB of bytes) */
    char p[1500]; snprintf(p, sizeof p, "%s/movies", root); sh("mkdir -p '%s'", p);
    snprintf(p, sizeof p, "%s/manifest.json", root); FILE* f = fopen(p, "w"); assert(f); fputs(manifest, f); fclose(f);
    snprintf(p, sizeof p, "%s/movies/intro.ivf", root); f = fopen(p, "wb"); assert(f); for (int i = 0; i < 512 * 1024; i++) fputs("DKIF", f); fclose(f);   /* 2 MB: Find ignores packs under 1 MB */
}
static int found_slot(const char* dirname, const char* fname) {   /* what Find offers for one entry: its slot, -1 = nothing */
    find_n = 0; fq_entries = 0; fq_curdepth = 0; find_cb(NULL, dirname, fname); return find_n ? find_it[0].slot : -1;
}
int main(void) {
    load_games_fixture(); CHECK(ngames == 16);
    /* ---- the table: a movie row per game is a row of slot_def, found by game id, not by a hard-coded slot number */
    CHECK(NSLOT == 36 && slot_def[28].kind == SK_MOV && !strcmp(slot_def[28].game, "SLES55605") && slot_def[23].kind == SK_MOV && !strcmp(slot_def[23].game, "UCES00422") && slot_def[6].kind == SK_MOV && !strcmp(slot_def[6].game, "GZEE70"));
    CHECK(movie_slot_of_game("SLPS25499") == 35 && slot_game(35) == 15 && !slot_capsule(35));
    CHECK(movie_slot_of_game("NPJH50107") == 0);   /* GvG merge (owner 2026-11-16: GvG ships 2.2 with HD textures only): no HD MOVIES slot; slots 29 / 30 are its disc and pack */
    CHECK(movie_slot_of_game("UCES00422") == 23 && movie_slot_of_game("GZEE70") == 6 && movie_slot_of_game("ULUS10537") == 0 && movie_slot_of_game("") == 0 && movie_slot_of_game("nonsense") == 0);
    CHECK(slot_game(23) >= 0 && slot_game(6) >= 0 && !slot_capsule(23) && slot_capsule(22));   /* the movie link is on the console file group, never the handheld one */
    /* ---- the manifest rules */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\", \"movies\": []}") == 23);
    CHECK(mslot("{\"schema\":\"nimbus.movies.v1\",\"game\":\"SLPS25499\"}") == 35);
    CHECK(mslot("{\n \"schema\": \"nimbus.movies.v1\",\n \"game\": \"GZEE70\",\n \"model\": {\"name\": \"x\"}\n}") == 6);      /* the shipped Sagas pack has the same two fields */
    CHECK(mslot("{\"game\":\"UCES00422\",\"schema\":\"nimbus.movies.v1\"}") == 23);                                              /* any key order, no spaces */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"movies\": []}") == 0);                                                    /* no game: refused, never guessed */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v2\", \"game\": \"UCES00422\"}") == 0 && mslot("{\"game\": \"UCES00422\"}") == 0);   /* other or no schema */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"ULUS10537\"}") == 0);                                            /* a game with no movie row */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"\"}") == 0 && mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": 5}") == 0 && mslot("") == 0 && mslot("not json") == 0);
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"source\": {\"game\": \"UCES00422\"}}") == 0);                              /* a nested game is not the pack's game */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES004220\"}") == 0 && mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"uces00422\"}") == 0);   /* exact id only */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422") == 0);                                              /* truncated */
    { char big[300]; memset(big, 'A', sizeof big - 1); big[sizeof big - 1] = 0; char j[700]; snprintf(j, sizeof j, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"%s\"}", big); CHECK(mslot(j) == 0); }   /* an over-long value never overflows (ASan) */
    for (size_t n = 0; n < 60; n++) { const char* full = "{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\"}"; CHECK(movie_slot_from_manifest(full, n) == 0 || n >= strlen(full) - 1); }   /* every cut-off is refused or complete */
    /* ---- Find My Files: folders. Names mean nothing: the manifest decides */
    char dir[1100]; snprintf(dir, sizeof dir, "%s/nimbus-movie-test-%d", getenv("TMPDIR") ? getenv("TMPDIR") : "/tmp", (int)getpid()); sh("rm -rf '%s'; mkdir -p '%s'", dir, dir);
    char q[1400], r[1400];
    snprintf(q, sizeof q, "%s/found", dir); sh("mkdir -p '%s'", q);
    snprintf(r, sizeof r, "%s/RidgeRacer2HD-Movies", q); write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\"}");
    snprintf(r, sizeof r, "%s/pack-one", q);              write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\"}");   /* a plain name: still ball 23 */
    snprintf(r, sizeof r, "%s/RidgeRacer2-Movies-NoGame", q); write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"movies\": []}");       /* the right NAME, no game id: refused */
    snprintf(r, sizeof r, "%s/Sagas-Movies-WrongGame", q);    write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"ULUS10537\"}"); /* a Sagas name but another game: refused */
    snprintf(r, sizeof r, "%s/sagas-hd", q);                  write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"GZEE70\"}");   /* Sagas by its manifest: ball 6 as before */
    snprintf(r, sizeof r, "%s/yyh-hd", q);                    write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"SLPS25499\"}");
    CHECK(found_slot(q, "RidgeRacer2HD-Movies") == 23);
    CHECK(found_slot(q, "pack-one") == 23);
    CHECK(found_slot(q, "RidgeRacer2-Movies-NoGame") == -1);
    CHECK(found_slot(q, "Sagas-Movies-WrongGame") == -1);
    CHECK(found_slot(q, "sagas-hd") == 6);
    CHECK(found_slot(q, "yyh-hd") == 35);
    /* ---- linking a folder by hand (probe_pack): the manifest must name THIS slot's game, for every game with a movie row */
    { char res[1100], err[300]; snprintf(r, sizeof r, "%s/RidgeRacer2HD-Movies", q);
      CHECK(probe_pack(23, r, res, sizeof res, err, sizeof err) && strstr(res, "RidgeRacer2HD-Movies"));
      CHECK(!probe_pack(6, r, res, sizeof res, err, sizeof err) && strstr(err, "NOT FOR THIS GAME"));                 /* an RR2 pack into the Sagas ball */
      snprintf(r, sizeof r, "%s/sagas-hd", q); CHECK(probe_pack(6, r, res, sizeof res, err, sizeof err));
      CHECK(!probe_pack(23, r, res, sizeof res, err, sizeof err) && strstr(err, "NOT FOR THIS GAME"));                 /* the Sagas pack into the RR2 ball */
      snprintf(r, sizeof r, "%s/yyh-hd", q); CHECK(probe_pack(35, r, res, sizeof res, err, sizeof err) && !probe_pack(23, r, res, sizeof res, err, sizeof err));
      snprintf(r, sizeof r, "%s/RidgeRacer2-Movies-NoGame", q); CHECK(!probe_pack(23, r, res, sizeof res, err, sizeof err) && strstr(err, "NOT FOR THIS GAME"));   /* right name, no game id */
      snprintf(r, sizeof r, "%s/found", dir); CHECK(!probe_pack(23, r, res, sizeof res, err, sizeof err));   /* a folder holding several packs is not a pack */ }
    /* ---- Find My Files: zips (the manifest is read out of the archive) */
    snprintf(r, sizeof r, "%s/mk.py", dir);
    { FILE* f = fopen(r, "w"); assert(f); fputs("import os, sys, zipfile\n"
        "out, game, prefix, extra = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]\n"
        "z = zipfile.ZipFile(out, 'w', zipfile.ZIP_DEFLATED)\n"
        "m = '{\"schema\": \"nimbus.movies.v1\"' + (', \"game\": \"%s\"' % game if game else '') + '}'\n"
        "z.writestr(prefix + 'manifest.json', m)\n"
        "z.writestr(prefix + 'movies/intro.ivf', os.urandom(1500000))\n"
        "for e in extra: z.writestr(e, b'x' * 16)\n"
        "z.close()\n", f); fclose(f); }
    sh("python3 '%s' '%s/RidgeRacer2HD-Movies-Android-2x-lite-x.zip' UCES00422 ''", r, q);   /* android name: not offered on the desktop (it is the Android pack) */
    sh("python3 '%s' '%s/mv-a.zip' UCES00422 ''", r, q);
    sh("python3 '%s' '%s/mv-b.zip' UCES00422 'RidgeRacer2HD-Movies/'", r, q);                  /* one folder down */
    sh("python3 '%s' '%s/RidgeRacer2-nogame.zip' '' ''", r, q);                                /* right name, no game id: refused */
    sh("python3 '%s' '%s/mv-wrong.zip' ULUS10537 ''", r, q);
    sh("python3 '%s' '%s/mv-sagas.zip' GZEE70 ''", r, q);
    sh("python3 '%s' '%s/mv-deep.zip' UCES00422 'a/b/c/'", r, q);                              /* manifest buried two folders down: not a pack root */
    CHECK(found_slot(q, "mv-a.zip") == 23);
    CHECK(found_slot(q, "mv-b.zip") == 23);
    CHECK(found_slot(q, "RidgeRacer2-nogame.zip") == -1);
    CHECK(found_slot(q, "mv-wrong.zip") == -1);
    CHECK(found_slot(q, "mv-sagas.zip") == 6);
    CHECK(found_slot(q, "mv-deep.zip") == -1);
#ifndef __ANDROID__
    CHECK(found_slot(q, "RidgeRacer2HD-Movies-Android-2x-lite-x.zip") == -1);
#endif
    /* a movie zip is never filed as a texture pack and a texture pack never as a movie: textures stay by name */
    CHECK(slot_for_pack("/x/ridgeracer2hd-pc-3x", 0, 0) == 22 && slot_for_pack("/x/ridgeracer2hd-movies", 1, 0) == 0 && slot_for_pack("/x/sagas", 1, 0) == 0 && slot_for_pack("/x/sagas", 0, 0) == 5);
    sh("rm -rf '%s'", dir);
    if (fails) { fprintf(stderr, "%d of %d check(s) failed\n", fails, checks); return 1; }
    printf("movie packs: %d checks passed (slot table, manifest rules incl. refusals, folders, zips).\n", checks);
    return 0;
}
```

---

*TNRP's Declassified Recomp Survival Guide*

# Parte IV · Lançamento

Jogo online entre plataformas, lançamentos que nunca quebram jogos mais antigos e uma engine lançada como vários apps.

---

<!-- Capítulo 8: Levando um jogo recompilado para o online -->

*Capítulo 8 · Online*

# Levando um jogo recompilado para o online

Um jogo recompilado nativamente é determinístico, e isso é tudo de que o jogo online precisa. Se todo dispositivo roda o mesmo código com as mesmas entradas a partir do mesmo estado inicial, todo dispositivo calcula o mesmo jogo, e só as entradas do controle precisam atravessar a rede. Este capítulo mostra como os nossos ports foram para o online em Linux, Windows e Android: lockstep de entrada para os jogos de console do TNRP e rollback no estilo GGPO para os apps independentes de GBA. Ele mostra como escolher o design a partir do próprio jogo, como manter x86-64 e arm64 idênticos bit a bit, a identidade de netplay, os estados iniciais do Quick Match, como levar cabos link e o wireless ad hoc para o online e como caçar as dessincronizações que escapam mesmo assim.

GameCube · lockstep · GBA · rollback · PSP · ad hoc · PS2 · lockstep · Exemplos resolvidos de ports lançados · Inclui código de referência reutilizável

*Seção 01 · Primeiros princípios de engenharia*

## Mesmo código, mesmas entradas, mesmo jogo

Os quatro hosts de console compartilham um único módulo de netplay, escrito para o projeto, sem protocolo de terceiros e sem nada além de libc e zstd. Todo botão online do launcher inicia o jogo pelo mesmo caminho. O módulo transporta um pequeno conjunto de mensagens: hello, welcome, refuse, ping, blob, start, input, bye, desync, resync. Cada pacote de entrada repete os últimos 16 campos, então um pacote perdido não custa nada.

*Figura 1 — Lockstep de entrada com atraso de entrada, o design com que os jogos de console do TNRP são lançados. Os apps independentes de GBA usam rollback (Seção 07).*

> Rótulos do diagrama: LOCKSTEP DE ENTRADA · SÓ OS CONTROLES ATRAVESSAM A REDE · DISPOSITIVO HOST · PORTA 0 · Lê o seu controle no campo F, · agenda a entrada para F + D · e só roda o campo F quando a · entrada de cada par para F chega · DISPOSITIVO CONVIDADO · PORTA 1 · O mesmo console, o mesmo · core, o mesmo estado inicial, · o mesmo par de controles travado · → o mesmo quadro, bit a bit · ENTRADA · por campo, últimos 16 repetidos · DIGEST DE RAM · comparado a cada 60 campos · D vem do tempo de ida e volta medido. Se um digest diferir, o estado do host é enviado e a sessão se ressincroniza.

> **Regras do jogo online**
>
> 1. **Determinismo primeiro.** O jogo online só é tão bom quanto dois dispositivos calculando o mesmo quadro; tudo o que vem abaixo existe para manter isso verdadeiro.
> 2. **Recuse uma incompatibilidade em vez de dessincronizar por causa dela.** Uma imagem de disco, uma versão de core ou configurações diferentes são recusadas no handshake, com uma mensagem que diz o porquê.
> 3. **O menu do jogo nunca pausa uma sessão**, e a velocidade fica travada em 100%.
> 4. **Todo início de um jogo de luta cai direto na partida** pelo Quick Match, num estado inicial feito pelo mesmo host e pelo mesmo core que os jogadores executam.
> 5. **Só o jogo renderizado pelo launcher conta como prova.** Execuções headless cadenciadas já passaram enquanto uma luta em tempo real nunca chegava a uma tela de resultado.

*Seção 02 · Não existe tamanho único*

## Escolha o design a partir do jogo

O design certo é aquele que o jogo já tem para o multiplayer local. Leve-o pela rede e nada no jogo precisa mudar.

| O jogo tem… | Design | Como funciona | Modelos |
|---|---|---|---|
| [GC] [PS2] um modo para dois jogadores num só console | **Lockstep de entrada** | Os dois dispositivos rodam o console inteiro; o controle do convidado vira a porta 1. Atraso de entrada D a partir do tempo de ida e volta medido. | Budokai 2, Ultimate Ninja 5, Yu Yu Hakusho |
| [GBA] 2–4 consoles ligados (apps independentes) | **Rollback, no estilo GGPO** | Cada dispositivo roda todos os consoles ligados. A entrada local é usada na hora, a entrada remota é prevista, e uma previsão errada volta a um snapshot e reexecuta os quadros, até 45 quadros para dois consoles ou 30 para três ou quatro. | Four Swords (TriBA), Sonic Advance 1–3 (SABA), Kirby (KirBA) |
| [GBA] um modo por cabo link | **Par ligado em cada dispositivo** | Cada dispositivo roda os dois consoles ligados em lockstep por quadro; só os controles trafegam. Cada jogador vê e ouve o console que o seu próprio controle comanda. | Taiketsu, Supersonic Warriors |
| [PSP] um modo wireless ad hoc | **Um console por dispositivo** | Os próprios pacotes ad hoc do jogo trafegam por um canal de datagramas, em estrela através do host da sessão. Um portátil não consegue rodar quatro PSPs, e a troca de dados de batalha do jogo já é lockstep de entrada. | Gundam vs. Gundam (4 vagas), Another Road, Bleach |

> **Por que não usar rollback em tudo?**
>
> O rollback precisa de um snapshot e de uma restauração muito mais baratos que um quadro. Um par de GBA custa 0.16 ms para salvar ou carregar, então os apps independentes usam rollback (Seção 07). Um PSP é muito mais pesado. Um experimento com Tag Team mediu um snapshot de 1.2 ms, uma restauração de 0.37 ms e 240 rollbacks forçados exatos bit a bit, mas toda restauração real tirava o jogo do seu próprio lockstep ad hoc, e os portáteis não tinham orçamento para isso. Por isso os jogos de console do TNRP usam lockstep com um atraso de entrada bem escolhido. Another Road não precisou de nenhum atraso extra, porque o próprio jogo roda até três ticks à frente e manteve a velocidade total até cerca de 160 ms de ida e volta.

*Seção 03 · Cross-play*

## Idêntico bit a bit em x86-64 e arm64

Um PC e um celular precisam calcular o mesmo quadro. Quatro coisas ameaçam isso, e cada uma tem uma correção:

**Ponto flutuante.** Os cores de PS2 e PSP são compilados com as mesmas flags (reproduzidas na Seção 12): sem contração em FMA, sem fast-math, precisão excedente padrão. Os floats do PS2 não são IEEE; eles são calculados em double e truncados para 23 bits com código inteiro, então o resultado é idêntico em todo lugar, exceto por um ulp na divisão e na raiz quadrada.

**Temporização.** Os dispositivos rodam em tempo virtual: os eventos do processador de E/S no escalonador principal, o host de PSP campo a campo. Nada lê o relógio real do host para decidir o comportamento do jogo.

**O relógio de tempo real.** O relógio do host viaja no handshake, e todo console dá boot com o mesmo relógio, não importa o que diga o seu próprio relógio real.

**Bytes não inicializados.** Bytes antigos da pilha do host vazaram para a RAM do console por meio da listagem de diretório de um memory card e separaram x86 de arm64 em Infinite World. Depois da correção: 36 checkpoints iguais em x86-64, arm64 e Windows.

| Evidência | Resultado |
|---|---|
| [GBA] arm64 vs x86-64 | Mesmo hash de RAM ao longo de 4,301 quadros |
| [PSP] Tag Team | Digests por campo idênticos em Linux, Windows, RP5 e RG Slide |
| [PSP] Shin Budokai | 100 digests até o campo 10,000 iguais em cinco configurações |
| [PS2] Infinite World | 36 checkpoints iguais em três plataformas |
| [PS2] escala de renderização | 205 checkpoints iguais nas escalas de renderização 1 e 4 (as páginas que o jogo lê de volta da GPU são mascaradas) |

*Seção 04 · Recuse cedo*

## A identidade de netplay

Antes de uma sessão começar, os dispositivos trocam uma identidade e se recusam a jogar se qualquer coisa que muda o jogo for diferente. Uma recusa com motivo é muito melhor que uma dessincronização dois minutos depois do início de uma luta.

**O que ela contém.** - id do jogo e tamanho da RAM
- versão do core (precisa ser igual)
- hash do core: só um aviso, já que os binários x86 e arm64 diferem; quem decide é o digest da RAM
- build do host e uma impressão digital das configurações (precisa ser igual)
- o hash do estado inicial (0 = boot pelo disco)

**O que ela recusa.** - um jogo, um tamanho de RAM ou uma versão de core diferente
- imagens de disco diferentes: “NKit or trimmed copy against a full dump”
- configurações diferentes
- um host dando boot pelo disco contra um convidado que traz um estado

| Console | O que o seu host incorpora |
|---|---|
| [GameCube] | Hash do core; uma impressão digital do disco (cabeçalho mais tabela de arquivos); uma impressão digital de 15 configurações de determinismo; opções que fariam os jogos divergirem são recusadas |
| [PS2] | Um hash do código-fonte do runtime e do host; build, jogo, hash do executável, contagens da elevação e flags de determinismo; o hash do corpo do estado inicial |
| [PSP] | Configurações da máquina, flags de determinismo, versão do core, jogo, ponto de entrada, hash do executável, ABI ad hoc e constantes de atraso, e o id do componente de som só quando o jogo precisa dele; uma constante fixa de linha de netplay mantém compatíveis os lançamentos antigos e novos |

Duas regras vieram de erros. Primeiro, uma identidade que incorpora um manifesto de lançamento inteiro recusa todo cliente mais antigo, então a compatibilidade é uma constante que só muda de propósito. Segundo, qualquer coisa específica de plataforma na identidade, como um arquivo de componente que difere por sistema operacional, quebra o cross-play: faça o hash do que o jogo vê, não do arquivo que o carrega.

*Seção 05 · Direto para a partida*

## Quick Match: estados iniciais e saves fornecidos

Ninguém quer que os dois jogadores passem por uma tela de título e cinco menus. Todo início de netplay de um jogo de luta abre num **estado inicial** lançado, parado na tela de versus, com um save de sessão novo criado a partir de um **save fornecido** que desbloqueia o elenco de lutadores. O save do próprio jogador nunca é tocado.

> **Um estado inicial precisa ser**
>
> 1. **Feito a partir do boot pelo mesmo host e pelo mesmo core que os jogadores executam**, com um registro de criação (hashes do estado, do host e do core). O host recusa um estado com layout de memória, executável ou elevação diferentes.
> 2. **Refeito depois de qualquer mudança no que ele congela.** Um estado guarda um snapshot do estado de áudio, de sistema e de temporização, então uma mudança no modelo de som significa refazer todos os estados.
> 3. **Capturado antes de qualquer coisa semiaberta.** Um estado de PSP capturado enquanto uma conexão de rede está sendo estabelecida quebra essa conexão ao ser carregado.
> 4. **Autoritativo no host.** O estado do host vai para um convidado que não o tem; carregar um estado nos dois lados de forma independente causou deadlock.

| Jogo | Onde o Quick Match cai |
|---|---|
| [PS2] Yu Yu Hakusho | Seleção de personagens do modo Duel, 1P e 2P dentro, ninguém escolhido; estado no quadro 7000 a partir de um script de controle de 35 linhas; o save fornecido libera 20 de 20 lutadores |
| [PS2] Ultimate Ninja 5 | Seleção do versus; precisa de um segundo controle apertando START, então o criador de estados recebe um segundo script de controle; salvo no campo 4,450 |
| [PSP] Bleach | Lista de oponentes do Free Battle com o outro jogador listado; par host/convidado capturado no campo 6100, empacotado num único pacote de 10.6 MB |
| [PSP] Another Road | Lobby de rede no campo 7300, antes de qualquer conexão; refeito quatro vezes |
| [GBA] Taiketsu | Seleção de personagens com a verificação do link aprovada, quadro 3000; o save fornecido foi refeito sem cheats depois que rounds terminavam no primeiro golpe |
| [GC] Budokai | Seleção do Duel 1P-vs-2P, mais um memory card desbloqueado copiado para um memory card privado da sessão |

*Seção 06 · Cabos e wireless*

## Levando o multiplayer local para o online

**O cabo link do GBA.** O modo serial multijogador é implementado nativamente, e todo acesso a um registrador de link recebe a marca de um ciclo e é aplicado em ordem. No online, cada dispositivo roda os dois consoles e só os controles trafegam; o estado só é enviado para ressincronizar. Um bug que só aparecia no cabo foi encontrado comparando traces por transferência: idênticos por 17,172 transferências, até que o console filho repetiu a sua palavra de envio.

**Wireless ad hoc do PSP.** A camada de sistema implementa nativamente a pilha ad hoc e o seu serviço de pareamento, sobre um “meio”: um loopback com semente para testes, ou o canal de datagramas no online. Os endereços MAC vêm da vaga, então são iguais em todo dispositivo. Another Road precisou de uma nova camada de fluxo confiável (datagramas de dados de no máximo 1,200 bytes e retransmissão rápida com menos de 5% de perda).

**Tela dividida.** O modo para dois jogadores de Budokai Tenkaichi 3 divide a tela. Hooks que faziam o jogo acreditar que a tela não estava dividida dessincronizavam desde o primeiro segundo. A correção muda só qual câmera cada dispositivo *mostra*, por meio de três hooks de entrada do recompilador, e a sessão faz o hash do estado da luta em vez de toda a RAM.

**Lobbies com quatro vagas.** O lobby de Gundam aborta quando a lista de pares contém quatro entradas incluindo ele mesmo, então a camada de sistema lista só os outros consoles. Desde a 1.7, as sessões de PSP também se ressincronizam: snapshots em cortes consistentes e depois um rollback até o último corte acordado.

*Seção 07 · Rollback*

## Rollback, como vem nos apps independentes de GBA

TriBA, SABA e KirBA rodam rollback no estilo GGPO para 2 a 4 consoles ligados. Todo dispositivo roda todos os consoles. A sua própria entrada é aplicada na hora, a entrada remota é prevista a partir da última recebida e, quando a entrada real chega e é diferente, a sessão restaura o snapshot daquele quadro e reexecuta adiante até o presente. Tudo isso acontece dentro de um único quadro do host, então o jogador nunca espera pela rede.

| Configuração | Valor na versão lançada | Por quê |
|---|---|---|
| **Atraso de entrada** | Escolhido a partir do tempo de ida e volta medido: 1 quadro abaixo de 35 ms, 2 abaixo de 85 ms, 3 abaixo de 130 ms, senão 4 (limitado a 8 se definido à mão) | Um ou dois quadros de atraso eliminam a maioria dos rollbacks quase sem atraso perceptível |
| **Janela de previsão** | 45 quadros para dois consoles, 30 para três ou quatro (cerca de 750 / 500 ms a 59.73 Hz) | Reexecutar mais consoles custa mais por quadro |
| **Snapshots** | Slots rápidos em memória, previsão + 2 deles; um estado completo em zstd só para ressincronizar um par | Salvar e carregar precisa custar uma fração de um quadro |
| **Checksums** | A cada 30 quadros | Pegar uma dessincronização em meio segundo |
| **Sincronização de tempo** | Um dispositivo à frente dos seus pares estica o seu tempo de quadro em até 12% | Mantém todos os dispositivos perto do mesmo quadro, para que os rollbacks continuem curtos |
| **Entrada** | 2 bytes por jogador por quadro: os 10 bits de tecla do GBA | Pacotes pequenos; o anel de entradas guarda 256 quadros |

**O que uma reexecução não pode fazer.** Enquanto os quadros são simulados de novo, a captura de vídeo, a apresentação e a saída de áudio são puladas. Depois de um carregamento, o áudio faz crossfade para que um rollback nunca estale. Os resultados do jogo (quem venceu) entram no snapshot junto com o estado e são restaurados no rollback, então um KO previsto que nunca aconteceu nunca é reportado.

**Amostragem na borda do VBlank.** Um par ligado roda exatamente até a próxima borda de VBlank do console 1, o mesmo ponto onde um console sozinho para. Assim, snapshots, digests e estados são todos tirados num único lugar bem definido de cada quadro.

**Synctest antes da rede.** Um modo de desenvolvimento faz rollback de propósito a cada N quadros num só dispositivo e verifica se os quadros reexecutados têm o mesmo hash. Se salvar, carregar ou avançar não for determinístico, isso aparece aqui antes de qualquer rede entrar em jogo.

**Medido: cinco horas online.** Uma sessão online de cinco horas do app de Zelda rodou 1,101,357 quadros com atraso 1 e previsão 45. Ela teve 854 rollbacks, 5,443 quadros simulados de novo (6.37 em média, 45 no máximo), salvamentos e carregamentos com média de 0.16 ms, 18,354 checksums comparados e 0 dessincronizações.

O adaptador que liga as máquinas GBA à engine de rollback, e o seletor de atraso, estão reproduzidos na Seção 12.

*Seção 08 · Quando dá errado*

## Caçando dessincronizações

Uma dessincronização significa que dois dispositivos discordam sobre um digest. A maioria das dessincronizações não é bug de netcode, então **compare primeiro as entradas da sessão**: imagem de disco, core, save, estado inicial e configurações.

**Digests.** Um hash da RAM a cada 60 campos. PS2 e PSP usam um digest FNV-1a paginado sobre páginas de 64 KB, e o PS2 mascara as páginas que o jogo lê de volta da GPU (reproduzido na Seção 12). Os digests de partida do PSP são listas de intervalos indexadas pelo tick de batalha.

**Faça falhar de propósito.** `--np-desync-at N[:ADDR]` altera um byte da memória do console em um único dispositivo. Um gate ou um caminho de ressincronização que nunca viu uma dessincronização forçada não prova nada.

**Ressincronização.** O estado do host é enviado como delta: 46.0 MB como 2.15 MB em 316 ms. Uma ressincronização completa levou 612 ms numa LAN e cerca de 3 s pela internet. Ultimate Ninja 5 ressincronizou uma dessincronização forçada no campo 9000 em 361 ms, e depois 23 de 23 linhas de digest bateram.

**Estreite a busca.** Ferramentas comparam os fluxos de bytes ad hoc de dois consoles, encontram intervalos de memória que concordam nos dois, encontram intervalos que concordam no início e divergem depois, e comparam entradas por quadro e contadores de números aleatórios.

| Caso | O que os digests disseram | Causa e correção |
|---|---|---|
| [GC] Sagas cooperativo | Fora de passo no campo 60, com os mesmos dois hashes em toda execução | Uma imagem de disco comprimida de um lado, um dump completo do outro; o jogo mantém a tabela de arquivos na RAM. Impressão digital do disco adicionada à identidade. |
| [PSP] Shin Budokai | Uma execução anterior às linhas da identidade: anulada | Na build certa, só 5 de 2,144 intervalos chegaram a diferir; podá-los deu 376 de 376 digests iguais até o campo 19,500 |
| [PSP] Another Road | 344–349 intervalos diferiam em cada chave | Os heaps do host e do convidado são organizados de forma diferente; um conjunto de digests que pula 364 intervalos deu 135 de 135 iguais |
| [PSP] Tag Team | Uma “dessincronização” no quadro 3390, x86 vs arm64 | Um falso positivo do conjunto de digests; reexecutar cinco sessões ao vivo (cerca de 21,000 quadros de batalha) em x86 deu digests idênticos byte a byte |

*Seção 09 · Exemplo resolvido*

## Exemplo resolvido: online em um dia

Yu Yu Hakusho Forever (PS2) passou de uma pasta de Quick Match a um resultado entre plataformas verificado pelo lobby em um único dia, 28 de novembro.

| Quando | O que aconteceu |
|---|---|
| **Manhã** | Pasta de Quick Match criada: estado inicial no quadro 7000 a partir de um script de controle que comanda só a porta 1; a primeira versão escolhia um lutador por engano e foi corrigida |
| **Regra de vitória** | Encontrada por diffs de RAM entre lutas iniciadas a partir do estado do Quick Match: uma palavra vai de 0 → 1 quando a luta termina; o perdedor é o lado cuja vida é 0.0 (reproduzida na Seção 12) |
| **12:17** | Primeira partida online pelo launcher, com o notebook como host numa LAN e o RP5 entrando por código, disputada até um resultado |
| **Campo 11,280** | Uma dessincronização numa build piloto entre x86-64 e arm64; ressincronizada a partir do host em 1.2 s, nenhuma depois disso; agora o estado do convidado é salvo antes de o do host ser carregado, para que a próxima possa ser estudada |
| **15:34** | Primeiro Quick Match pelo lobby, de portátil para portátil: chegou à seleção de personagens com 0 dessincronizações, mas o uplink de um dos portáteis perdeu a maioria dos pacotes |
| **19:20** | Luta completa em cross-play, Windows contra o RP5: 12,010 campos, 0 dessincronizações, atraso de entrada se adaptando entre 6 e 12 campos, ping de cerca de 35 ms |
| **23:05** | Resultado verificado pelo lobby no Windows: “State DONE / YOU LOST” |

O lockstep roda no ritmo do dispositivo mais lento: um portátil limitado pela GPU puxou uma sessão para 31–33% da velocidade. O desempenho em todos os dispositivos faz parte do jogo online.

*Seção 10 · Manual de sobrevivência*

## Armadilhas que custaram horas de verdade

- **1. Netcode culpado por uma imagem de disco** *(GC · Sagas)* Os hosts de cinco jogos foram revertidos à toa antes de a imagem comprimida ser encontrada. Compare primeiro as entradas da sessão.

- **2. Um gate que testou o binário antigo** *(GC · pré-1.0)* Uma mudança no layout do estado fez as reexecuções diferirem em 870 de 6,912 quadros, e o gate passou. Fixe o binário sob teste e verifique o layout.

- **3. Uma identidade que recusava todo cliente mais antigo** *(PSP · 2.0)* Incorporar um manifesto de lançamento inteiro na identidade fez um host 2.0 recusar um convidado 1.9. Uma constante fixa de linha de netplay o substituiu.

- **4. Um arquivo por plataforma na identidade** *(PSP · Another Road, Gundam)* O arquivo de um componente de som difere por sistema operacional, então o PC recusava o celular. Faça o hash do que o jogo vê, e só para os jogos que o usam.

- **5. Hosts compilados antes da correção** *(PSP · hotfix de Gundam)* Um hotfix reaproveitou hosts de desktop mais antigos, então a identidade deixou de bater com o Android e o Quick Match era cancelado 3 s depois de hospedar. Verifique o horário da build de cada plataforma.

- **6. Os dois lados carregando o estado inicial** *(GBA · 1.4)* Os dois dispositivos entraram em deadlock, o host no campo 3403 e o convidado no 5. O estado do host é o autoritativo.

- **7. Um estado capturado no meio do handshake** *(PSP · Another Road)* Capturado na seleção de personagens, ele quebrava a conexão semiaberta. Agora ele é capturado no lobby, antes de qualquer conexão.

- **8. Estados feitos antes de uma correção de som** *(PS2 · Super DBZ)* Um estado guarda um snapshot do estado das vozes. Refaça todos os estados depois de uma mudança no áudio.

- **9. O Quick Match caía no menu principal** *(PSP · Gundam)* Os estados tinham sido feitos por um host mais antigo. Refaça-os com o host lançado.

- **10. Zero linhas de dessincronização, nada comparado** *(PSP · Bleach)* Um jogo sem perfil de digest não imprime dessincronizações porque não verifica nada. Garanta que um digest seja de fato comparado.

- **11. Sair nunca foi testado** *(PS2 · Yu Yu Hakusho)* Sair durante uma espera esbarrava no timeout de 30 s, e sair depois da despedida do outro lado travava um portátil. Teste a saída com o mesmo cuidado que a entrada.

- **12. Provas headless, jogo real quebrado** *(PSP · Tag Team)* Execuções headless cadenciadas passavam enquanto nenhuma luta online em tempo real chegava a uma tela de resultado. Só o jogo renderizado pelo launcher conta.

*Seção 11 · Traga o seu próprio jogo*

## O que você pode copiar agora mesmo

**Um jogo de teste determinístico.** `np_mock.c`: um “jogo” minúsculo e completo sobre a API pública de lockstep, com identidade, hash a cada N campos, dessincronização forçada, ressincronização e saída. Acerte o seu netcode nele antes de envolver um jogo real.

**As flags de determinismo.** Uma linha de flags de compilador que mantém x86-64 e arm64 idênticos bit a bit para código que faz o seu próprio arredondamento de float.

**Um digest paginado.** FNV-1a sobre páginas de 64 KB, com as páginas que o jogo lê de volta da GPU mascaradas, para que a escala de renderização nunca pareça uma dessincronização.

**Um adaptador de rollback.** Quatro callbacks (save, load, advance, export) são tudo de que uma engine de rollback precisa de um core determinístico, mais um atraso escolhido a partir do tempo de ida e volta. O adaptador do GBA e o seu seletor de atraso estão reproduzidos na Seção 12.

**Um estado inicial a partir de um script de controle.** O criador de estados de Yu Yu Hakusho e o seu script de controle: dar boot, navegar pelos menus com um único script, salvar num quadro fixo. Refaça-o sempre que o host ou o core mudar.

*Seção 12 · Código completo e reutilizável do kit de ferramentas Nimbus*

## Código de referência reutilizável (linha a linha)

Cada listagem é um arquivo Nimbus completo, tal como os ports lançados o usam, exceto os trechos marcados com os seus números de linha: a regra de vitória do PS2 e, do host independente de GBA, o adaptador de rollback e o seletor de atraso. Comentários que citavam frentes, vagas ou logs internos foram encurtados; nenhuma linha de código foi alterada. Nenhum destes arquivos contém um endereço, uma chave ou qualquer detalhe de servidor. Os caminhos são relativos à pasta de ferramentas ou à árvore de código-fonte.

**Listagem — 1. runtime/nimbus-cpu-ps2/determinism.flags — Flags de compilador para cores idênticos bit a bit** (Text · 1 linhas)

```text
-ffp-contract=off -fno-fast-math -fexcess-precision=standard -fno-math-errno -fwrapv -fno-strict-aliasing -fsigned-char
```

**Listagem — 2. host-n6/nimbushost_ps2_digest.h — Digest de RAM paginado** (C · 38 linhas)

```c
/* Copyright (c) 2026 The Nimbus Project. All rights reserved.
 * Paged digest of the PS2 machine (Nimbus 1.8), same definition as nimbushost_psp_digest.h ("DIGEST v2"):
 * 32 MB main RAM cut into 64 KB pages; page digest = FNV-1a 64 over its 64-bit LE words; RAM digest = FNV-1a 64 over the page
 * digests in address order. Scratchpad (16 KB) and VU memory (64 KB) are one page chain each. Pure function of the bytes. */
#ifndef NIMBUSHOST_PS2_DIGEST_H
#define NIMBUSHOST_PS2_DIGEST_H
#include <stdint.h>
#include <string.h>
static inline uint64_t nps2d_fnv_w64(uint64_t h, const uint8_t* p, size_t n) {
  for (size_t i = 0; i + 8 <= n; i += 8) { uint64_t w; memcpy(&w, p + i, 8); h ^= w; h *= 0x100000001B3ull; }
  return h;
}
/* mask: 64 KB RAM pages left out of the digest (bit set = the page holds pixels the guest read back from the GPU, which differ between GPUs and render
 * scales; the guest only sends them back to the GS). Page digest 0 instead of its contents. mask[8] bit 0: the same for the scratchpad. */
static inline uint64_t nps2d_region(const uint8_t* base, size_t bytes) {
  uint64_t h = 0xCBF29CE484222325ull;
  for (size_t off = 0; off < bytes; off += 0x10000u) {
    size_t n = bytes - off < 0x10000u ? bytes - off : 0x10000u;
    uint64_t pd = nps2d_fnv_w64(0xCBF29CE484222325ull, base + off, n);
    h ^= pd; h *= 0x100000001B3ull;
  }
  return h;
}
/* r[0] RAM, r[1] SPR, r[2] VU memory */
static inline uint64_t nps2d_ram(const uint8_t* mem, const uint64_t mask[9]) {
  uint64_t h = 0xCBF29CE484222325ull;
  for (uint32_t i = 0; i < 512u; i++) {
    const uint64_t pd = (mask[i >> 6] >> (i & 63u)) & 1u ? 0u : nps2d_fnv_w64(0xCBF29CE484222325ull, mem + (size_t)i * 0x10000u, 0x10000u);
    h ^= pd; h *= 0x100000001B3ull;
  }
  return h;
}
static inline void nps2d_regions(const uint8_t* mem, uint64_t r[3], const uint64_t mask[9]) {
  r[0] = nps2d_ram(mem, mask);
  r[1] = (mask[8] & 1u) ? 0u : nps2d_region(mem + 0x70000000u, 0x4000u);
  r[2] = nps2d_region(mem + 0x11000000u, 0x10000u);
}
#endif
```

**Listagem — 3. host-n6/tests/np4/np_mock.c — Um pequeno jogo determinístico para testes de netcode** (C · 160 linhas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// np_mock: a tiny deterministic "game" driven by Nimbus Netplay (nimbushost_netplay.c) for the N-peer tests.
// Four input channels, a small state (one accumulator per channel + a mixer that couples them, so one wrong pad on one
// channel changes every later hash), the state hash every hash_every fields, a card and rtc_base folded into the start
// state (so the host's card / rtc reaching every joiner is checked), state files for the resync path.
// It uses only the public np_* API, so the same source builds against the v1 sources for the golden trace
// and the v1<->v2 interop tests; the N-peer extras (snapshots for delta resync, slot info) are used when the header
// defines NP_NPEER_API.
//   np_mock --fields N [--seed S] [--ports K] [--pace-us U] [--desync-at F] [--leave-at F] [--quiet] <np args...>
// Prints "MOCK END field F hash H" (H = the state hash after the last field) and "MOCK RESULT ..." lines.
#define _GNU_SOURCE
#include "nimbushost_netplay.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>
#include <dlfcn.h>
#include <sys/socket.h>
#include <sys/types.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef int64_t s64;

// ---- packet trace (golden): every datagram this process sends, and in internet mode every plaintext NIMP packet before
// encryption (npnet_wrap), as "S <hex>" / "P <hex>" lines in $NP_TRACE. Linked with -Wl,--wrap=sendto,--wrap=npnet_wrap.
static FILE* trace_f;
static void trace_line(char tag, const void* d, size_t n) {
  if (!trace_f) return; const u8* b = d; fputc(tag, trace_f); fputc(' ', trace_f);
  for (size_t i = 0; i < n; i++) fprintf(trace_f, "%02x", b[i]);
  fputc('\n', trace_f);
}
ssize_t __real_sendto(int fd, const void* buf, size_t n, int flags, const struct sockaddr* to, socklen_t tl);
ssize_t __wrap_sendto(int fd, const void* buf, size_t n, int flags, const struct sockaddr* to, socklen_t tl) {
  trace_line('S', buf, n);
  // test hook: NP4_DROP_BLOBACK_AT=K drops exactly one datagram, the first BLOB_ACK (type 7) of a direct session whose "next" is >= K (K = the chunk count: the FINAL ack)
  { static int drop_at = -2, dropped; if (drop_at == -2) { const char* e = getenv("NP4_DROP_BLOBACK_AT"); drop_at = e ? atoi(e) : -1; }
    if (drop_at >= 0 && !dropped && n >= 16 + 5 && ((const u8*)buf)[5] == 7) { u32 nx; memcpy(&nx, (const u8*)buf + 16 + 1, 4); if ((int)nx >= drop_at) { dropped = 1; fprintf(stderr, "[mock] TEST HOOK: dropped BLOB_ACK next=%u\n", nx); return (ssize_t)n; } } }
  // test hook: NP4_DROP_START_ACKS=K on a JOINER drops its first K START datagrams (type 8: only its START confirms), direct mode
  { static int k = -2, cnt; if (k == -2) { const char* e = getenv("NP4_DROP_START_ACKS"); k = e ? atoi(e) : 0; }
    if (k > 0 && cnt < k && n >= 16 && ((const u8*)buf)[5] == 8) { cnt++; fprintf(stderr, "[mock] TEST HOOK: dropped START confirm %d\n", cnt); return (ssize_t)n; } }
  // test hook (peer_ack window slide): NP4_DROP_INPUT_BURST=START:COUNT drops COUNT consecutive INPUT/INPUTN packets (types 9/13) starting at the START-th sent
  { static int start = -2, count = 0, seen = 0, dropped = 0;
    if (start == -2) { const char* e = getenv("NP4_DROP_INPUT_BURST"); if (!e || sscanf(e, "%d:%d", &start, &count) != 2) { start = -1; count = 0; } }
    if (start >= 0 && n >= 16 && (((const u8*)buf)[5] == 9 || ((const u8*)buf)[5] == 13)) {
      seen++;
      if (seen >= start && dropped < count) {
        dropped++;
        if (dropped == 1 || dropped == count) fprintf(stderr, "[mock] TEST HOOK: dropped INPUT/INPUTN burst %d/%d (seen %d)\n", dropped, count, seen);
        return (ssize_t)n;
      }
    }
  }
  return __real_sendto(fd, buf, n, flags, to, tl);
}
size_t __real_npnet_wrap(const u8* plain, size_t n, u8* out, size_t cap);
size_t __wrap_npnet_wrap(const u8* plain, size_t n, u8* out, size_t cap) { trace_line('P', plain, n); return __real_npnet_wrap(plain, n, out, cap); }

// ---- the mock game
typedef struct { u64 field; u64 acc[4]; u64 mix; u64 card_h; s64 rtc; u64 present_bits; } Game;
static Game G;
static u64 fnv(const void* d, size_t n, u64 h) { const u8* b = d; for (size_t i = 0; i < n; i++) h = (h ^ b[i]) * 1099511628211ull; return h; }
static u64 game_hash(void) { const u64 h = fnv(&G, sizeof G, 1469598103934665603ull); return h ? h : 1; }
static u64 rotl(u64 x, int r) { return (x << r) | (x >> (64 - r)); }
static void game_step(u64 field) {
  for (int c = 0; c < 4; c++) {
    u32 hi, lo; int pr; np_pad(c, &hi, &lo, &pr);
    G.acc[c] = (G.acc[c] ^ hi) * 0x100000001B3ull + lo + (u64)pr * 0x9E37u + field;
    G.mix = rotl(G.mix, 7) ^ (G.acc[c] * (u64)(c + 3));
    G.present_bits = (G.present_bits << 1 | (u64)(pr != 0)) ^ (G.present_bits >> 60);
  }
  G.mix ^= np_modes();
  G.field = field + 1;
}
static u64 mix64(u64 x) { x ^= x >> 33; x *= 0xff51afd7ed558ccdull; x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ull; x ^= x >> 33; return x; }
// this device's pad k at field f: buttons change every 3..6 fields, sticks drift; never 0 (bit 0x0080 of the button word set,
// as the EE host does), so "present" survives the v1 encoding
static void local_pad(u64 seed, u64 f, int k, u32* hi, u32* lo) {
  const u64 r = mix64(seed * 0x9E3779B97F4A7C15ull ^ (f / (u64)(3 + k)) * 0xD1B54A32D192ED03ull ^ (u64)k << 56);
  const u32 buttons = (u32)(r & 0x0F7Fu) | 0x0080u;
  *hi = (buttons << 16) | (u32)((r >> 16) & 0xFFFFu); *lo = 0x80800000u | (u32)((r >> 32) & 0xFFFFu);
}
static int save_state(const char* path) { FILE* f = fopen(path, "wb"); if (!f) return 0; const int ok = fwrite(&G, sizeof G, 1, f) == 1; return fclose(f) == 0 && ok; }
static int load_state(const char* path) { FILE* f = fopen(path, "rb"); if (!f) return 0; Game g; const int ok = fread(&g, sizeof g, 1, f) == 1; fclose(f); if (ok) G = g; return ok; }

static volatile sig_atomic_t quit;
static void on_sig(int s) { (void)s; quit = 1; }
static u64 mono_us(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (u64)t.tv_sec * 1000000u + (u64)t.tv_nsec / 1000u; }

int main(int argc, char** argv) {
  u64 fields = 600, seed = 1, desync_at = 0, leave_at = 0; int ports = 1, pace_us = 0, quiet = 0; const char* tag = "peer";
  setvbuf(stdout, NULL, _IOLBF, 0);
  { const char* t = getenv("NP_TRACE"); if (t && *t) { trace_f = fopen(t, "w"); if (trace_f) setvbuf(trace_f, NULL, _IOFBF, 1 << 16); } }
  for (int i = 1; i < argc; i++) {
    const char* a = argv[i];
    if (!strcmp(a, "--fields") && i + 1 < argc) fields = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--seed") && i + 1 < argc) seed = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--ports") && i + 1 < argc) ports = atoi(argv[++i]);
    else if (!strcmp(a, "--pace-us") && i + 1 < argc) pace_us = atoi(argv[++i]);
    else if (!strcmp(a, "--desync-at") && i + 1 < argc) desync_at = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--leave-at") && i + 1 < argc) leave_at = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--tag") && i + 1 < argc) tag = argv[++i];
    else if (!strcmp(a, "--quiet")) quiet = 1;
    else if (!np_parse_arg(argc, argv, &i)) { fprintf(stderr, "np_mock: unknown argument %s\n", a); return 2; }
  }
  if (ports < 1) ports = 1; if (ports > 4) ports = 4;
  signal(SIGINT, on_sig); signal(SIGTERM, on_sig);
  NpIdentity id; memset(&id, 0, sizeof id); memcpy(id.game_id, "MOCK01", 6); snprintf(id.core_version, sizeof id.core_version, "mock-core-1");
  snprintf(id.host_build, sizeof id.host_build, "np_mock"); id.settings_fp = 0x5eed5eed; id.ram_size = sizeof(Game);
  // our own card: different on every device; the session must play on the host's (the joiner's start state hashes it)
  u32 card_size = 8192; u8* own = malloc(card_size); for (u32 i = 0; i < card_size; i++) own[i] = (u8)(mix64(seed * 7919 + i / 64) >> (i % 8 * 8));
  u8* card = own; s64 rtc = 1000 + (s64)seed;
#ifdef NP_NPEER_API
  if (!getenv("NP_MOCK_NO_CONTRACT")) np_npeer_caller_ready();   // this mock saves at the boundary and comes back with the same field
#endif
  if (!np_start(&id, &rtc, &card, &card_size, 1, 0x5u, &quit)) { printf("MOCK RESULT %s start-failed\n", tag); return 3; }
  { const char* e = getenv("NP4_POST_START_STALL_MS"); if (e && atoi(e) > 0) usleep((useconds_t)atoi(e) * 1000u); }   // test hook: a core that spends seconds loading after np_start returns
  { const char* e = getenv("NP4_DIE_AFTER_START_MS"); if (e && atoi(e) > 0) { usleep((useconds_t)atoi(e) * 1000u); fprintf(stderr, "[mock] TEST HOOK: process dies %s ms after np_start (no BYE)\n", e); _exit(7); } }   // test hook: a peer that dies while its core boots
  memset(&G, 0, sizeof G); G.card_h = fnv(card, card_size, 1469598103934665603ull); G.rtc = rtc;
  if (!quiet) fprintf(stderr, "[mock] %s: card %016llx rtc %lld\n", tag, (unsigned long long)G.card_h, (long long)rtc);
  const int he = np_hash_every() > 0 ? np_hash_every() : 60;
  u64 f = 0, resyncs = 0, steps = 0; int rc = NP_RUN; const u64 t_start = mono_us(); u64 next_due = t_start;
  char spath[512]; snprintf(spath, sizeof spath, "/tmp/np_mock-%d.state", (int)getpid());
  while (f < fields && !quit) {
    if (leave_at && f == leave_at) { printf("MOCK RESULT %s left-at %llu\n", tag, (unsigned long long)f); np_close(); free(own); return 0; }
    u32 hi[4], lo[4]; int present[4];
    for (int k = 0; k < 4; k++) { local_pad(seed, f, k, &hi[k], &lo[k]); present[k] = k < ports; }
    if (desync_at && f == desync_at) { G.mix ^= 0xDEADBEEFull; desync_at = 0; fprintf(stderr, "[mock] %s: TEST forced desync at field %llu\n", tag, (unsigned long long)f); }
    const u64 h = f % (u64)he == 0 ? game_hash() : 0;
#ifdef NP_NPEER_API
    if (h && np_snapshot_due(f)) np_snapshot_offer(f, (const uint8_t*)&G, sizeof G);
#endif
    char path[512] = "";
    rc = np_field(f, hi, lo, present, 0x5u, h, &quit, path, sizeof path);
    if (rc == NP_RESYNC) {
      if (!path[0]) {   // host: the state of this boundary is wanted; save it now and come back with the same field
        if (!save_state(spath)) { fprintf(stderr, "[mock] cannot save %s\n", spath); break; }
        np_offer_state(spath); continue;
      }
      if (!load_state(path)) { fprintf(stderr, "[mock] cannot load %s\n", path); break; }
      if (strcmp(path, spath)) unlink(path);
      np_state_loaded(); resyncs++; f = G.field; next_due = mono_us();   // pacing restarts after a load (a rejoin waits seconds)
      fprintf(stderr, "[mock] %s: state loaded, continuing at field %llu (hash %016llx)\n", tag, (unsigned long long)f, (unsigned long long)game_hash());
      continue;
    }
    if (rc != NP_RUN) break;
    game_step(f); f++; steps++;
    if (pace_us) { next_due += (u64)pace_us; const u64 now = mono_us(); if (next_due > now) usleep((useconds_t)(next_due - now)); else if (now - next_due > 20000) next_due = now; }   // more than 20 ms behind (a stall): restart the schedule, do not race to catch up
  }
  const double secs = (double)(mono_us() - t_start) / 1e6;
  char st[300]; np_status(st, sizeof st);
  printf("MOCK END %s field %llu hash %016llx resyncs %llu steps %llu rc %d secs %.2f\n", tag, (unsigned long long)f, (unsigned long long)game_hash(), (unsigned long long)resyncs, (unsigned long long)steps, rc, secs);
  printf("MOCK STATUS %s %s\n", tag, st);
#ifdef NP_NPEER_API
  { NpStats s; np_stats(&s); printf("MOCK STATS %s peers %d slot %d slots %d", tag, s.peers, s.slot, s.slot_count);
    for (int p = 0; p < s.slot_count && p < 4; p++) printf(" [%d %s %s %.1fms]", p, s.peer_names[p], s.peer_states[p], s.peer_ping_ms[p]); printf("\n"); }
#endif
  np_close(); unlink(spath); free(own); if (card != own) free(card);
  if (trace_f) fclose(trace_f);
  return rc == NP_END && f < fields ? 1 : 0;
}
```

**Listagem — 4. games/SLPS25499/quick-versus/make-start.sh — Estado inicial a partir do boot** (Bash · 20 linhas)

```bash
#!/usr/bin/env bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# Rebuilds the Yu Yu Hakusho Forever Quick Match start state (2.4, copy of games/SLES55605/quick-versus/make-start.sh): boots the user's disc with the
# bundled save, drives the menus with charselect.input (port 1 only: Taiman Shoubu > 2-nin de sanka) to the character select with
# "1P" and "2P" both in, nobody picked, and saves an NPS2 state there. Unlike UN5, port 1 alone chooses the 2-player mode, so there is no second pad
# script (the Super DBZ form).
# RE-RUN AFTER ANY CHANGE to the machine layout (Ps2Machine / Ps2Iop / GS / VU1 / IPU structs), the IOP core or the lift (2.2: the core WILL change when the
# character-layer fix lands): the host refuses a state whose layout, ELF or lift differs; Quick Match then falls back to the disc boot with the bundled card
# (loud message) and netplay refuses to start.
# usage: make-start.sh HOST CORE ISO [OUT_DIR]      env QV_AT / QV_FRAMES override the save frame (see README.txt)
set -euo pipefail
D=$(cd "$(dirname "$0")" && pwd); H=$1; C=$2; I=$3; O=${4:-$D}
AT=${QV_AT:-$(cat "$D/save-frame.txt")}; FR=${QV_FRAMES:-$((AT + 10))}
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
"$H" --iso "$I" --core "$C" --memcard "$T/card" --memcard-seed "$D/memcard/BISLPS-25499-sys" --pad-script "$D/charselect.input" \
     --frames "$FR" --save-state "$O/start.nps2" --save-state-at "$AT" ${QV_EXTRA:-} 2>&1 | grep -E "state saved|cannot|HALT|refus" || true
[ -s "$O/start.nps2" ] || { echo "make-start.sh: no state written" >&2; exit 1; }
# shipped copy: same header, body recompressed at zstd -19 --long (the host decompresses any zstd frame)
head -c 144 "$O/start.nps2" > "$T/h"; tail -c +145 "$O/start.nps2" | zstd -q -d -c | zstd -q -19 --long=27 -c > "$T/b"; cat "$T/h" "$T/b" > "$O/start.nps2"
sha256sum "$O/start.nps2"
```

**Listagem — 5. games/SLPS25499/quick-versus/charselect.input — O script de controle que ele executa** (Text · 35 linhas)

```text
# YYH (SLPS25499) 2P path: owner save, title > continue, Mode Select > Gachinko Fight (5200) > Taiman (5850) > DOWN to 2-nin de sanka (6050) > CIRCLE (6100), announcer skip (6350; the select opens before 6600, so no later press), then hands off: character select with 1P and 2P, nobody picked
# START through logos / opening (2300..3200), title: DOWN to つづきから (3500), CIRCLE (3600), then CIRCLE through notices
0 ffff
600 ffdf
606 ffff
900 ffdf
906 ffff
1200 ffdf
1206 ffff
2300 f7ff
2306 ffff
2600 f7ff
2606 ffff
2900 f7ff
2906 ffff
3200 f7ff
3206 ffff
3500 bfff
3506 ffff
3600 ffdf
3606 ffff
4300 ffdf
4306 ffff
5100 bfff
5106 ffff
5200 ffdf
5206 ffff
5850 ffdf
5856 ffff
6050 bfff
6056 ffff
6100 ffdf
6106 ffff
6350 ffdf
6356 ffff
```

**Listagem — 6. tools/ttt/qm_pair.py — Empacotar os estados por vaga num único arquivo inicial** (Python 3 · 50 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Build a PSP Quick Match startup bundle from same-field native console states.

Legacy usage (byte-identical NQMPAIR1): qm_pair.py HOST JOIN OUT.sgs
Multi-seat usage: qm_pair.py HOST JOIN1 JOIN2 [JOIN3 ... JOIN7] OUT.sgs

States must come from one connected ad-hoc session, captured at the same field
using the existing Tag Team procedure. File order is negotiated network slot
order. The tool packages bytes; a bundle alone does not verify multiplayer.

NQMPAIR1 stays: magic8 | zlenA:u32 | zlenB:u32 | rawA:u64 | rawB:u64 | zA | zB.
NQMSEAT1: magic8 | count:u32 | reserved:u32=0 |
          count * (zlen:u32, reserved:u32=0, raw:u64) | compressed sections.
All integers are little-endian; all mip/texture rules are unrelated to states.
"""
import struct
import subprocess
import sys
from pathlib import Path

def build_bundle(states):
    if not 2 <= len(states) <= 8:
        raise ValueError("A PSP startup bundle needs 2..8 console states")
    raw = [Path(p).read_bytes() for p in states]
    if any(not b or len(b) > 1 << 30 for b in raw):
        raise ValueError("Each console state must contain 1..1GiB of data")
    compressed = [subprocess.run(['zstd', '-19', '-q', '-c', str(p)],
                                check=True, capture_output=True).stdout for p in states]
    if any(Path(path).read_bytes() != body for path, body in zip(states, raw)):
        raise ValueError("A console state changed during compression; capture and seal states first")
    if len(states) == 2:
        a, b = raw; za, zb = compressed
        return b'NQMPAIR1' + struct.pack('<IIQQ', len(za), len(zb), len(a), len(b)) + za + zb
    directory = b''.join(struct.pack('<IIQ', len(z), 0, len(b)) for b, z in zip(raw, compressed))
    return b'NQMSEAT1' + struct.pack('<II', len(states), 0) + directory + b''.join(compressed)

def main(argv):
    if not 3 <= len(argv) <= 9:
        raise SystemExit("usage: qm_pair.py HOST JOIN [JOIN2 ... JOIN7] OUT.sgs")
    *states, destination = map(Path, argv)
    result = build_bundle(states)
    destination.write_bytes(result)
    print(f'{destination}: {len(states)} native console states, {len(result)} bytes, {result[:8].decode()}')

if __name__ == '__main__':
    main(sys.argv[1:])
```

**Listagem — 7. host-n6/nimbushost_ps2_np.c lines 338–355 — A regra de vitória de um jogo** (C · 18 linhas)

```c
/* Yu Yu Hakusho Forever (2.4, SLPS25499): a Taiman Shoubu fight is one round with several downs (health empties, a count, the fighter may get up with health
 * refilled); it ends when a fighter stays down. u32 at 0x0061ce08 = 0 from boot (also in the quick-versus start state) and through the fight, including the
 * downs a fighter gets up from; 1 from the fight's end through the result and the post-battle menu; 0 again in the next fight. The per-side records are 0xB0
 * apart: f32 health fraction (1.0 full) at 0x001a17c8 (side 0 = port 1, the host) and 0x001a1878 (side 1 = port 2); at the end the loser's is 0.0. The word next
 * to the flag (0x0061ce0c) names the winning CHARACTER, not the side, so it is not used: a mirror match would be undecidable. Found by RAM diffs
 * (tools/nimbus-lifter-ps2/nps2find.py) of a port-1-attacks fight, a port-2-attacks fight and the port-1 fight with the characters swapped, all from the quick-versus
 * state. With the provided save the timer is infinity, so there is no time-up; both or neither health at 0.0 names nobody. */
#define YYH_OVER_ADDR 0x0061ce08u
#define YYH_HEALTH_SIDE0_ADDR 0x001a17c8u
#define YYH_HEALTH_SIDE1_ADDR 0x001a1878u
static int yyh_outcome_poll(Ps2Machine* m) {
  uint32_t o; float h[2]; memcpy(&o, m->M + YYH_OVER_ADDR, 4); memcpy(&h[0], m->M + YYH_HEALTH_SIDE0_ADDR, 4); memcpy(&h[1], m->M + YYH_HEALTH_SIDE1_ADDR, 4);
  if (!oc_armed) { oc_prev[0] = o; oc_armed = 1; return 0; }
  const uint32_t prev = oc_prev[0]; oc_prev[0] = o;
  if (prev != 0 || o != 1) return 0;   /* only 0 -> 1 is a fight end */
  if ((h[0] == 0.0f) == (h[1] == 0.0f)) { fprintf(stderr, "[netplay] fight ended with health %.3f / %.3f: no winner to report\n", h[0], h[1]); return 0; }
  return h[1] == 0.0f ? 1 : 2;
}
```

**Listagem — 8. host-n6/nimbushost-agb-native.c (TriBA) lines 699–790 — O adaptador de rollback do GBA** (C · 92 linhas)

```c
// ---- GBA rollback adapter (fast in-memory slots + zstd NAGP desync export/import)
typedef struct AgbOutcomeSnap {
  Outcome outcome;
  OutcomeBdbe obdbe;
  OutcomeSaba osaba;
} AgbOutcomeSnap;
typedef struct AgbOutcomeFrame {
  int32_t frame;
  unsigned winner;
  uint64_t rel_field;
  uint64_t hash;
} AgbOutcomeFrame;
typedef struct AgbRbCtx {
  NimbusAgbMachine** machines;
  NimbusAgbPair* pair;
  NimbusAgbMachine* viewed;
  Capture* cap;
  int link, ck_every, nslots, faulted;
  size_t slot_cap, full_cap;
  uint8_t** slots;
  size_t* slot_n;
  uint8_t* scratch;
  AgbOutcomeSnap* outcome_snaps;
  AgbOutcomeFrame* outcome_ring;
} AgbRbCtx;
static uint64_t agb_rb_save(void* u, int32_t frame, int slot) {
  AgbRbCtx* c = u;
  if (slot < 0 || slot >= c->nslots) return 0;
  c->slot_n[slot] = nimbus_agb_link_snap_save_fast(c->machines, (unsigned)c->link, c->pair, c->slots[slot], c->slot_cap);
  if (!c->slot_n[slot]) { fprintf(stderr, "[rb] fast save failed at frame %d slot %d\n", frame, slot); c->faulted = 1; return 0; }
  if (c->outcome_snaps) {
    c->outcome_snaps[slot].outcome = outcome;
    c->outcome_snaps[slot].obdbe = obdbe;
    c->outcome_snaps[slot].osaba = osaba;
  }
  return (c->ck_every > 0 && frame % c->ck_every == 0) ? nimbus_agb_link_fast_digest(c->machines, (unsigned)c->link) : 0;
}
static void agb_rb_load(void* u, int32_t frame, int slot) {
  AgbRbCtx* c = u; (void)frame;
  if (slot < 0 || slot >= c->nslots || !c->slot_n[slot]) { c->faulted = 1; return; }
  if (!nimbus_agb_link_snap_load_fast(c->machines, (unsigned)c->link, c->pair, c->slots[slot], c->slot_n[slot])) {
    fprintf(stderr, "[rb] fast load failed at frame %d slot %d\n", frame, slot); c->faulted = 1; return;
  }
  if (c->outcome_snaps) {
    const uint64_t keep_end = outcome.end_at;
    outcome = c->outcome_snaps[slot].outcome;
    outcome.end_at = keep_end;
    obdbe = c->outcome_snaps[slot].obdbe;
    osaba = c->outcome_snaps[slot].osaba;
  }
  if (c->cap) { c->cap->open = 0; c->cap->frame_lines = 0; c->cap->frame_bad = 0; c->cap->have_memory = 0; }
  audio_xfade_rem = 64;
}
/* SABA: the cycle of console m's next VBlank edge (line 160), from its LCD's own position. A linked pair is run to that edge and
 * no further, as a single console stops there (nimbus_agb_machine_run_frame): the frame's samples (RAM dumps, digests, state saves,
 * rollback snapshots) are taken at the edge instead of up to 70,224 cycles past it, after the game's VBlank handler has already run.
 * Keys already apply at the edge (line_edges), so play is unchanged; what changes is where a linked frame is sampled. 0 when the edge
 * is not ahead of the console (its devices advance lazily): the caller then keeps its fixed step. */
static uint64_t pair_vblank_edge(NimbusAgbMachine* m) {
  const NimbusGbaLcd* l = &nimbus_agb_machine_mmio(m)->lcd;
  const uint64_t line_start = l->next - (l->hblank ? NIMBUS_GBA_LINE_CLOCKS : NIMBUS_GBA_HBLANK_START);
  unsigned lines = (160u + 228u - l->line) % 228u; if (!lines) lines = 228;
  const uint64_t edge = line_start + (uint64_t)lines * NIMBUS_GBA_LINE_CLOCKS;
  return edge > nimbus_agb_machine_cycles(m) ? edge : 0;
}
static uint64_t pair_until(NimbusAgbMachine* m, uint64_t hi) { const uint64_t e = pair_vblank_edge(m); return e && e < hi + 70224 ? e : hi + 70224; }
static void agb_rb_advance(void* u, const uint8_t* in, int32_t frame, int resim) {
  AgbRbCtx* c = u;
  if (c->faulted) return;
  for (int k = 0; k < c->link; k++) {
    const uint16_t keys = (uint16_t)(((unsigned)in[2 * k] | ((unsigned)in[2 * k + 1] << 8)) & 0x3ffu);
    nimbus_agb_machine_keys(c->machines[k], keys, 0);
  }
  g_resim = resim;
  const uint64_t before = nimbus_agb_machine_frames(c->machines[0]); unsigned guard = 0;
  while (nimbus_agb_machine_frames(c->machines[0]) == before) {
    uint64_t hi = 0;
    for (int k = 0; k < c->link; k++) { const uint64_t x = nimbus_agb_machine_cycles(c->machines[k]); if (x > hi) hi = x; }
    if (!nimbus_agb_pair_run(c->pair, pair_until(c->machines[0], hi))) { c->faulted = 1; break; }
    if (++guard > 64) { fprintf(stderr, "[rb] console 0 made no frame progress\n"); c->faulted = 1; break; }
  }
  g_resim = 0;
  if (!c->faulted && c->outcome_ring && frame >= 0) {
    const uint64_t rel_f = (uint64_t)frame + 1ull;
    const unsigned w = outcome_poll(c->machines[0], rel_f);
    AgbOutcomeFrame* of = &c->outcome_ring[(uint32_t)frame & (RB_RING - 1)];
    of->frame = frame;
    of->winner = w;
    of->rel_field = rel_f;
    of->hash = w ? pair_hash(c->machines) : 0;
  }
}
```

**Listagem — 9. host-n6/nimbushost-agb-native.c (TriBA) lines 834–840 — Atraso de entrada a partir do tempo de ida e volta** (C · 7 linhas)

```c
static int agb_rb_pick_delay(double rtt_ms) {
  if (rtt_ms < 0) return 2;
  if (rtt_ms < 35.0) return 1;
  if (rtt_ms < 85.0) return 2;
  if (rtt_ms < 130.0) return 3;
  return 4;
}
```

---

<!-- Capítulo 9: Lançando sem quebrar jogos mais antigos -->

*Capítulo 9 · Lançamento*

# Lançando sem quebrar jogos mais antigos

É fácil errar ao adicionar o décimo sétimo jogo. Uma regra escrita para o jogo novo pode, sem alarde, fazer quatro jogos antigos fecharem, uma tabela pode deixar o recém-chegado de fora, ou um hotfix pode levar um binário compilado antes da correção. Este capítulo mostra como adicionamos um jogo sem mexer em nenhum dos já lançados. Isso significa cadastrar o jogo em um único commit, manter o comportamento dele atrás do seu próprio id e provar que os jogos antigos não mudaram jogando-os. Depois vêm uma cadeia de lançamento que recusa tudo o que não consegue amarrar ao código-fonte congelado e atualizações que preservam os saves de todo jogador.

Cadastro · Isolamento · Gates · Atualizações que preservam os saves · Medido a partir do código · Inclui código de referência reutilizável

*Seção 01 · Primeiros princípios de engenharia*

## A regra: um jogo novo não mexe em nenhum antigo

A referência não é uma gravação nem uma suíte de testes. É a própria distribuição lançada mais recente. Depois de qualquer mudança em código que os jogos lançados executam, esses jogos são iniciados pelo launcher de verdade, com seus pacotes HD vinculados, e precisam se comportar exatamente como na build lançada. Tudo neste capítulo existe para que essa verificação seja pequena e para que ela passe.

*Figura 1 — Os seis passos que levam um core que luta a um lançamento sem quebrar os jogos já lançados.*

> Rótulos do diagrama: DE UM CORE QUE LUTA A UM LANÇAMENTO QUE NÃO QUEBRA NADA · 01 · CADASTRAR · Toda tabela, um · commit, verificador · 02 · ISOLAR · Comportamento novo · só sob o id do jogo · 03 · JOGAR ANTIGOS · Jogos lançados pelo · launcher de verdade · 04 · CONGELAR UMA VEZ · Uma árvore congelada, · toda entrada fixada · 05 · GATES · Fonte, registro e · cada pacote · 06 · ATUALIZAR · Instala sobre o app · antigo, com os saves · Só o dono decide o que é um gate ou concede uma exceção. Uma frente nunca afrouxa uma verificação para passar por ela.

*Seção 02 · Cada tabela, uma vez*

## Cadastro em um único commit

Um jogo não é adicionado por uma única lista. O id dele aparece no launcher, nos hosts, no renderizador, no bootstrap e no empacotador de cada plataforma, nas tabelas de lançamento e em muitos testes. A forma de encontrar todos os pontos é sempre a mesma: **rode `git grep` pelo jogo anterior do mesmo console** e adicione o jogo novo a todo arquivo que o cita, em um único commit; depois, rode o verificador.

### Medido: onde Yu Yu Hakusho Forever é citado na árvore

| Área | Arquivos | O que fica ali |
|---|---|---|
| **renderizador** | 38 | Conjuntos de boot e linhas rápidas, a lista de pré-carregamento exclusivo, o registro de pré-compilação, o mapa de entrada, os registros de primeira abertura e de boot, as tabelas do gate de engasgos |
| **plataforma** | 30 | Android: armazenamento do runtime, cena do launcher, lista de aceitação, flags de build, empacotador. Windows: bootstrap, tabela de jogos, compatibilidade, empacotador. Linux: bootstrap, armazenamento do runtime, registro de compatibilidade. Compartilhado: identidade do disco, tickets de lançamento, lista de saves permitidos |
| **launcher** | 19 | Tabela de jogos, slots e assentos, ids do Quick Match, arte dos cartões, cofre de saves, além de nove testes do launcher |
| **jogos** | 7 | A pasta do próprio jogo (ambiente, configuração do host, notas de importação, vídeos, Quick Match) e a lista de saves fornecidos |
| **host** | 5 | Host do PS2, integração gráfica, regras de netplay, importação do disco, um teste de controle |
| **runtime** | 3 | A camada de sistema do PS2, linhas de E/S e da unidade vetorial para este jogo |
| **pacote** | 1 | O empacotador do Linux |

104 arquivos ao todo, contados com `git grep -l SLPS25499`. O jogo anterior do PS2, Ultimate Ninja 5, tem quase as mesmas contagens nas mesmas áreas, e é justamente essa a ideia: a lista de pontos é a lista do jogo anterior.

> **Exemplo resolvido: o commit de cadastro**
>
> “Register Yu Yu Hakusho Forever across Nimbus launchers and packages” alterou 59 arquivos (+366 / −136): launcher 13 e seus testes 11, Android 14, Windows 8, componentes 3, Linux 2, compartilhado 1, host 2, renderizador 3, empacotador 1, jogos 1. Uma linha do Windows começou como “unqualified” até ter a própria prova. Commits seguintes adicionaram o cadastro de primeira abertura e os conjuntos de boot, os hashes de core aprovados, a linha de compatibilidade do Linux e a linha da tabela de engasgos. O commit do Bleach (44 arquivos) listou na mensagem o que tinha rodado (“the ten older cards' hashes unchanged”) e o que ainda não existia.

*Seção 03 · Pergunte a uma ferramenta*

## Os verificadores de cadastro

Cada console tem um verificador que percorre todos os pontos de cadastro e imprime uma linha por ponto: **DONE** (encontrado, ou um comando passou), **WAIT** (precisa de um módulo compilado ou de outro passo), **OPEN** ou **SKIP**. Qualquer linha OPEN faz o verificador falhar.

**PS2: check_ps2_game.sh ID.** Linhas para o launcher, os saves, os hosts, os aliases de ticket, o empacotamento, Android, Linux e Windows, o gate de HUD, os hashes de core, o renderizador e o lifter. Com `--functional`, ele roda sete verificações reais: a sonda do launcher sob sanitizers de endereço e de comportamento indefinido, o teste de identidade do host, o alias de ticket em três idiomas, os testes de auditoria, as linhas do pacote do Windows e uma verificação de gêmeo de disco sobre um prefixo de disco real. O verificador tem um teste próprio. Impresso na Seção 12.

**PSP: check_psp_game.sh ID.** Começa pelos dez pontos fixos no código mais arriscados e depois passa ao caminho de inicialização. Uma linha fica OPEN enquanto uma antiga string de recusa ainda estiver presente, e as listas de aceitação são verificadas positivamente. Linhas de consistência verificam se um jogo que a interface pode mostrar também tem um caminho de inicialização. Note que a própria lista de ids do verificador também é um ponto de cadastro.

*Seção 04 · Contenção*

## Mantenha o comportamento novo atrás do id do jogo novo

Um jogo novo sempre precisa de algo de que os antigos não precisavam: uma chamada de sistema, um comportamento do renderizador, um modelo de temporização. A regra é que os jogos antigos nunca passem por ali. Todos os padrões abaixo aparecem no código final:

| Padrão | No código |
|---|---|
| **Uma tabela presa a um único jogo** | A máquina do PSP associa a tabela de chamadas de sistema do Bleach só quando o id do jogo é Bleach; “every other PSP game binds exactly as in 2.2.1/2.2.2” (impresso na Seção 12) |
| **Linhas do renderizador por jogo** | A regra de stencil e as flags de comportamento do PS2 são tabelas indexadas pelo id do jogo; um jogo sem linha não recebe comportamento novo (impresso na Seção 12) |
| **Tabelas do host por jogo** | Linhas do coletor, de E/S, de DMA e do modo de ponto flutuante da VU0 do PS2; “a game without a row runs the 2.0 collector exactly” |
| **Linhas rápidas próprias, impressão digital própria** | As linhas do Yu Yu Hakusho ficam num header próprio, com hash sob uma chave própria, de modo que o registro de boot de todos os outros jogos continua idêntico byte a byte |
| **Uma lista explícita** | A lista de pré-carregamento exclusivo: só os jogos que estão nela seguem a rota de pré-carregamento do pacote inteiro; um jogo só entra nela com a palavra do dono (impresso na Seção 12) |
| **Um registrador que nenhum jogo lançado define** | O FIFO de memória de DMA só fica ativo enquanto um registrador de modo contém um valor que nenhum jogo de PS2 lançado jamais define |
| **Linhas para assentos e slots** | As contagens de assentos e os slots de arquivo são linhas de tabela no launcher, não desvios no código |

Quando uma mudança realmente precisa ser compartilhada, ela é registrada por escrito com o arquivo, o que mudou e por que os jogos lançados continuam no mesmo caminho; depois, os jogos lançados são jogados para provar isso.

*Seção 05 · Evidências*

## Provando que os jogos lançados não mudaram

**A prova: jogar.** Os jogos lançados do mesmo console são iniciados pelo launcher de verdade, com os pacotes vinculados, na tela de verdade e num portátil de verdade, e comparados com a distribuição lançada. Inícios diretos pelo host, scripts e logs são verificações rápidas, nunca a prova.

**A verificação rápida: digests.** `anchors.sh` roda de novo âncoras de regressão para quatro jogos de PSP e dois de PS2 e compara digests da RAM, séries de digests, contagens de traps e hashes de estado inicial com referências gravadas, imprimindo `equal` ou `different` por item. É uma verificação de desenvolvimento, rodada depois de toda edição compartilhada no lifter, no runtime ou no host, não uma prova.

**Impressões digitais que não podem mudar.** Quando o Yu Yu Hakusho ganhou linhas próprias, o commit registrou que toda chave existente continuou idêntica byte a byte e que uma edição nas linhas muda só a chave desse jogo. A ferramenta de impressão digital remove os trechos marcados para que isso seja verdade.

**O gate mantém as exceções longe dos recém-chegados.** As exceções do dono herdadas para jogos mais antigos nunca cobrem um jogo novo: o gate recusa linhas sobre o jogo novo mesmo quando existe uma exceção.

*Seção 06 · Um único comando*

## A cadeia de lançamento

Um lançamento é um único comando que roda uma cadeia fixa e, em vez de adivinhar, para com uma pergunta ao dono. Ele nunca registra uma exceção por conta própria, recusa um gate de desenvolvimento para uma build final, e um ensaio nunca pode ser retomado como final. Todo passo de build apaga primeiro as próprias saídas, exige código de saída 0 e todas as saídas presentes, e as remove em qualquer falha.

| Passo | O que ele recusa |
|---|---|
| **Verificações de base e de pré-congelamento** | Um lançamento compilado sobre qualquer coisa que não seja a última base lançada; um arquivo de código-fonte alterado que não compila; entradas temporárias mais novas que o último congelamento |
| **Verificação prévia** | Máquinas, ferramentas ou espaço livre faltando; um código de versão ou uma tabela que não se encaixa |
| **Cores finais** | PGO e BOLT sem as palavras do dono de que a arquitetura está congelada |
| **Congelamento** | Um script de congelamento diferente do fixado pelo commit do produto; uma entrada ausente da lista fixada ou que não bate com o seu hash |
| **Gate de código-fonte** | Qualquer coisa que não seja PASS ou PASS com as exceções do dono |
| **Hosts e renderizadores** | Um host que carrega um caminho da máquina de build; um renderizador que não é a build final, ainda diz “staged dev build” ou tem a impressão digital de boot errada |
| **Verificação da preparação** | Qualquer entrada preparada que não seja idêntica byte a byte à última final nem uma saída registrada deste congelamento |
| **Empacotamento** | Um launcher, bootstrap ou componente que não seja a build registrada; qualquer entrada ausente (nada é empacotado) |
| **Assinatura** | Um certificado que não seja o de lançamento (“would not install as an update”), ou o nome ou o código de pacote errado |
| **Gates, provas, gates finais, dossiês** | Qualquer linha vermelha; um arquivo assinado cujo hash mudou depois da assinatura |

*Seção 07 · Falhar fechado*

## Os gates e as exceções do dono

O gate lê a árvore congelada, o registro de build e todos os pacotes, e termina com exatamente um veredito:

| Veredito | Quando |
|---|---|
| **PASS** | Todas as linhas passaram |
| **PASS WITH OWNER EXCEPTIONS** | Só linhas que o dono excetuou, nas palavras dele, registradas |
| **WAIVED (owner)** | Uma regra de paridade foi dispensada; nunca é um PASS |
| **INCOMPLETE** | Qualquer linha ainda OPEN; uma execução de desenvolvimento sempre acrescenta uma, então nunca pode passar |
| **FAIL** | Qualquer linha que falhou |

**O que o gate de código-fonte verifica.** A árvore congelada bate com o seu manifesto. As correções combinadas estão presentes, conferidas por trechos fixados no código. As tabelas concordam entre launcher, Android, empacotadores e host. Os textos de termos e de privacidade são reais. Shaders, linhas e primeira abertura estão conectados. Não há profiling nem interpretador. Os pacotes vêm de masters originais. Os saves fornecidos batem com os seus hashes. Usa-se envio direto tipado, sem decodificadores de FIFO. Todos os dezesseis jogos aparecem em todas as tabelas.

**O que os gates de pacote verificam.** A identidade de atualização (mesmo pacote, código maior, certificado de lançamento). Todo host é igual ao host compilado a partir deste congelamento. Todo arquivo é uma saída registrada cujo hash de código-fonte é igual ao da árvore congelada, por hash e nunca pela data do arquivo. Nenhuma string privada. As provas de luta e os cores com PGO+BOLT estão presentes. Os estados iniciais foram feitos a partir do boot por esta build.

> **As exceções pertencem ao dono**
>
> Só o dono decide o que é um gate ou concede uma exceção, e ela é registrada nas palavras dele, depois do único congelamento da candidata. O hash do arquivo de decisões vai para o registro de build; se o arquivo não bater, o gate não lê exceção nenhuma. Linhas sobre um jogo novo nunca podem ser excetuadas. Uma frente que quer afrouxar uma verificação para e pergunta.

*Seção 08 · Os dados do jogador*

## Atualizações que preservam todos os saves

No Android, desinstalar apaga os discos, os pacotes e os saves do jogador. Por isso todo lançamento precisa **instalar como atualização**: o mesmo nome de pacote, um código de versão estritamente maior e o mesmo certificado de lançamento. O gate de pacote verifica os três, e o passo de assinatura recusa qualquer outro certificado. Um hotfix que muda só o launcher ou o renderizador passa por um gerador de atualizações auditado que recusa qualquer outro pacote, um código que não seja maior ou qualquer mudança além do que foi declarado.

**Onde ficam os saves.** - **Linux:** a pasta de dados do usuário, por jogo
- **Windows:** a pasta local de dados de aplicativos do usuário
- **Android:** os arquivos do próprio app, por jogo

Nenhuma delas fica dentro da instalação, então substituir o programa nunca as toca.

**Os saves fornecidos nunca sobrescrevem os seus.** O modo para um jogador desbloqueado recebe a própria cópia do save fornecido, feita uma única vez e só se nenhuma existir; depois disso, ele guarda o próprio progresso. O multijogador recebe uma cópia nova de sessão a cada vez, e o save do próprio jogador nunca é gravado no netplay. Os saves fornecidos são entradas com hash, e todo pacote precisa conter exatamente esses bytes.

**Configurações mescladas, não substituídas.** Uma atualização acrescenta as chaves que faltam a um perfil existente de configurações online, em vez de substituí-lo, e assim as escolhas do jogador sobrevivem.

**Estados desta build.** Todo estado inicial empacotado precisa de um registro de criação mostrando que foi feito a partir do boot pelo host e pelo core deste lançamento. Um estado trazido de uma build mais antiga só é permitido com a palavra do dono, e só quando o core não mudou.

*Seção 09 · Nada de binários obsoletos*

## Os binários levam suas correções

Uma correção no código-fonte não significa nada se o binário final foi compilado antes dela. Por isso a cadeia amarra todo binário ao código-fonte congelado **por hash, nunca pela data**: cada host empacotado precisa ser igual ao host compilado a partir deste congelamento (depois do strip exato do empacotador), cada arquivo precisa ser uma saída registrada cujo hash de código-fonte bate com a árvore congelada, e uma lista curta de entradas fixadas precisa bater exatamente.

> **Por que é por hash**
>
> Uma candidata trazia um host do GameCube compilado em 7 de novembro, bibliotecas antigas do Windows e cores pré-BOLT para portáteis, preparados a partir de pastas de candidatas mais antigas. Um lançamento foi compilado sobre a candidata do lançamento anterior em vez de sobre os hotfixes dela, com hosts trocados à mão ao lado de gêmeos obsoletos. Um hotfix reaproveitou hosts de desktop compilados antes da correção, o que mudou a identidade de netplay de um jogo e quebrou o jogo online. Os três casos agora falham nos gates.

*Seção 10 · Manual de sobrevivência*

## Armadilhas que custaram horas de verdade

- **1. Uma regra compartilhada fechou quatro jogos lançados** *(PSP · Gundam, 2.2)* Uma barreira de pré-carregamento do pacote inteiro escrita para o jogo novo fazia os quatro jogos de PSP mais antigos fecharem no primeiro quadro quando seus pacotes estavam vinculados, e ninguém os iniciou. Agora a barreira vale só para os jogos de pré-carregamento exclusivo.

- **2. Uma lista em três empacotadores** *(PSP · Gundam, 2.2)* O jogo novo estava ausente da lista de componentes de som nos três empacotadores e parava quando um vídeo começava. Só foi corrigido num hotfix. Daí o cadastro a partir do `git grep`, em todos os pontos.

- **3. Um core que lutava, mas não iniciava** *(PSP · Bleach, 2.3)* Cinco minutos de luta em modo headless, e nada iniciava pelo launcher, porque o cadastro nunca tinha começado. Cadastre em um único commit, cedo.

- **4. “Not registered in table X”** *(2.2)* Essa mensagem parou a cadeia final várias e várias vezes. Daí o verificador.

- **5. Um congelamento rodado duas vezes** *(2.2)* Um reinício rodou o congelamento de novo e apagou 116 exceções aplicadas, porque um congelamento novo começa sem nenhuma. Um congelamento por candidata; as exceções vêm depois dele.

- **6. Hashes de pacote apontando para arquivos marcadores** *(PSP · Gundam, 2.2)* Todos os cinco hashes de textura da tabela de lançamento apontavam para arquivos provisórios. Agora os pacotes são selados e verificados por hash.

- **7. O gate testou o arquivo antigo** *(1.9)* O empacotamento falhou e o gate aprovou o pacote anterior. Agora os passos de build apagam as saídas primeiro, e o gate lê os payloads de dentro do próprio pacote.

- **8. Uma final submetida ao gate como execução de desenvolvimento** *(2.1)* Agora uma execução de desenvolvimento sempre deixa uma linha OPEN, e a cadeia recusa o modo de desenvolvimento para uma final.

- **9. Um nome de usuário dentro de um binário de host** *(ensaio 2.2)* Um host de GBA compilado com informações de depuração levava o nome de usuário da máquina de build. Agora uma verificação de caminhos roda logo depois que os hosts são compilados (impressa na Seção 12).

- **10. Um disco cheio que ainda dizia OK** *(2.1)* Uma máquina de build caiu para 0.2 GB e os renderizadores saíram truncados enquanto a preparação imprimia OK. Pisos de espaço na verificação prévia e em todo passo.

- **11. Um header ausente derrubou uma final** *(2.4)* Um header ausente da lista fixada do congelamento parou uma candidata nos launchers do Linux. Prove primeiro que a lista está completa numa cópia congelada temporária.

- **12. Uma falha escondeu todas as linhas seguintes** *(2.2)* Um pacote sem um dos membros derrubou o gate inteiro, então nenhuma linha posterior rodou. Agora um membro ausente vira uma linha FAIL.

*Seção 11 · Traga o seu próprio lançamento*

## O que você pode copiar agora mesmo

**Cadastre a partir do jogo anterior.** `git grep -l PREVIOUS_ID`, acrescente o id novo a todo arquivo, um único commit, depois um verificador que percorre todos os pontos.

**Comportamento atrás de um id.** Tabelas indexadas pelo id do jogo, para que um jogo sem linha rode exatamente o caminho antigo.

**Apague as saídas primeiro.** Todo passo de build remove as próprias saídas antes de rodar e em caso de falha, para que nada obsoleto possa se passar por novo.

**Por hash, nunca pela data.** Amarre todo binário final ao código-fonte congelado por hash, e recuse tudo o que você não conseguir amarrar.

*Seção 12 · Código completo e reutilizável do kit de ferramentas Nimbus*

## Código de referência reutilizável (linha a linha)

Cada listagem é um arquivo completo do Nimbus tal como os lançamentos publicados o usam, exceto os dois trechos marcados com seus números de linha. Comentários que citavam frentes internas, pessoas, documentos ou um nome de usuário foram encurtados; nenhuma linha de código foi alterada. Nenhum desses arquivos contém uma chave, um certificado ou um endereço. Os caminhos são relativos à pasta de ferramentas ou à árvore de código-fonte.

**Listagem — 1. tools/ttt/check_ps2_game.sh — O verificador de cadastro do PS2** (Bash · 167 linhas)

```bash
#!/bin/bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# check_ps2_game.sh [PS2_ID] [--tree PRODUCT_ROOT] [--functional]: every plumbing site of a PS2 game (1.8 PLUMB, modelled on check_psp_game.sh;
# Per-game constants and launcher limits come from tools/releases/2.3/ps2_games.json; the rows follow the sites Infinite World and Super DBZ went through, plus the rows the twelfth-game checklist
# of the Tenkaichi 3 design programme lists).
# DONE [marker] = a plain grep, DONE [ran] = a command ran and passed (--functional), WAIT = needs a built module / another lane's file (CORE, GS, NET) or a fact that does not exist yet: reported, never counted OPEN here
# (gate22.py source turns every WAIT into an OPEN gate item). OPEN = a site that still lacks the game. Last line: counts. Exit 1 when open>0.
M=$(cd "$(dirname "$0")/../.." && pwd) || exit 2
R=$M/..
P=SLUS21842; FUNC=0; done_n=0; open_n=0; wait_n=0; ran_n=0; skip_n=0
while [ "$#" -gt 0 ]; do
  case "$1" in
    SL[UEP]S[0-9][0-9][0-9][0-9][0-9]) P=$1;;
    --tree) [ "$#" -ge 2 ] && [ -n "$2" ] || { echo 'check_ps2_game: --tree needs a product root' >&2; exit 2; }; R=$2; shift;;
    --functional) FUNC=1;;
    *) echo "check_ps2_game: unknown argument: $1" >&2; exit 2;;
  esac
  shift
done
cd "$R" || exit 2
TAB=${NIMBUS_PS2_GAMES_TABLE:-$M/tools/releases/2.3/ps2_games.json}   # 2.4: a release gate names its own table (gate24 passes tools/releases/2.4/ps2_games.json); default = the 2.3 table, unchanged for the 2.3 / 2.3.5 trees
[ -f "$TAB" ] || { echo "check_ps2_game: no $TAB"; exit 2; }
settings=$(python3 -I - "$TAB" "$P" <<'PY'
import json, os, sys
t = json.load(open(sys.argv[1])); g = t['games'].get(sys.argv[2])
if g is None: print('echo "check_ps2_game: no row for ' + sys.argv[2] + ' in the game table"; exit 2'); sys.exit(0)
c = g['checker']
def q(v): return "'" + str(v).replace("'", "'\\''") + "'"
iso_file = c['iso_file'].replace('$HOME/', os.path.expanduser('~/'), 1) if c['iso_file'].startswith('$HOME/') else c['iso_file']
for k, v in (('ALIAS', c['alias']), ('ELF', c['elf_sha256']), ('ISO', c.get('iso_sha256') or ''), ('PACKHINT', c['pack_hint']), ('CARD', c['card']), ('ENVF', c['env_flag']), ('ISOFILE', iso_file),
             ('IDX', c['index']), ('SLOTD', c['slot_disc']), ('SLOTP', c['slot_pack']), ('SLOTM', c.get('slot_movie', '')), ('BOOTELF', c['boot_elf']), ('SAVEF', c['save_folder']), ('NSLOT', c.get('launcher_nslot', t['launcher_nslot'])), ('NGAMES', c.get('launcher_ngames', t['launcher_ngames']))):
    print('%s=%s' % (k, q(v)))
PY
) || exit 2
eval "$settings"
chk() { local label=$1 file=$2 pat=$3
  if [ -n "$pat" ] && [ -e "$file" ] && grep -qE -- "$pat" "$file"; then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'OPEN   %-62s %s\n' "$label" "$file"; open_n=$((open_n+1)); fi; }
wt() { local label=$1 file=$2 pat=$3
  if [ -n "$pat" ] && [ -e "$file" ] && grep -qE -- "$pat" "$file"; then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'WAIT   %-62s %s (needs a built module / another lane / a fact that does not exist yet)\n' "$label" "$file"; wait_n=$((wait_n+1)); fi; }
fn() { local label=$1; shift
  if [ "$FUNC" != 1 ]; then printf 'SKIP   %-62s (use --functional)\n' "$label"; skip_n=$((skip_n+1)); return; fi
  if "$@" > /tmp/check_ps2_fn.$$ 2>&1; then printf 'DONE   %-62s [ran] %s\n' "$label" "$(tail -1 /tmp/check_ps2_fn.$$ | cut -c1-70)"; done_n=$((done_n+1)); ran_n=$((ran_n+1))
  else printf 'OPEN   %-62s [ran, FAILED] %s\n' "$label" "$(tail -1 /tmp/check_ps2_fn.$$ | cut -c1-70)"; open_n=$((open_n+1)); fi; rm -f /tmp/check_ps2_fn.$$; }
RS=platform/android/app/src/com/nimbus/crossplay/RuntimeStore.java
echo "== $P (PS2) plumbing sites (constants from $TAB)"
chk "L1  launcher games.tsv row"                         launcher/games.tsv "^$P	"
chk "L2a launcher NSLOT $NSLOT"                           launcher/trilogy_mode.inc "^#define NSLOT $NSLOT([[:blank:]]|$)"
chk "L2b launcher slot_def disc row"                     launcher/trilogy_mode.inc "\{\"$P\", SK_DISC,"
chk "L2c launcher slot_def texture row"                  launcher/trilogy_mode.inc "\{\"$P\", SK_TEX,"
if [ -n "$SLOTM" ]; then
  chk "L2d launcher slot_def movie row"                  launcher/trilogy_mode.inc "\{\"$P\", SK_MOV,"
fi
maxg=$(sed -nE 's@^#define MAXG ([1-9][0-9]*)[[:blank:]]*((/\*|//).*)?$@\1@p' launcher/nimbus_launcher.c 2>/dev/null)
if [[ $maxg =~ ^[0-9]+$ ]] && [ "$maxg" -ge "$NGAMES" ]; then
  printf 'DONE   %-62s %s [marker]\n' "L3  launcher MAXG headroom (>= $NGAMES)" launcher/nimbus_launcher.c; done_n=$((done_n+1))
else
  printf 'OPEN   %-62s %s\n' "L3  launcher MAXG headroom (>= $NGAMES)" launcher/nimbus_launcher.c; open_n=$((open_n+1))
fi
if [ -n "$ENVF" ]; then chk "L4  launcher env gate $ENVF"                        launcher/nimbus_launcher.c "$ENVF"
else   # 2.2: a game with env_flag "" has NO dev gate (owner 2026-11-14): its id must not be in psp_row_enabled
  if ! grep -qE -- "strcmp\(id, \"$P\"\) \? \"NIMBUS_" launcher/nimbus_launcher.c; then printf 'DONE   %-62s %s [marker]\n' "L4  launcher: no dev gate for $P (owner order)" launcher/nimbus_launcher.c; done_n=$((done_n+1))
  else printf 'OPEN   %-62s %s\n' "L4  launcher: $P is hidden behind a dev gate (owner: none)" launcher/nimbus_launcher.c; open_n=$((open_n+1)); fi; fi
chk "L5  PS2 disc header gate (PVD+SYSTEM.CNF+ELF sha)"  launcher/ps2_dbz.inc "$ELF"
chk "L6  gate wired into head_slot / psp_file_probe"      launcher/project_dbz.inc "ps2_id_from_prefix"
chk "L7  Find: slot_for_pack name hint"                  launcher/find_dbz.inc "$PACKHINT"
chk "L8  u_game_tab row"                                 launcher/map_dbz.inc "\"$P\", \"$CARD"
chk "L9  u_plat_tab PS2 colour"                          launcher/map_dbz.inc "\{\"PS2\""
chk "L10 game_platform() -> by the one game table"        launcher/ui17_pages.inc "game_plat_of\(id\)"
chk "L11 Quick Match literal id list (trilogy_mode.inc)" launcher/trilogy_mode.inc "strcmp\(g->id, \"$P\"\)"
# 2.2 (FIX lane, BUGFIX-LOG 2026-11-16 00:15 "THE FILE-SLOT PILLOW PAGE IS RETIRED"): the capsule columns (capsule_colsN) and ball arrays (ball_xN) of that page are
# gone, so a game adds none; L12 / L13 now check they stay gone, and the game's own card row in u_game_tab (L8) carries its emblem and Dragon Ball flag,
# which gate22.py dball_rows / emblem_rows judge for the whole table
nochk() { local label=$1 file=$2 pat=$3
  if [ -e "$file" ] && ! grep -qE -- "$pat" "$file"; then printf 'DONE   %-62s %s [marker: absent]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'OPEN   %-62s %s\n' "$label" "$file"; open_n=$((open_n+1)); fi; }
nochk "L12 retired pillow page: no capsule column to add"  launcher/trilogy_mode.inc "capsule_cols[0-9]+\(void\)"
nochk "L13 retired pillow page: no ball position array"    launcher/trilogy_mode.inc "ball_x[0-9]+\[NSLOT\]"
chk "L14 card emblem / last-card test names the table"   launcher/tests/card_emblem_test.c "$P"
chk "S1  save vault help text names the game"            launcher/save_vault.inc "$P"
chk "S2  vault allowlist: card folder $SAVEF"            launcher/vault/save_allowlist.inc "$SAVEF"
chk "S3  common allowlist: card folder $SAVEF"           platform/common/save_allowlist.json "$SAVEF"
chk "S4  save tools: make_world.py"                      "$M/tools/saves/make_world.py" "$P"
chk "S5  save tools: test_allowlist.py"                  "$M/tools/saves/test_allowlist.py" "$P"
chk "S6  save tools: twin_device.sh"                     "$M/tools/saves/twin_device.sh" "$P"
wt  "H1  host identity table (ps2_disc_intake; CORE)"       host-n6/ps2_disc_intake.c "\"$P\""
wt  "H2  host: netplay rule row (oc_rule / win addresses)" host-n6/nimbushost_ps2_np.c "\"$P\""
chk "T1  ticket alias release_ticket.h"                  platform/components/release_ticket.h "\"$P\",\"$ALIAS\""
chk "T2  ticket alias ticket_alias.py"                   "$M/tools/releases/ticket_alias.py" "'$P':'$ALIAS'"
chk "T3  ticket alias ReleaseTicket.java"                platform/android/app/src/com/nimbus/crossplay/ReleaseTicket.java "\"$P\",\"$ALIAS\""
chk "T4  sign_component.py accepts the id"               "$M/tools/releases/sign_component.py" "'$P'"
chk "T5  package_component.py accepts the id"            "$M/tools/releases/package_component.py" "'$P'"
chk "T6  add_psp_core.py accepts the id"                 "$M/tools/releases/add_psp_core.py" "'$P'"
chk "C1  pack_trilogy.py PS2 block (--ps2-host/-core/-graphics)" package/pack_trilogy.py "'$P': '"
chk "C1b pack_trilogy.py NAME_OK lists the id"           package/pack_trilogy.py "NAME_OK.*\|$P[|)]"
chk "C2  audit FORBIDDEN_SHA256 retail ELF"              "$M/tools/releases/audit_psp_package.py" "$ELF"
wt  "C3  audit FORBIDDEN_SHA256 retail ISO (needs the ISO hash)" "$M/tools/releases/audit_psp_package.py" "$ISO"
chk "C4  game_derived.inc.sh PS2 filters"                "$M/tools/ttt/game_derived.inc.sh" "games/$P/core"
chk "C5  game table (ps2_games.json + ps2_table.py)"      "$TAB" "\"$P\""
chk "C6  Windows package.py PS2_GAMES"                   platform/windows/package.py "PS2_GAMES = \(.*'$P'"
chk "C7  Android package.py PS2_GAMES"                   platform/android/package.py "PS2_GAMES=\(.*'$P'"
chk "C8  Android component_pack.py accepts the id"       platform/android/component_pack.py "'$P'"
chk "A1  Android RuntimeStore ids/slots/gate"            $RS "ps2Id"
chk "A1b Android RuntimeStore IDS lists the id"          $RS "IDS=\{[^}]*\"$P\""
chk "A1c Android RuntimeStore slots $SLOTD / $SLOTP"      "$RS" "DISC_SLOT=\{([^,}]*,){$IDX}$SLOTD[,}].*TEXTURE_SLOT=\{([^,}]*,){$IDX}$SLOTP[,}]"
if [ -n "$SLOTM" ]; then
  chk "A1f Android RuntimeStore movie slot $SLOTM"        "$RS" "MOVIE_SLOT=\{([^,}]*,){$IDX}$SLOTM[,}]"
fi
chk "A1d Android RuntimeStore PS2_OURS ELF hash"         $RS "$ELF"
chk "A1e Android RuntimeStore isPs2 / save folder"       $RS "\"$P\".equals\(game\)"
chk "A2  Android launcher_scene.c scene row"             platform/android/launcher_scene.c "$P"
chk "A3  Android android_main.cpp accept list + ps2 host" platform/android/android_main.cpp "game==\"$P\""
chk "A4  Android build.sh PS2 core/host/renderer flags"  platform/android/build.sh "NIMBUS_ANDROID_CORE_$P"
chk "A6  Android release-cores.json placeholder"         platform/android/release-cores.json "\"$P\""
wt  "A7  Android touch / input map tests (GS)"             platform/android/tests/input_map_test.cpp "$P"
chk "B1  Linux bootstrap is_ps2_game"                    platform/linux/bootstrap.cpp "is_ps2_game.*$P"
chk "B1b Linux bootstrap launch_ps2"                     platform/linux/bootstrap.cpp "launch_ps2"
chk "B2  Linux runtime_store.cpp accepts the id"         platform/linux/runtime_store.cpp "$P"
chk "B3  Windows bootstrap is_ps2_game"                  platform/windows/bootstrap.cpp "is_ps2_game.*$P"
chk "B4  Windows games.tsv row"                          platform/windows/games.tsv "^$P	"
chk "B5  generate_compat.py GAMES"                       platform/windows/generate_compat.py "'$P'"
chk "B6  crossplay manifest present"                     "$M/tools/nimbus-crossplay/$P-rp5.json" "\"game\": \"$P\""
chk "B7  Windows qualification-candidates.json row"      platform/windows/qualification-candidates.json "\"game\": \"$P\""
wt  "D1  HUD gate row (boxes are measured on a real fight frame: GS / TEX)" "$M/tools/hud/hud_gate.tsv" "[[:space:]]$P[[:space:]]"
chk "D2  HUD gate hosts (hud_gate_hosts.sh)"             "$M/tools/hud/hud_gate_hosts.sh" "$P\)"
wjson() { local label=$1 file=$2   # 2.2 PLUMB: W1 reads THIS game's row (the 2.1 grep matched any game's hashes: with a second game recorded it would have said DONE for a game without cores)
  if [ -f "$file" ] && python3 -I - "$file" "$P" <<'PY'
import json, re, sys
f = (json.load(open(sys.argv[1]))['games'].get(sys.argv[2]) or {}).get('final_core_sha256') or {}
sys.exit(0 if all(re.fullmatch(r'[0-9a-f]{64}', str(f.get(k, ''))) for k in ('linux', 'arm64', 'windows')) else 1)
PY
  then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'WAIT   %-62s %s (needs a built module / another lane / a fact that does not exist yet)\n' "$label" "$file"; wait_n=$((wait_n+1)); fi; }
wjson "W1  release core hashes recorded (ps2_games.json final_core_sha256, all three)" "$TAB"
wjson2() { local label=$1 file=$2   # W2 reads the JSON (the 2.2 grep could never match the multi-line indent-1 file, so W2 WAITed even for approved cores)
  if [ -f "$file" ] && python3 -I - "$file" "$P" <<'PY'
import json, sys
e = (json.load(open(sys.argv[1]))['cores'].get(sys.argv[2]) or {})
sys.exit(0 if e.get('owner_approved') is True else 1)
PY
  then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'WAIT   %-62s %s (needs a built module / another lane / a fact that does not exist yet)\n' "$label" "$file"; wait_n=$((wait_n+1)); fi; }
wjson2 "W2  Android arm64 core approved in release-cores" platform/android/release-cores.json
wt  "W3  netplay wired in the PS2 bootstrap (--np-*)"    platform/linux/bootstrap.cpp "np-host"
wt  "G1  renderer registry row (precompile_registry.hpp)" renderer/base/include/nimbus/precompile_registry.hpp "\"$P\""
wt  "G2  stencil rule row (gs_precompile.hpp)"           renderer/base/graphics/gscore/include/gscore/gs_precompile.hpp "\"$P\", StencilRule"
wt  "G3  boot set record"                                renderer/base/precompile/$P/boot-set.json "\"game\""
wt  "G4  gscore_boot.cpp game list"                      renderer/base/graphics/gscore/tools/gscore_boot.cpp "$P"
wt  "G5  stutter gate scripts"                           renderer/base/tests/stutter_gate/gate_scripts.tsv "$P"
wt  "G6  touch gate game row"                            renderer/base/tests/touch_gate/touch_gate.cpp "$P"
wt  "G7  input map row (input_map.hpp)"                  renderer/base/native/sagas/input_map.hpp "$P"
wt  "V1  VU1 sweep row (vu1sweep.py)"                    "$M/tools/nimbus-lifter-ps2/vu1sweep.py" "$P"
wt  "V2  lifter / build_lifted.sh knows the game"        "$M/tools/nimbus-lifter-ps2/build_lifted.sh" "$P"
wt  "V3  fight gate table"                               "$M/tools/nimbus-lifter-ps2/fight_gate.py" "$P"
wt  "G8  game folder games/$P (INTAKE, host.conf)"       games/$P/game.env "."
if [ "$P" = SLPS25499 ]; then export NIMBUS_TEST_REQUIRE_YYH=1; fi
fn  "F1  launcher PS2 probe test (ASan/UBSan)"           bash launcher/tests/build_psp_probe_test.sh ps2_probe_test.c
fn  "F2  host identity table test"                       bash -c 'gcc -I host-n6 "$1" host-n6/ps2_disc_intake.c host-n6/nimbushost_ps2_sha256.c -o /tmp/pit.$$ && /tmp/pit.$$; r=$?; rm -f /tmp/pit.$$; exit $r' _ "$M/tools/ttt/ps2_disc_intake_test.c"
fn  "F3  ticket alias (python + C + Java)"               env NIMBUS_PRODUCT_ROOT="$PWD" bash "$M/tools/ttt/test_ticket_alias.sh"
fn  "F4  audit tests"                                    python3 -I "$M/tools/releases/test_audit_psp_package.py"
fn  "F5  game_derived unit table"                        env RC_UNIT_ONLY=1 bash "$M/tools/ttt/test_rc_merge_gamederived.sh"
fn  "F6  Windows package rows"                           python3 -I platform/windows/tests/test_package_games_rows.py
if [ -f "$ISOFILE" ]; then fn "F7  Python disc twin vs launcher on real prefix"    bash -c 'set -o pipefail; python3 -I platform/components/psp_disc.py --ps2 "$1" | grep "id=$2 ok=1"' _ "$ISOFILE" "$P"
else printf 'SKIP   %-62s (no disc image at %s)\n' "F7  Python disc twin vs launcher on real prefix" "$ISOFILE"; skip_n=$((skip_n+1)); fi
echo "SUMMARY $P: done=$done_n (ran=$ran_n) open=$open_n wait=$wait_n skip=$skip_n"
[ $open_n -eq 0 ]
```

**Listagem — 2. renderer/base/include/nimbus/pack_preload_only.hpp — Uma lista explícita por jogo** (C++ · 33 linhas)

```cpp
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// PARITY 3.8 per game (owner 2026-11-16: for 2.2 twelve games keep loading their legacy packs the way 2.1 does; Ultimate Ninja 5 and Gundam vs. Gundam NEXT
// PLUS "must fully meet 3.8": whole pack preloaded before play, compressed packs; asked how the gate's code check can show that while the console's shared
// code keeps the old route for the others: "Make that check per game").
//
// kPreloadOnlyGames: the games whose session takes ONLY a finished compressed pack, preloaded whole before play. For such a game every function of the old
// route (read / decode / fix up / build mips / upload at a texture's first draw) refuses at its first statement:
//     if (nimbus::packs::preload_only()) return ...;
// and a linked pack that is not a finished compressed pack is refused whole (the originals are drawn). The gate's code check (tools/releases/2.2/packrule22.py)
// reads this list from this file and, for a game in it, treats a function that begins with that refusal as never doing a pack stage for the game.
// Adding a game here makes its old route dead at run time, not only in the check. A game is added only with the owner's word.
#pragma once
#include <atomic>
#include <string_view>

namespace nimbus::packs {
inline constexpr std::string_view kPreloadOnlyGames[] = {
    "SLES55605",   // Naruto Shippuden: Ultimate Ninja 5 (PS2)
    "NPJH50107",   // Gundam vs. Gundam NEXT PLUS (PSP). Owner 2026-11-16 18:40, asked "may I add GvG to the preload-only list? It means
                   // GvG loads only its finished compressed pack, whole, before play, exactly like UN5": "yes". Its route: psp_graphics.cpp prepare_packs at the load barrier.
    "NPHG00087",   // Bleach: Heat the Soul 7 (PSP). Owner 2026-11-20: "2.3 Is adding bleach at full parity"; "Bleach is just brought to full parity".
                   // Rule 3.8 is a parity line, and the approved 2.3 plan (step 4) has the game join this list. The same route as Gundam vs. Gundam.
    "SLPS25499",   // Yu Yu Hakusho Forever (PS2): owner ordered 3.8 preload-only at UN5 parity.
};
inline std::atomic<bool> g_preload_only{false};
// the session's game (the console front end's prepare(game id), once, before any pack is opened)
inline void set_game(std::string_view id) {
  bool on = false;
  for (const auto g : kPreloadOnlyGames) on = on || g == id;
  g_preload_only.store(on, std::memory_order_relaxed);
}
inline bool preload_only() { return g_preload_only.load(std::memory_order_relaxed); }
}  // namespace nimbus::packs
```

**Listagem — 3. gscore/include/gscore/gs_precompile.hpp lines 97–123 — Linhas do renderizador por jogo** (C++ · 27 linhas)

```cpp
struct GameChoice { std::string_view id; StencilRule stencil; };
inline constexpr GameChoice kGameChoices[] = {
    {"SLUS21842", StencilRule::LiveBuffer},   // Dragon Ball Z: Infinite World
    {"SLUS21442", StencilRule::Keep},   // Super Dragon Ball Z
    // 2.1 (GS R1, 2026-11-11): the START rule, chosen as Infinite World's row was: the game draws with DATE through both contexts on one
    // colour buffer (models and HUD), the case LiveBuffer exists for.
    // Not yet measured: confirm or change it from a fight capture replayed under keep / live-buffer.
    {"SLUS21678", StencilRule::LiveBuffer},   // Dragon Ball Z: Budokai Tenkaichi 3
    // 2.2 (2026-11-14): START row only, so the dev host can open a window (no row, no session). Not measured: the rule is chosen per
    // game from fight captures replayed under keep / live / live-buffer, and the owner locks it in after the numbers (owner 2026-11-11).
    {"SLES55605", StencilRule::LiveBuffer},   // Naruto Shippuden: Ultimate Ninja 5 (Europe)
    // 2.4: START row only, so the dev host can open a window under its own id (the first runs borrowed
    // Infinite World's LiveBuffer row through NIMBUS_GAME_ID and rendered cleanly to the title). Not measured: the rule is chosen
    // per game from fight captures replayed under keep / live / live-buffer, and the owner locks it in after the numbers.
    {"SLPS25499", StencilRule::LiveBuffer},   // Yu Yu Hakusho Forever (Japan)
};
constexpr const GameChoice* game_choice(std::string_view id) { for (const GameChoice& g : kGameChoices) if (g.id == id) return &g; return nullptr; }
struct Gs21Choice { std::string_view id; uint32_t gs21; };
// STUTTER-FP-BEGIN gscore-gs21 (2.4: a game's flags decide its boot set (kGs21NativeRows drops the stencil), so they are part of
// the PS2 boot fingerprint: changing one stales the records; tests/stutter_gate/fingerprint.py, tests/precompile_gate/test_verify_precompile.py)
inline constexpr Gs21Choice kGameGs21[] = {
    {"SLUS21678", uint32_t(kGs21Merge | kGs21AnyScale | kGs21Shuffle | kGs21IndexRead | kGs21WriteSplit | kGs21ReadInside | kGs21KeyColours | kGs21AlphaOnly | kGs21FixCopy | kGs21SubmitThread | kGs21Outline | kGs21Rows | kGs21Fog | kGs21Blur)},   // Dragon Ball Z: Budokai Tenkaichi 3 (kGs21NoDeadDepth measured slower: 2026-11-12 matched runs 37.9 vs 40.3 at 4x)
    {"SLES55605", uint32_t(kGs21Merge | kGs21AnyScale | kGs21KeyColours | kGs21DepthAlias | kGs21RtwContent | kGs21OwnRows | kGs21NativeRows | kGs22NativeGlow)},   // 2.2 Ultimate Ninja 5: the behaviours its own frames called for (w002: merge circuit, display at another scale) + TEX key rule B
    {"SLPS25499", uint32_t(kGs21Merge | kGs21AnyScale | kGs21IndexRead | kGs21NativeRows | kGs24YyhRows)},   // 2.4 YYH: merge/scale A/B, PSMT8H over CT32, UN5 native triangle/submit/early-Z/no-stencil path, own fast rows. Texture key rule A, no kGs21KeyColours.
};
// STUTTER-FP-END gscore-gs21
constexpr uint32_t game_gs21(std::string_view id) { for (const Gs21Choice& g : kGameGs21) if (g.id == id) return g.gs21; return kGs21None; }
```

**Listagem — 4. host-n6/nimbushost_psp_machine.c lines 695–701 — Tabelas presas a um único jogo** (C · 7 linhas)

```c
  m->tables[n] = nimbus_psp_kernel_hle(); m->table_names[n++] = NIMBUS_PSP_KERNEL_TABLE_NAME;
  m->tables[n] = nimbus_psp_sys_hle(); m->table_names[n++] = "sys(L7a)";
  m->tables[n] = nimbus_psp_sys_ext17_hle(); m->table_names[n++] = "sys-ext(1.7)";   /* NIDs Tag Team does not import */
  m->tables[n] = nimbus_psp_sys_ext20_hle(); m->table_names[n++] = "sys-ext(2.0)";   /* 2.0: NIDs only Ridge Racer 2 imports */
  const int is_bleach = m->cfg.program->game_id && !strcmp(m->cfg.program->game_id, "NPHG00087");   /* 2.3 (owner 2026-11-21): the 2.3 tables bind for Bleach only; every other PSP game binds exactly as in 2.2.1/2.2.2 */
  if (is_bleach) { m->tables[n] = nimbus_psp_sys_ext23_hle(); m->table_names[n++] = "sys-ext(2.3)"; }   /* 2.3: NIDs only NPHG00087 imports */
  m->tables[n] = nimbus_psp_io_hle(); m->table_names[n++] = "io(L6)";
```

**Listagem — 5. tools/releases/2.4/host_paths_check24.py — Nenhum caminho da máquina de build num host** (Python 3 · 53 linhas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""host_paths_check24.py (2.2, after rehearsal r4): no host the chain builds may carry a build machine's folder name into a package.
Rehearsal r4 failed at the very end, in the Linux package audit (tools/releases/1.8/audit17.py: "HIT <username>" in AZJE70.host / BDBE70.host):
the GBA host, built from source since 2.2 with -g, carried its compile directory. This check gives the same verdict right after the hosts are
built (build_hosts24.sh), on the bytes the packager will ship.

  host_paths_check24.py [--tree TREE] [--raw FILE ...] [--strip-unneeded FILE ...] [--strip-debug FILE ...]

--raw: the file as built (the GBA host: its recipe maps the source root to /build, so it is clean before any strip);
--strip-unneeded / --strip-debug: the file through that `strip`, as package/pack_trilogy.py adds it to the .run.
The forbidden names are read from the tree's audit17.py (its `private` tuple), never typed here, so the two cannot drift.
Prints one "ok" / "FAIL" line per file and HOST-PATHS-OK or HOST-PATHS-FAILED; exit 0 / 1.
"""
import ast, subprocess, sys, tempfile
from pathlib import Path

def private_names(tree):
    src = (Path(tree) / 'tools/releases/1.8/audit17.py').read_text()
    for node in ast.walk(ast.parse(src)):
        if isinstance(node, ast.Assign) and any(isinstance(t, ast.Name) and t.id == 'private' for t in node.targets):
            v = ast.literal_eval(node.value)
            if v and all(isinstance(x, bytes) for x in v): return tuple(v)
    sys.exit('host_paths_check24: no `private` tuple in tools/releases/1.8/audit17.py')

def shipped_bytes(path, how):
    if how == 'raw': return Path(path).read_bytes()
    with tempfile.TemporaryDirectory() as t:   # a temp file: strip cannot write to a pipe
        subprocess.run(['strip', '--' + how, '-o', t + '/h', str(path)], check=True, capture_output=True)
        return Path(t + '/h').read_bytes()

def main(argv):
    tree = Path(__file__).resolve().parents[4]; how = None; jobs = []
    it = iter(argv)
    for a in it:
        if a == '--tree': tree = Path(next(it, '') or sys.exit('--tree TREE'))
        elif a in ('--raw', '--strip-unneeded', '--strip-debug'): how = a[2:]
        elif a.startswith('--') or how is None: sys.exit(__doc__)
        else: jobs.append((how, a))
    if not jobs: sys.exit(__doc__)
    names = private_names(tree); bad = 0
    for how, f in jobs:
        try: d = shipped_bytes(f, how)
        except (OSError, subprocess.CalledProcessError) as e:
            print(f'FAIL {f} ({how}): cannot be read or stripped ({e})'); bad += 1; continue
        hits = [n.decode(errors='replace') for n in names if n in d]
        print(f'{"FAIL" if hits else "ok  "} {f} ({how}): ' + ('carries no build-machine folder name' if not hits else 'carries ' + ', '.join(hits)))
        bad += bool(hits)
    print('HOST-PATHS-OK' if not bad else f'HOST-PATHS-FAILED: {bad} file(s)')
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
```

---

<!-- Capítulo 10: De um app para três -->

*Capítulo 10 · Produtos*

# De um app para três: separando jogos em apps independentes

Às vezes um jogo merece um app só seu: nome e ícone próprios, Library própria, calendário de lançamentos próprio. Este capítulo mostra como separar jogos de um launcher multijogo em apps próprios sem fazer fork do código. Uma única árvore de código-fonte gera todos os apps. Cada app é uma linha numa tabela, e um gerador transforma essa linha em tudo o que torna o app distinto. Um único conjunto de ferramentas compila, submete a gates e lança todos eles. O exemplo resolvido são três apps GBA independentes, compilados a partir do mesmo runtime, renderizador e launcher do app de 16 jogos.

Uma árvore · Uma linha por app · Instalações lado a lado · Um conjunto de ferramentas · Medido a partir do código · Inclui código de referência reutilizável

*Seção 01 · Primeiros princípios de engenharia*

## Não faça fork: uma árvore, uma linha por app

O jeito óbvio de fazer um segundo app é copiar o primeiro e alterá-lo. Em uma semana as cópias se distanciam, uma correção entra numa e não nas outras, e cada bug precisa ser corrigido três vezes. Em vez disso, mantenha uma única árvore de código-fonte e transforme tudo o que muda de um app para outro em **dados**: uma linha por app numa única tabela. Um gerador lê a linha selecionada no momento da build e produz o nome do app, o id do pacote, as pastas, as cores, o brasão e a lista de jogos. O código do runtime, do renderizador, do host e do launcher é o mesmo para todos os apps.

*Figura 1 — Tudo o que torna um app distinto é uma linha; tudo o que o faz funcionar é compartilhado.*

> Rótulos do diagrama: UMA ÁRVORE DE CÓDIGO · UMA LINHA POR APP · UM GERADOR · TABELA DE APPS · saba · kirba · triba · nome, id do pacote, pastas, · paleta, brasão, jogos · GERADOR · constantes Java, um header C, · a allowlist de saves; recusa · linha ruim ou ausente · CÓDIGO COMPARTILHADO · cores do Lifter, runtime CPU, · dispositivos, renderizador, · host, netplay, launcher · TRÊS APPS · Cada um com instalação, · Library, saves e lançamento · próprios, lado a lado · A build seleciona uma linha (NIMBUS_GBA_APP); uma build sem linha, com linha desconhecida ou com linha provisória para lançamento é recusada.

*Seção 02 · A divisão*

## O que todo app compartilha, o que cada app tem de seu

**Compartilhado, sem mudanças, entre os três apps.** O runtime da CPU e os dispositivos do GBA, o módulo do core nativo, o runtime de áudio, o renderizador compartilhado, os hosts, o lobby, o launcher, as três camadas de plataforma e o empacotador. Uma correção em qualquer um deles entra uma vez e chega a todos os apps no próximo lançamento de cada um.

**De cada app, e tudo isso são dados.** A sua linha na tabela, os seus ícones para cada plataforma, os seus registros de lançamento e os dados por jogo (a receita do core de cada jogo, as configurações do host, os estados do Quick Match). A allowlist de saves é um único arquivo compartilhado, mas cada app é compilado só com as suas próprias linhas.

### Identidade, por produto

|  | TNRP | SABA | KirBA | TriBA |
|---|---|---|---|---|
| **Application id no Android** | `com.nimbus.crossplay` | `org.nimbusrecomp.saba` | `org.nimbusrecomp.kirba` | `org.nimbusrecomp.azle01` |
| **Título do app** | Nimbus | SABA by TNRP | KirBA by TNRP | TriBA by TNRP |
| **Pasta de configuração no Linux** | `nimbus` | `nimbus-saba` | `nimbus-kirba` | `nimbus-zelda` |
| **Id de desktop no Linux** | nimbus | saba | kirba | triba |
| **Pasta no Windows** | `Nimbus` | `NimbusSaba` | `NimbusKirba` | `NimbusZelda` |
| **Jogos** | 16 | 3 | 2 | 2 cartuchos (um contém dois jogos) |

A árvore independente é irmã da árvore de 16 jogos, não uma cópia mantida em sincronia: o host GBA de lá ganhou netplay com rollback, estados iniciais gravados e até quatro consoles conectados. Isso não é problema, porque os dois produtos compartilham um design e um conjunto de ferramentas, não um binário.

*Seção 03 · Dados, não branches*

## A linha do app e o seu gerador

Cada linha guarda o nome, o título e a versão do app, o version code e o pacote Android, o namespace de configuração e a pasta de projeto, o id no Linux e a pasta no Windows, os ícones, o brasão e a paleta de 23 cores, as pastas em que ele procura os arquivos do jogador, uma lista de palavras de marca que ele nunca pode exibir, e os seus jogos, com as vagas e os modos de cada um. Uma linha do SABA aparece impressa na Seção 12.

**O que o gerador escreve.** Uma classe Java de constantes para o Android, um header C de macros e uma lista de jogos em X-macro para o código nativo, e a fatia do app na allowlist de saves. Os três saem da mesma linha no momento da configuração, então não podem divergir.

**O que ele recusa.** Nenhum app selecionado, um app desconhecido, mais de 15 jogos, um id de jogo que não tenha seis letras maiúsculas ou dígitos, vagas que não formem um intervalo contínuo de 2 a 4, uma flag de pré-carregamento que discorde da lista de pré-carregamento do renderizador, e hashes de ROM ou de cartão ausentes. Uma linha provisória só pode gerar uma build DEV.

*Seção 04 · Convivência*

## Instalação lado a lado

Um jogador pode ter todos os apps instalados ao mesmo tempo, então dois apps nunca podem compartilhar uma instalação, uma pasta de configurações ou um save. A regra é simples: **todo lugar em que um app escreve recebe o nome definido pela sua linha**.

**Android.** O código-fonte Java mantém um único pacote para todos os apps. No empacotamento, o manifesto é renomeado para o application id da linha, o rótulo e o ícone são trocados, e o empacotador recusa qualquer outro id. Assim, cada app é uma instalação própria, com dados próprios e caminho de atualização próprio.

**Linux e Windows.** No Linux, os ids de configuração, de projeto, de cache e de desktop, e, no Windows, a pasta de instalação e o mutex de instância única vêm todos da linha. Um gate lê o launcher e o bootstrap compilados e falha se eles ainda contiverem os nomes de pasta do app de 16 jogos ou o caminho da pasta pessoal de uma máquina de build.

**Saves.** O save de cada jogo fica na pasta de dados do seu próprio app, com arquivos extras para o segundo ao quarto consoles conectados. Saves de netplay, saves do Quick Match e estados nunca são gravados no save do próprio jogador.

**Nunca renomeie um app lançado.** Um app manteve de propósito os nomes de pasta e o id Android do primeiro lançamento. Renomeá-los teria deixado órfãos os jogos importados, os pacotes de texturas e os saves do jogador, e quebrado a atualização no lugar. Depois do lançamento, a identidade é para sempre.

*Seção 05 · Apresentação*

## Nomes, ícones e marcas registradas

Um app independente mostra ao jogador o seu próprio nome em todo lugar: título da janela, menus, diálogos de arquivo, cards. Cada linha dá aos seus jogos os títulos próprios do app (os cards do app de Sonic dizem “Speedster Advance 1–3”) e traz um padrão de palavras de marca que a build nunca pode exibir. Um gate de marca varre os arquivos compilados em busca desse padrão. Ele existe porque a primeira candidata a lançamento de um app foi rejeitada por texto de marca esquecido no título da janela, nos menus e no diálogo de arquivo.

A aparência também é dado: um brasão (bússola, movimento ou prisma), uma paleta de 23 cores verificada quanto à completude, e a ordem dos cards e os slots do launcher, que seguem a ordem dos jogos na linha.

*Seção 06 · Online*

## Um netplay diferente por produto

Os apps independentes usam rollback por padrão; o app de 16 jogos usa lockstep (capítulo 8). A escolha é negociada, nunca presumida:

**Negociado no handshake.** Um par que suporta rollback anuncia uma flag de protocolo. Uma sessão de dois jogadores usa rollback quando os dois lados ativam essa flag; uma sala de três ou quatro jogadores recorre ao lockstep se algum par não a tiver. O lockstep só pode ser forçado por uma opção de linha de comando ou por uma configuração exclusiva de desenvolvimento, que uma build de lançamento ignora.

**Estados iniciais gravados, ou nada de sessão.** Um host se recusa a começar sem um estado inicial gravado para cada vaga, e quem entra carrega o estado do host ou se recusa a entrar. Todo dispositivo começa a partida exatamente com os mesmos bytes, e é disso que o rollback depende.

*Seção 07 · Infraestrutura online*

## Todos os apps online numa única infraestrutura

Um app separado não pode precisar de servidores próprios. Todo app fala com o mesmo lobby, a mesma lista de relays e o mesmo serviço de tíquetes de sala de rollback que o app de 16 jogos. Nenhum desses serviços fica sabendo qual app está chamando: o protocolo do lobby não tem nenhum campo de app. Na rede, um jogo é identificado por dois campos fixos, o id do disco ou do cartucho (8 bytes) e o nome da pasta do seu core (32 bytes), impressos na Seção 12. Todo o resto decorre disso.

### Compartilhado, e de cada app

| Peça | Compartilhado por todos os apps | Mantido por cada app |
|---|---|---|
| **Lobby** | Um protocolo, um formato de pacote, um serviço: salas públicas, Quick Match, resultados, torneios | Nada; o app nunca é identificado |
| **Relays** | Um catálogo de servidores gerado, embutido em todo app na mesma ordem | Nada |
| **Salas de rollback** | Um serviço de tíquetes de sala, com protocolo próprio | Nada |
| **Identidade do jogador** | O formato: uma chave de assinatura local, sem contas, uma tag por ordem de chegada e um código de amigo | A própria chave, na pasta de dados do app |
| **Configurações e saves** | Os formatos e as regras da allowlist na nuvem | As configurações, o cofre de saves por id de jogo e a fatia da allowlist para os seus próprios jogos |

**Quem joga com quem.** O lobby agrupa os jogadores por id de jogo, nome do core e versão do protocolo e, nas salas de mais de dois, também por vagas e modo. Dois apps com o mesmo jogo e o mesmo core se encontram num único pool; qualquer outra diferença divide o pool. A região só escolhe o relay mais próximo; ela nunca separa jogadores.

**Mais duas verificações antes de uma partida.** Os hosts trocam as suas identidades diretamente e recusam uma divergência, e o hello de uma sala exige o mesmo id de jogo e a mesma impressão digital de core em todos os lados. O lobby só apresenta os jogadores; ele nunca transporta tráfego do jogo.

**Adicionando um jogo ou um app.** Nenhuma mudança no servidor e nenhum cadastro: um novo id de jogo forma o seu próprio pool na primeira vez que alguém entra na fila com ele. O servidor guarda limites de vagas só para alguns jogos; qualquer outro jogo recebe o padrão. Um grupo comporta 8 quando o cliente de todos os membros dá suporte a isso; caso contrário, 4.

**Amigos entre jogos.** Amigos, presença e grupos abrangem todos os jogos. A presença leva o id do jogo, então um amigo vê o que você está jogando. Um convite de grupo para um jogo que o dispositivo não tem avisa isso: “PARTY GAME … IS NOT ON THIS DEVICE”.

### Ampliando o protocolo sem quebrar ninguém

Toda requisição leva um byte de versão, e esse byte é assinado, então uma requisição feita para uma versão não pode ser reenviada como outra. Um cliente da versão 1 nunca vê uma sala com mais de duas vagas e nunca é agrupado com entradas de fila da versão 2, por isso os jogos de dois jogadores continuaram funcionando sem mudanças quando chegaram as salas de até quatro. Novos tipos de requisição são aditivos: um lobby mais antigo responde a eles com “unknown request kind”, e o cliente mostra “Friends need a newer lobby” em vez de falhar. O catálogo de relays só aceita acréscimos no fim, porque um caractere de cada código de entrada é um índice nele: reordená-lo mandaria códigos antigos para o relay errado.

*Seção 08 · Lançamento*

## Um conjunto de ferramentas, muitos apps

Toda ferramenta de lançamento percorre a lista de apps a compilar (`NIMBUS_GBA_APPS`). As ferramentas escritas para os dois primeiros apps lançaram o terceiro apenas com uma lista diferente.

| Etapa | O que ela faz, o que ela recusa |
|---|---|
| **Raiz de trabalho** | Configura uma raiz de build nova, por app, para Linux, Windows e Android; nunca reconfigura uma raiz existente nem a de um corte congelado |
| **Verificação da raiz de build** | Recusa qualquer pasta de build configurada a partir de outra árvore de código-fonte, e uma toolchain cujas bibliotecas de runtime carreguem caminhos de pasta pessoal |
| **Renderizadores** | Compilados de novo para cada plataforma depois da verificação da raiz e, em seguida, o bootstrap do Windows, que embute o hash do renderizador |
| **Corte DEV** | Todos os bundles para todos os apps selecionados; recusa uma árvore suja e nunca sobrescreve um bundle |
| **Corte candidato** | Exige um sinal verde explícito, árvores limpas, todas as pastas de pacotes de texturas, toolchains limpas e linhas não provisórias; roda os gates; grava um recibo com as revisões do produto e das ferramentas |
| **Gates** | Namespace em todas as plataformas, marca, membros, pacotes de texturas, desempenho local |
| **Verificação de membros** | Lê cada membro de volta a partir dos pacotes finalizados e compara cada um com o seu hash recalculado |
| **Publicação** | Faz upload para um lançamento em rascunho, confere o hash que o próprio site de hospedagem calcula para cada arquivo e então publica; recusa uma tag já publicada; adicionar pacotes de texturas depois nunca substitui um arquivo diferente |

*Seção 09 · Exemplo resolvido*

## Exemplo resolvido: dois apps em uma semana

| Quando | O que aconteceu |
|---|---|
| **29 nov.** | Snapshots rápidos de rollback e o transporte de rollback entram na árvore independente |
| **30 nov.** | Alpha 1.0 do primeiro app independente: rodada 1 rejeitada por texto de marca, rodada 2 publicada com as suas builds, checksums e notas de lançamento; pacotes HD adicionados no mesmo dia |
| **1º dez., manhã** | A tabela de apps: os catálogos do shell e de pacotes selecionados a partir de um único perfil de app, duas novas linhas provisórias, pacotes de texturas associados por manifesto, suporte a brasão e ícone |
| **1º dez., 12:09** | O primeiro jogo Sonic Advance roda a partir da sua nova Library |
| **6 dez.** | As duas novas linhas promovidas a Alpha 1.0 não provisória, version code 100 |
| **7 dez.** | Quatro candidatas num só dia; a quarta entra no ar à noite, e os dois apps são publicados com o mesmo conjunto de ferramentas |
| **8 dez.** | A próxima versão do primeiro app começa no seu próprio branch, e a linha dele entra na tabela |

O segundo e o terceiro apps levaram uma semana da primeira linha ao lançamento, porque só foi preciso escrever dados para eles.

*Seção 10 · Manual de sobrevivência*

## Armadilhas que custaram horas de verdade

- **1. Uma pasta de build de outra árvore** *(Raízes de build)* Uma pasta configurada a partir de outro checkout compila esse checkout em silêncio. A verificação da raiz de build agora a recusa.

- **2. Caminhos de pasta pessoal dentro de binários Windows** *(Toolchain)* Uma toolchain Windows pré-compilada gravou o caminho da pasta pessoal da sua máquina de build em todo launcher e bootstrap. Agora a toolchain é compilada de novo, limpa, e verificada.

- **3. Texto de marca numa candidata** *(Primeiro app, rodada 1)* Palavras de marca esquecidas no título da janela, nos menus e no diálogo de arquivo fizeram uma candidata ser rejeitada. Daí o padrão de marca por linha e o seu gate.

- **4. Renomear deixaria saves órfãos** *(Identidade)* Mudar as pastas ou o id Android de um app lançado faria o jogador perder as suas importações e saves e quebraria as atualizações. A identidade de um app lançado nunca muda.

- **5. Trocar de branch sob uma build em andamento** *(Worktrees)* Um renderizador foi compilado a partir do branch errado porque alguém trocou de branch numa worktree que uma build em segundo plano estava lendo.

- **6. Compilar de novo dentro de um corte congelado** *(Cortes)* Nunca compile de novo nas árvores de um corte, e nunca repita um corte numa pasta de saída que não esteja vazia.

- **7. Uma tabela de saves indexada pela região errada** *(Sonic Advance)* As linhas de save usavam o id europeu em vez do id americano escolhido. Os ids de jogo vêm da admissão do jogo, nunca de nomes de arquivo.

- **8. Um empate que ninguém detectou** *(Sonic Advance 3)* Um Quick Match de dois jogadores que terminava em TIME OVER não informava resultado até duas candidatas depois, quando a regra de desfecho aprendeu a observar o próprio estado de fim da fase.

- **9. Cores antigos com um host novo** *(Próxima versão, DEV 1)* Cores sem mudanças, com um host que fazia a cadência antes de apresentar o quadro, fechavam no primeiro quadro. Apresente no fim, e proteja esse ponto.

- **10. Cada app é um jogador diferente** *(Identidade)* A chave de identidade fica na pasta de dados de cada app, então um jogador tem uma tag e uma lista de amigos por app. Diga isso no app; o protocolo poderia levar uma identidade compartilhada, mas nenhum launcher a usa ainda.

- **11. Um pool dividido por uma build** *(Matchmaking)* Id de jogo, nome do core e versão do protocolo formam juntos o pool. Uma build DEV com outro nome de core entra sozinha na fila, em silêncio, e nunca encontra uma build de lançamento.

- **12. Uma correção, todos os apps** *(Serviços compartilhados)* Um defeito no lobby ou no relay atinge todos os apps ao mesmo tempo. Teste uma mudança de serviço contra o cliente lançado mais antigo de cada app, não só contra o mais novo.

*Seção 11 · Traga os seus próprios produtos*

## O que você pode copiar agora mesmo

**Uma linha por produto.** Nome, id do pacote, pastas, paleta e jogos numa única tabela; todo o resto compartilhado.

**Um gerador no momento da configuração.** Produza as constantes de cada linguagem a partir da mesma linha, e recuse uma build sem linha ou com uma linha ruim.

**Renomeie no empacotamento, não no código-fonte.** Mantenha um único pacote no código-fonte e dê a cada app o seu próprio id quando o pacote for linkado.

**Nenhum campo de app na rede.** No protocolo online, identifique jogos, não apps; qualquer app novo fica online no primeiro dia, sem mudança no servidor.

**Gates que leem os binários.** Procure nos arquivos compilados, e não só no código-fonte, as pastas de outro app, caminhos de pasta pessoal e palavras de marca.

*Seção 12 · Código completo e reutilizável do kit de ferramentas Nimbus*

## Código de referência reutilizável (linha a linha)

Da árvore independente: o hook de build completo, mais quatro trechos marcados com os seus números de linha. Nenhuma linha de código foi alterada. Os caminhos são relativos à árvore de código-fonte.

**Listagem — 1. platform/common/gba_app.cmake — Selecione o app no momento da configuração** (CMake · 24 linhas)

```cmake
# Native projection shared by the Android scene/bootstrap and Windows launcher.
set(NIMBUS_GBA_APP "$ENV{NIMBUS_GBA_APP}" CACHE STRING "Standalone GBA profile (a key of platform/common/gba_apps.json)")
if(NOT NIMBUS_GBA_APP MATCHES "^[a-z0-9]+$")
  message(FATAL_ERROR "Set NIMBUS_GBA_APP to an app of platform/common/gba_apps.json (saba, kirba, triba)")
endif()   # gba_app.py below refuses a key that is not in the table
set(NIMBUS_GBA_PROFILE "${CMAKE_CURRENT_LIST_DIR}/gba_app.py")
set(NIMBUS_TOOL_MIRROR "$ENV{NIMBUS_TOOL_MIRROR}" CACHE PATH "Path to the reviewed tool mirror")
if(NOT NIMBUS_TOOL_MIRROR)
  get_filename_component(NIMBUS_TOOL_MIRROR "${CMAKE_CURRENT_LIST_DIR}/../../third_party" ABSOLUTE)
endif()
set(NIMBUS_STB_INCLUDE "${NIMBUS_TOOL_MIRROR}/third_party/renderer/tracy-6789e7d6f9a65ec98926b602097a33a9676d2606/profiler/src")
set(NIMBUS_GBA_PROFILE_DIR "${CMAKE_CURRENT_BINARY_DIR}/gba-profile")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  "${NIMBUS_GBA_PROFILE}" "${CMAKE_CURRENT_LIST_DIR}/gba_apps.json"
  "${CMAKE_CURRENT_LIST_DIR}/save_allowlist.json")
execute_process(
  COMMAND "${Python3_EXECUTABLE}" -B "${NIMBUS_GBA_PROFILE}" --app "${NIMBUS_GBA_APP}"
    --header "${NIMBUS_GBA_PROFILE_DIR}/gba_app.h"
  COMMAND_ERROR_IS_FATAL ANY)
file(STRINGS "${NIMBUS_GBA_PROFILE_DIR}/gba_app.h" NIMBUS_GBA_PROVISIONAL
  REGEX "^#define NIMBUS_GBA_PROVISIONAL ")
if(NIMBUS_GBA_PROVISIONAL)
  set(NIMBUS_GBA_CARD_MODE --dev)
endif()
```

**Listagem — 2. platform/common/gba_apps.json lines 1–36 — A linha de um app** (JSON · 36 linhas)

```json
{
  "saba": {
    "name": "SABA",
    "title": "SABA by TNRP",
    "version": "SABA Alpha 1.0",
    "android_version_code": 100,
    "android_package": "org.nimbusrecomp.saba",
    "config": "nimbus-saba",
    "project": "NimbusProjectSaba",
    "linux_id": "saba",
    "linux_icon_png": "platform/linux/saba.png",
    "windows_dir": "NimbusSaba",
    "windows_icon": "platform/windows/saba.ico",
    "android_icon": "platform/android/app/saba-icon.png",
    "card_manifest_sha256": "4001bb7e2747cdc8f1000a43d681fdc4edbeb648404d0b4ad384fc4d5bbf373f",
    "crest": "motion",
    "hero_scrim": [9, 17, 33],
    "palette": {
      "BG0": [9, 17, 33], "BG1": [14, 31, 51], "SURF": [18, 34, 56],
      "SURF2": [25, 48, 76], "LINE": [56, 96, 124], "TEXT": [240, 247, 255],
      "TEXT2": [175, 204, 228], "TEXT3": [125, 159, 187], "KI": [86, 225, 248],
      "KI2": [149, 242, 251], "CYAN": [86, 225, 248], "GREEN": [110, 230, 167],
      "RED": [247, 112, 114], "PURPLE": [174, 155, 242], "GOLD": [255, 198, 96],
      "BG_LOW": [14, 29, 60], "GLOW": [255, 177, 73], "STAR": [212, 244, 255],
      "DEEP0": [5, 12, 25], "DEEP1": [5, 10, 20], "DEEP2": [11, 21, 41],
      "DEEP3": [3, 8, 16], "ICONBG": [25, 54, 80]
    },
    "gba_top": [18, 49, 77], "gba_frame": [86, 225, 248], "gba_glow": [86, 225, 248],
    "scan_folders": ["saba", "asoe", "a2ne", "b3se"],
    "forbidden_brand_pattern": "sonic|(?<![a-z])sega(?![a-z])|nintendo|game[\\s_-]*boy|chao",
    "games": [
      {"id": "ASOE78", "preload_only": true, "title": "Speedster Advance 1", "short": "Speedster 1", "region": "USA", "subtitle": "32-BIT HANDHELD  USA", "android_subtitle": "1-4 PLAYERS VERSUS", "stars": 1, "multiplayer": "VERSUS", "map_colour": [86, 225, 248], "local_seats": [2, 3, 4], "online_seats": [2, 3, 4], "solo_party": false, "own_local_saves": false, "pack_priority": 3, "pack_names": ["asoe78", "speedster-advance-1", "speedster advance 1", "speedster1"], "linux_core_display": null, "windows_core_display": null, "rom_sha256": "afc29e3325baf68a1822e88b25fcb59c8bdc29b8cdc48fa21c56defbd60ca020", "card": "ASOE78.jpg", "card_sha256": "fab45052493ceff9e0b87ff0ecfcd42fa7a83387447af7de5a496d9d63b3979d"},
      {"id": "A2NE78", "preload_only": true, "title": "Speedster Advance 2", "short": "Speedster 2", "region": "USA", "subtitle": "32-BIT HANDHELD  USA", "android_subtitle": "1-4 PLAYERS VERSUS", "stars": 2, "multiplayer": "VERSUS", "map_colour": [255, 198, 96], "local_seats": [2, 3, 4], "online_seats": [2, 3, 4], "solo_party": false, "own_local_saves": false, "pack_priority": 2, "pack_names": ["a2ne78", "speedster-advance-2", "speedster advance 2", "speedster2"], "linux_core_display": null, "windows_core_display": null, "rom_sha256": "f2b7a3329401a02706d87560f61da3e6da2ca42f2b9ae98a86d78e0529cb7260", "card": "A2NE78.jpg", "card_sha256": "6c8b4f0435c26f605662aa88783ebf2b9b64664a74c2b9cee64f5a982619452b"},
      {"id": "B3SE78", "preload_only": true, "title": "Speedster Advance 3", "short": "Speedster 3", "region": "USA", "subtitle": "32-BIT HANDHELD  USA", "android_subtitle": "1-4 PLAYERS VERSUS", "stars": 3, "multiplayer": "VERSUS", "map_colour": [174, 155, 242], "local_seats": [2, 3, 4], "online_seats": [2, 3, 4], "solo_party": false, "own_local_saves": false, "pack_priority": 1, "pack_names": ["b3se78", "speedster-advance-3", "speedster advance 3", "speedster3"], "linux_core_display": null, "windows_core_display": null, "rom_sha256": "f937fa93b97b14b9fb9fce98844c534f936222d21d1fdb5f1af42292bad32c85", "card": "B3SE78.jpg", "card_sha256": "96027c3f70a3605ef6bb023af1103e61843b093b0b754bbc96bc1e44b2f8fe9f"}
    ]
  },
```

**Listagem — 3. platform/common/gba_app.py lines 23–81 — Carregando e verificando uma linha** (Python 3 · 59 linhas)

```python
def load_app(key=None, *, dev=False):
    key = key if key is not None else os.environ.get("NIMBUS_GBA_APP")
    rows = json.loads(TABLE.read_text(encoding="utf-8"))
    if not key:
        raise ValueError(f"Select a GBA app with --app or NIMBUS_GBA_APP: {', '.join(rows)}")
    if key not in rows:
        raise ValueError(f"Unknown GBA app {key!r}; choose {', '.join(rows)}")
    app = dict(rows[key], key=key)
    selected_game = os.environ.get("NIMBUS_GBA_DEV_GAME")
    if (selected_game or app.get("provisional")) and not dev:
        raise ValueError(f"{key}: provisional profile cannot produce or pass a release; use an explicit DEV build")
    if selected_game:
        if not app.get("provisional"):
            raise ValueError(f"{key}: a DEV game subset requires a provisional app")
        app["games"] = [g for g in app["games"] if g["id"] == selected_game]
    games = app["games"]
    ids = [g["id"] for g in games]
    if not 0 < len(ids) <= 15 or len(set(ids)) != len(ids):
        raise ValueError(f"{key}: invalid or repeated game IDs")
    for g in games:
        if app.get("provisional"):
            g.setdefault("subtitle", "32-BIT HANDHELD  " + g["region"])
            g.setdefault("android_subtitle", "SINGLE PLAYER")
            g.setdefault("multiplayer", "VERSUS")
            g.setdefault("solo_party", False)
            g.setdefault("own_local_saves", False)
            g.setdefault("pack_priority", 0)
            g.setdefault("pack_names", [])
            g.setdefault("linux_core_display", None)
            g.setdefault("windows_core_display", None)
        if not re.fullmatch(r"[A-Z0-9]{6}", g["id"]):
            raise ValueError(f"{key}: invalid cartridge ID {g['id']!r}")
        for field in ("online_seats", "local_seats"):
            seats = g[field]
            if seats != list(range(2, max(seats, default=1) + 1)) or len(seats) > 3:
                raise ValueError(f"{g['id']}: {field} must be a contiguous range from 2 through at most 4")
        if type(g.setdefault("preload_only", False)) is not bool:
            raise ValueError(f"{g['id']}: preload_only must be true or false")
        if g["preload_only"] != (g["id"] in preload_only_games()):
            raise ValueError(f"{g['id']}: preload_only in gba_apps.json differs from kPreloadOnlyGames in pack_preload_only.hpp")
        if g["own_local_saves"] and not g["local_seats"]:
            raise ValueError(f"{g['id']}: local save policy without local play")
        if "card" in g and not re.fullmatch(r'[^/"\\\r\n]+\.jpg', g["card"]):
            raise ValueError(f"{g['id']}: invalid card filename")
        for field in ("card_sha256", "rom_sha256"):
            if field == "card_sha256" and app.get("provisional") and "card" not in g:
                continue
            if not re.fullmatch(r"[0-9a-f]{64}", g.get(field, "")):
                raise ValueError(f"{g['id']}: missing or invalid {field}")
    if set(app["palette"]) != set(PALETTE_KEYS):
        raise ValueError(f"{key}: incomplete launcher palette")
    colours = list(app["palette"].values()) + [app[k] for k in ("hero_scrim", "gba_top", "gba_frame", "gba_glow")]
    if any(len(c) != 3 or any(type(v) is not int or not 0 <= v <= 255 for v in c) for c in colours):
        raise ValueError(f"{key}: invalid RGB triplet")
    if not re.fullmatch(r"[a-z0-9-]+", app["linux_id"]) or not re.fullmatch(r"[a-z0-9-]+", app["config"]):
        raise ValueError(f"{key}: invalid Linux namespace")
    app.setdefault("linux_bundle", f"{app['name']}-Template-DEV-Linux.run")
    app.setdefault("android_bundle", f"{app['name']}-Template-DEV.apk")
    return app
```

**Listagem — 4. lobby/lobby_proto.h lines 33–42 — Como um jogo é identificado na rede** (C · 10 linhas)

```c
#define LP_MAC_WINDOW_MIN 2
#define LP_PID 8
#define LP_PUB 32
#define LP_SIG 64
#define LP_NAME 16                    /* display name, NUL padded */
#define LP_GAME 8                     /* disc id, NUL padded */
#define LP_CORE 32                    /* core folder name, NUL padded */
#define LP_CODE 24                    /* join code text "XXXXX-XXXXX-XXXXX-XXXXX" + NUL */
#define LP_NOTE 32
#define LP_TNAME 24
```

**Listagem — 5. lobby/lobby_proto.h lines 106–119 — Salas de até quatro ao lado da versão 1** (C · 14 linhas)

```c
#define LP2_SEATS_MAX 4
enum { LR_1V1 = 0, LR_2V2 = 1, LR_FFA = 2 };                          /* room / queue mode */
enum { LK_UNKNOWN = 0, LK_WINNERS = 1, LK_TEAM = 2, LK_DRAW = 3 };     /* v2 outcome kind; winner_mask = bit per seat (0 = host) */
#define LP2_ADVERTISE 102            /* v1 100 | seats u8 | mode u8 */
#define LP2_QUEUE 45                 /* v1 43 | want_seats u8 (2 or 4) | mode u8 */
#define LP2_LIST_ENTRY (LP_LIST_ENTRY + 2)   /* 76: v1 entry (byte 71 = full) | seats u8 | filled u8 */
#define LP2_JOIN_REPLY 50            /* v1 48 | my seat u8 | seats u8 */
#define LP2_QUEUE_REPLY 38           /* v1 34 | want u8 | have u8 | my seat u8 | n u8 */
#define LP2_RESULT 22                /* match u32 | kind u8 | winner_mask u8 | field u64 | hash u64 */
#define LP2_CONFIRM 6                /* match u32 | kind u8 | winner_mask u8 */
#define LP2_MATCH_SEAT (LP_PID + LP_NAME + 1 + 1 + 1 + 1)              /* pid | name | reported | kind | mask | confirm(1 = yes) : 28 */
#define LP2_MATCH_REPLY (1 + 1 + 1 + 1 + LP_CODE + 1 + 1 + 4 + 4 + LP2_SEATS_MAX * LP2_MATCH_SEAT)   /* 149 */
#define LP2_HELLO_REPLY 19           /* v1 15 | rooms u16 (adverts with > 2 seats) | queued_v2 u16 */
static inline int lp_ver_ok(int v) { return v == LP_VERSION || v == LP_VERSION_V2; }
```
