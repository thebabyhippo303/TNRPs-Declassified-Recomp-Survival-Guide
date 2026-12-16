# TNRP's Declassified Recomp Survival Guide

*The Nimbus Recompilation Project · Première édition, décembre 2026*

Un manuel gratuit sur la recompilation statique, écrit à partir du code et des archives du Nimbus Recompilation Project. Ceci est l'édition Markdown pour les lecteurs IA et les outils de texte. Le lecteur à pages tournantes se trouve à l'adresse https://nimbusrecomp.org/textbook/fr/ et le PDF à l'adresse https://nimbusrecomp.org/textbook/fr/TNRP-Declassified-Recomp-Survival-Guide-fr.pdf.

## Sommaire

- Partie I · Fondements
  - Chapitre 1: Pourquoi la recompilation statique : ce que peut devenir un jeu natif
  - Chapitre 2: Laisser la boîte derrière soi : pourquoi un émulateur recompilé est lent
- Partie II · Mettre un jeu en route
  - Chapitre 3: Du disque au premier combat jouable
  - Chapitre 4: Accélérer un cœur lifté
  - Chapitre 5: Zéro saccade due aux shaders
- Partie III · Image et son
  - Chapitre 6: Créer des packs de textures HD
  - Chapitre 7: Son et cinématiques
- Partie IV · Publier
  - Chapitre 8: Mettre un jeu recompilé en ligne
  - Chapitre 9: Publier sans casser les jeux plus anciens
  - Chapitre 10: D'une application à trois

---

> **Avertissement**
>
> TNRP's Declassified Recomp Survival Guide. Première édition, décembre 2026. © 2026 The Nimbus Recompilation Project.
>
> Les titres de jeux cités dans ce livre sont des marques de leurs propriétaires respectifs. Ce livre et le projet ne sont ni affiliés à ces propriétaires ni approuvés par eux. Aucune donnée de jeu n'est incluse ni distribuée.
>
> Les listings de code sont des extraits des arborescences de sources du projet, reproduits sans modification avec leurs chemins de fichiers et leurs numéros de ligne. Les mesures proviennent des journaux de travail et des relevés de publication du projet, et chacune est donnée avec ce qui a été mesuré et où.

---

*Préface*

## À propos de ce livre

Ce livre rassemble ce que le Nimbus Recompilation Project a appris en transformant des jeux de console en programmes natifs. Les jeux viennent de quatre consoles, GameCube, Game Boy Advance, PSP et PlayStation 2, et ils tournent tous sur un seul moteur partagé : un moteur de rendu, un hôte par console et un lanceur. Le code propre à chaque jeu est lifté à l'avance en code natif et émet des commandes typées directement vers ce moteur de rendu. Rien n'est émulé.

Chaque chapitre a été écrit à partir du code et des archives du projet. Quand un chapitre donne un chiffre, celui-ci a été mesuré sur l'un des jeux du projet, et le chapitre précise ce qui a été mesuré et sur quoi. Quand il reproduit du code, ce code n'est pas modifié, et son fichier et ses numéros de ligne sont indiqués.

### Organisation du livre

**Partie I · Fondements.** Pourquoi recompiler, et la règle unique qui décide si le résultat est rapide : laisser derrière soi le matériel de la console.

**Partie II · Mettre un jeu en route.** D'un disque ou d'une ROM à un cœur qui joue un combat, puis à un cœur rapide et à un moteur de rendu sans aucune saccade due aux shaders.

**Partie III · Image et son.** Des packs de textures HD construits à partir d'un inventaire statique du jeu, et le son et les cinématiques qui l'entourent.

**Partie IV · Publier.** Le jeu en ligne entre plateformes, des publications qui ne cassent jamais les jeux déjà publiés, et un seul moteur publié sous forme de plusieurs applications.

### Construction de chaque chapitre

Chaque chapitre suit le même squelette, pour que le lecteur trouve le même type de contenu au même endroit : un plan du chapitre et un schéma, les sections qui enseignent la méthode, **Pièges qui ont coûté de vraies heures** (les erreurs qui ont coûté du temps au projet, avec l'endroit où chacune s'est produite), **Ce que vous pouvez copier tout de suite** (les idées à reprendre dans votre propre projet), et du code de référence reproduit ligne par ligne.

### Conventions

Des pastilles indiquent la console dont traite un passage : [GC] [GBA] [PSP] [PS2]. « The Nimbus Lifter » est le lifter du projet pour les quatre consoles. Les chemins sont relatifs à l'arborescence des sources. Les fréquences d'images sont non plafonnées, sauf mention contraire dans le passage.

---

*TNRP's Declassified Recomp Survival Guide*

# Partie I · Fondements

Pourquoi recompiler, et la règle unique qui décide si un portage est rapide : rien d'émulé.

---

<!-- Chapitre 1: Pourquoi la recompilation statique : ce que peut devenir un jeu natif -->

*Chapitre 1 · Fondements*

# Pourquoi la recompilation statique : ce que peut devenir un jeu natif

Le premier cœur statique de ce projet tournait à 57 fps, alors que l'émulateur dont il était issu tournait à 267. Quiconque voit ce chiffre se demande : pourquoi faire tout cela ? Ce chapitre répond à partir des archives du projet. Un jeu devenu du code natif sur un moteur partagé tourne sur trois plateformes à partir d'une seule arborescence, se joue en ligne entre toutes ces plateformes, gagne des modes multijoueurs qu'il n'a jamais eus, accepte des mods parce que son code est à vous, reçoit des packs de textures construits à partir du jeu lui-même et, une fois la boîte disparue, dépasse l'émulateur derrière lequel il avait commencé. Le chapitre 2 explique comment y parvenir ; celui-ci explique pourquoi le voyage en vaut la peine.

72 builds · Jeu multiplateforme en ligne · Multijoueur ajouté · Mods et packs · D'après les archives du projet · Code de référence réutilisable fourni

*Section 01 · Principes d'ingénierie fondamentaux*

## La question : 57 contre 267

Le jour de sa première mesure, un cœur GameCube entièrement lifté affichait 57 fps dans une scène où l'émulateur standard en affichait 267 sur le même ordinateur portable. Le chapitre 2 explique pourquoi : ses graphismes passaient encore par le chemin d'un émulateur. Mais ce chiffre pose une question légitime à quiconque commence un portage. Un émulateur fait déjà tourner le jeu. Pourquoi le reconstruire en code natif ?

Parce qu'un émulateur ne peut être que la console. Un jeu natif sur un moteur partagé peut être plus que la console ne l'a jamais été. La suite de ce chapitre en dresse la liste, chaque élément étant tiré des archives du projet :

*Figure 1 — Ce que gagne un jeu quand il devient du code natif sur un moteur partagé.*

> Libellés du schéma: UN MOTEUR NATIF · CE QUE GAGNE CHAQUE JEU · PORTÉE · Linux, Windows, · Android, un seul arbre ; · un moteur de rendu · pour quatre consoles · EN LIGNE · Toutes plateformes · en un match ; salons, · Quick Match, amis · NOUVEAUX MODES · 2 joueurs en local, · jeux à deux consoles · sur un écran, vues · plein écran en ligne · MODS · Caméras, règles HUD, · effets d'énergie, encre · cel, vrai 60, 16:9 · PACKS · Énumérés depuis le · jeu, cinq paliers, · formats GPU, liés · dans le lanceur · Aucun de ces gains n'exige que la console existe à l'exécution. Tous exigent que le code du jeu soit à vous.

*Section 02 · Portée*

## Portée : 24 jeux, 3 plateformes, 72 builds

Un portage est du code natif : il se compile donc pour toutes les cibles du moteur. Une seule arborescence produit des paquets Linux x86-64, Windows x64 et Android arm64 pour chaque jeu. L'application multijeu propose 16 jeux sur quatre consoles ; trois applications autonomes proposent les autres. En comptant comme deux jeux la cartouche qui en contient deux, cela fait 24 jeux sur trois plateformes : 72 builds de jeux issus d'un seul moteur.

| Console | Jeux de l'application multijeu |
|---|---|
| [GameCube] | Budokai, Budokai 2, Sagas |
| [GBA] | Supersonic Warriors, Taiketsu |
| [PSP] | Tenkaichi Tag Team, Shin Budokai, Shin Budokai – Another Road, Ridge Racer 2, Gundam vs. Gundam NEXT PLUS, Bleach: Heat the Soul 7 |
| [PS2] | Infinite World, Super Dragon Ball Z, Budokai Tenkaichi 3, Ultimate Ninja 5, Yu Yu Hakusho Forever |
| [Autonomes] | Trois applications GBA : A Link to the Past with Four Swords et The Minish Cap ; trois jeux Sonic Advance ; deux jeux Kirby |

**Un seul moteur de rendu, à l'octet près.** La vérification de publication de la dernière candidate a trouvé le moteur de rendu partagé identique à l'octet près dans les 22 copies empaquetées sur les trois plateformes. Quatre consoles très différentes dessinent à travers un seul binaire.

**Chaque ligne sur chaque plateforme.** Le relevé de publication de l'application multijeu compte 48 lignes sur 48 : 16 jeux multipliés par le paquet Linux, le paquet Android et le paquet Windows. Un jeu n'est pas publié sur une plateforme et « à venir » sur une autre.

*Section 03 · En ligne*

## Toutes les plateformes jouent ensemble

Chaque jeu de l'application multijeu a un relevé de jeu multiplateforme, et toutes les plateformes jouent ensemble en ligne. Un téléphone, une console portable, un ordinateur portable Linux et un PC de bureau Windows peuvent participer au même match, car chacun exécute le même cœur natif et la couche netplay compare l'état propre du jeu.

| Partie relevée | Résultat |
|---|---|
| **Yu Yu Hakusho, deux consoles portables Android** | 14,538 trames sur le LAN et 8,605 via le relais, 0 désynchronisation |
| **Yu Yu Hakusho, un PC de bureau Windows contre un PC Linux** | 11,342 trames, 0 désynchronisation |
| **Yu Yu Hakusho, une désynchronisation entre ordinateur portable et console portable** | Détectée à la trame 11,280, resynchronisée en 1.2 seconde, match joué jusqu'au K.O. |
| **Four Swords, quatre joueurs sur quatre machines** | Deux Linux, deux Windows ; chaque appareil exécute les quatre consoles : 3,070+ trames, 0 désynchronisation, 59.6 fps |

L'application multijeu utilise le lockstep ; les applications autonomes utilisent le rollback (chapitre 8). Les deux ne fonctionnent que parce que chaque appareil exécute le même code natif jusqu'au même état.

*Section 04 · Nouveaux modes*

## Le multijoueur que les jeux n'ont jamais eu

Un émulateur reproduit la console, donc il en reproduit les limites : un jeu à câble link exige deux consoles, un jeu ad hoc exige deux consoles portables, et un jeu en écran partagé reste partagé. Un portage natif peut changer cela, car l'hôte, le moteur de rendu et le lanceur sont à vous.

| Jeu | L'original | Ce qu'ajoute le portage |
|---|---|---|
| **Tous les jeux dotés d'un mode deux joueurs** | Deux manettes sur une console, quand la console en avait | LOCAL 2 PLAYERS fonctionne dans tous les jeux ; les cinq jeux PS2 lisent la deuxième manette (avant, un seul le faisait) |
| **Jeux GBA à câble link** | Deux GBA et un câble | Les deux consoles dans une seule fenêtre, côte à côte ; en ligne, chaque joueur voit et entend sa propre GBA |
| **Jeux PSP ad hoc** | Deux consoles portables dans la même pièce | Deux consoles côte à côte sur un même bureau ; en ligne, une console par appareil dans le mode réseau propre au jeu |
| **Four Swords** | 2–4 GBA reliées, multijoueur uniquement | 2–4 joueurs sur un seul écran partagé en 2×2 à 59.7 fps ; quatre joueurs en ligne entre plateformes |
| **Budokai Tenkaichi 3** | Versus uniquement en écran partagé sur une seule télévision | En ligne, chaque appareil affiche son propre combattant en plein écran |
| **Ridge Racer 2** | Wireless Battle ad hoc pour 2–8 consoles portables | Salons privés en ligne qui s'ouvrent sur le menu Wireless Battle du jeu lui-même, plus 2 joueurs en local |

> **Comment fonctionne la vue plein écran sans modifier le jeu**
>
> Le lifter place des hooks sur trois fonctions du jeu lui-même : celle qui choisit le joueur que la caméra privilégie, celle qui décide si un personnage est dessiné, et celle qui dessine le voile aveuglant. Quand le jeu ne donne la priorité à aucun des deux camps, le hook répond avec le joueur de cet appareil. La simulation n'est pas touchée et les changements de plan gardent la réponse du jeu. Comme les images diffèrent désormais par conception, la vérification de désynchronisation calcule le hash de l'état du combat au lieu de la mémoire de dessin, et un hôte refuse un cœur dépourvu de ces hooks.

*Section 05 · Mods*

## Des mods, parce que le code est à vous

Dans un portage natif, les fonctions du jeu ont des noms et des adresses dans votre arborescence, et ses images passent par votre moteur de rendu. Un mod devient une ligne de table, un hook ou une option de shader, construit une seule fois et proposé jeu par jeu.

**Ridge Racer 2 : une caméra de poursuite.** L'hôte inverse une seule fois le mot de préférence de caméra du jeu, juste après l'écriture faite par le jeu au démarrage : la course s'ouvre donc à la troisième personne et le bouton du joueur permet toujours de basculer. Un réglage de poursuite de 1, 2 ou 3 met à l'échelle la distance de poursuite que le jeu charge à chaque course et ajuste son inclinaison et son balancement. Après un changement en direct, l'enregistrement du joueur et l'objet de poursuite étaient identiques à l'octet près à ceux d'une course chargée avec ce réglage.

**Ridge Racer 2 : des règles de HUD dans le moteur de rendu.** Une table propre au jeu désigne les textures du HUD de course par adresse et par hash de texels. À chaque image, le moteur de rendu garde, masque ou déplace chaque groupe ; le jeu lui-même n'est jamais touché. Un rendu amélioré ajoute du bloom, un étalonnage des couleurs et un flou de vitesse qui démarre à 120 km/h réels.

**Jeux de combat PSP : effets d'énergie.** Le traitement de l'énergie propre à un jeu de combat (centre brûlant, bandes de couleur, bord lumineux) est appliqué à chaque draw additif, et proposé sur chaque jeu de combat PSP de l'application.

**GameCube : effets anime et encre cel.** Les draws d'effets sont marqués dans le moteur de rendu et dessinés comme un bord net autour d'un centre presque blanc dans leur propre teinte, avec en option des lignes de vitesse, des accents d'impact, un éclairage d'énergie et des effets sur le décor. Sagas, le seul jeu GameCube sans cel shading, reçoit un encrage des personnages à la copie d'affichage. Les deux jeux qui l'avaient déjà gardent le leur.

**Jeux de combat GBA : un niveau cel.** Les deux jeux de combat GBA reçoivent un niveau cel de 0 à 11, 3 par défaut, choisi dans le shader de composition par le nombre de bandes de couleur sur les sprites (listing 1).

**Vrai 60, écran large, HUD net.** Sagas exécute sa boucle de jeu une fois toutes les quelques images vidéo, selon un octet de sa mémoire ; l'hôte maintient cet octet à 1, et le jeu simule et dessine 60 fois par seconde à la même vitesse de jeu. Les jeux GameCube s'affichent en 16:9 quand ils dessinent en écran large. Les HUD de douze jeux sont dessinés à la résolution interne, ce que vérifie un contrôle.

*Section 06 · Packs de textures*

## Des packs de textures construits à partir du jeu

Sous un émulateur, un pack de remplacement est généralement construit à partir de ce que quelqu'un a extrait en jouant. Un portage natif peut faire mieux, car les décodeurs du jeu lui-même sont dans votre arborescence : énumérez chaque texture de façon statique, puis agrandissez. La règle actuelle : énumérer et lifter d'abord chaque graphisme du disque ou de la ROM, capturer l'alpha avant tout agrandissement, puis construire les masters 4x et les packs. Une partie jouée n'est jamais l'inventaire, et une couverture inférieure à 96.5% de l'inventaire statique complet échoue.

### Exemple détaillé : Ridge Racer 2

| Étape | Résultat |
|---|---|
| **Décodage statique** | Le fichier de données du jeu, décodé avec la routine de compression du jeu lui-même : 5,445 clés, plus 7,130 habillages de voiture déclinés, soit 12,265 clés en tout |
| **Clés demandées par le moteur de rendu** | Les fonctions de clé et de décodage du moteur de rendu lui-même reproduisent les 5,445 ; un journal de clés issu d'une vraie course en a résolu 334 sur 334 |
| **Face à un dump fait en jouant** | 540 textures extraites en jouant : 341 exactes, 125 recadrages, 73 palettes d'exécution, 1 palette, et 0 trouvée uniquement dans le dump |
| **Alpha** | Conservé image par image à partir des données du jeu ; 4,856 clés entièrement opaques |

**Cinq packs, formats GPU.** PC 2x, 3x et 4x en BC7 ; un pack Android 2x-lite ; un pack Android complet en ASTC. Chacun est en DDS avec des chaînes de mips précalculées ; une charge utile PNG ou WebP échoue au contrôle. Les consoles portables ne reçoivent que le pack 2x-lite.

**Préchargement du pack entier, là où c'est la règle.** Les trois jeux les plus récents (Ultimate Ninja 5, Gundam vs. Gundam, Bleach) chargent tout le pack compressé avant de jouer. Sur Gundam vs. Gundam : une charge utile de 624.6 MiB, un pic de mémoire GPU de 1.31 GiB contre 9.76 GiB sans compression, et zéro lecture ni envoi HD pendant le jeu.

**Chargement choisi jeu par jeu.** Comme le chargeur est à vous, chaque jeu reçoit le chargement qui lui convient : un palier entier préchargé avec un repli à la demande au-delà du budget, un envoi asynchrone sous un budget d'octets par image, ou une création juste avant la première utilisation.

**Lié dans le lanceur, réparti sur le disque.** Un pack ne se charge que s'il est lié dans le lanceur ; l'amorce efface toute surcharge par variable d'environnement. Les fichiers sont répartis dans 256 dossiers, jamais plus de 1,000 par dossier : sur le stockage d'une console portable, écrire 12,000 fichiers dans un seul dossier a pris 23.7 s, et les mêmes fichiers à 250 par dossier 0.78 s.

*Section 07 · Vitesse*

## Plus rapide qu'au point de départ

La réponse à « 57 contre 267 » est la fin de la même histoire. Une fois la boîte disparue (chapitre 2), le cœur GameCube final faisait tourner la même scène sur le même ordinateur portable à 301–317 fps en 1x et à 172 en 5x, contre 297–305 et 135–136 pour l'émulateur standard. Lors de la course mesurée pour la publication précédente : 297.0 contre 263.8 en 1x et 165.7 contre 86.8 en 5x, soit presque deux fois plus rapide.

| Comparaison | Nous | Eux |
|---|---|---|
| **GameCube, cœur final contre émulateur standard, 1x / 5x** | 301–317 / 172 fps | 297–305 / 135–136 fps |
| **Jeu de combat PS2 contre un portage natif public, PC de bureau, 2x** | 215.2 fps en médiane | 144.3 fps en médiane |
| **La même chose, sur une console portable Android, 2x, plafonné à 30** | 29.97 fps | 27.6–28.8 fps (16.4–17.2 en 3x) |

En 4x sur le PC de bureau, les deux portages étaient limités par le GPU et ont fini à égalité (74.4 contre 73.4). Les archives ne contiennent aucune comparaison mesurée face à un émulateur sur Android, et ce chapitre n'en revendique aucune.

*Section 08 · Le prix*

## Ce que cela demande

Rien de tout cela n'est gratuit. Voici ce qu'un projet doit prévoir :

**Travail par jeu.** Chaque jeu demande son lifting, ses réglages d'hôte, ses états de départ, un inventaire de textures, des lignes de shader récoltées et ses contrôles. Le moteur est partagé ; la connaissance de chaque jeu ne l'est pas.

**Chaque jeu paie pour le suivant.** Une méthode éprouvée sur un jeu est le point de départ du suivant : la précompilation des shaders au démarrage, les états de départ, les inventaires statiques de textures et le rollback ont tous commencé sur un jeu avant de devenir des outils pour chaque jeu suivant.

**Des preuves sur de vrais appareils.** Chaque affirmation de ce chapitre vient d'une exécution sur du vrai matériel, dans la vraie application : matchs multiplateformes, fréquences d'images sur console portable, chargements de packs. Ces tests font partie du coût de chaque publication.

**Partir juste, ou repartir de zéro.** Les cœurs optimisés avant d'avoir reçu leurs hooks en ligne ont dû être jetés, avec la candidate construite dessus (chapitre 2). Fixez dès le début de son portage ce dont un jeu a besoin de son cœur.

*Section 09 · Manuel de survie*

## Pièges qui ont coûté de vraies heures

- **1. Juger la méthode sur le premier jour** *(GameCube, premier cœur)* 57 contre 267 ressemblait à une méthode ratée. C'était un portage inachevé, encore pris dans le chemin graphique d'un émulateur. Jugez sur le résultat publié.

- **2. De l'interpolation appelée « 60 fps »** *(Jeu de combat PS2)* Des images intermédiaires ont été proposées là où un vrai 60 était demandé. Ce n'est pas la même fonctionnalité ; dites laquelle vous avez construite.

- **3. Des hooks qui mentent au jeu** *(Plein écran en ligne)* Les premières tentatives faisaient croire au jeu qu'il n'était pas en écran partagé, et se désynchronisaient dès la première seconde. Changez ce qui est dessiné, jamais ce qui est simulé.

- **4. Un pack issu d'une partie jouée** *(Packs de textures)* Un dump ne contient que ce qui a été joué. Énumérez de façon statique, et mesurez la couverture par rapport à l'inventaire complet.

- **5. Un seul dossier pour tous les fichiers** *(Stockage Android)* La création de fichiers dans un dossier encombré ralentissait de façon linéaire sur une console portable. Répartissez les packs dans de petits dossiers.

*Section 10 · Apportez votre propre jeu*

## Ce que vous pouvez copier tout de suite

**Compilez toutes les plateformes depuis une seule arborescence.** Du code natif et un seul moteur de rendu donnent toutes les plateformes à chaque jeu ; vérifiez que le moteur de rendu est identique à l'octet près d'un paquet à l'autre.

**Ajoutez les modes dans l'hôte, pas dans le jeu.** Les consoles côte à côte, les vues par appareil et les salons en ligne vivent dans l'hôte et le lanceur ; la simulation du jeu reste telle qu'elle était.

**Des mods sous forme de lignes et de hooks.** Un mot de caméra inversé une fois, une table de HUD, une étiquette d'effet : des données par jeu sur du code partagé.

**Des packs issus d'un inventaire statique.** Décodez avec les routines du jeu lui-même, vérifiez par rapport aux clés du moteur de rendu, puis agrandissez et compressez dans des formats GPU.

*Section 11 · Code complet et réutilisable de la boîte à outils Nimbus*

## Code de référence réutilisable (ligne par ligne)

Deux extraits de la copie du moteur de rendu partagé présente dans l'arborescence autonome, repérés par leurs numéros de ligne. Aucune ligne de code n'a été modifiée. Les chemins sont relatifs à l'arborescence des sources.

**Listing — 1. renderer/base/native/sagas/game_visuals.hpp lines 29–40 — Un niveau cel pour des jeux qui n'en ont jamais eu** (C++ · 12 lignes)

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

**Listing — 2. renderer/base/native/sagas/settings_menu.hpp lines 486–497 — Effets proposés jeu par jeu** (C++ · 12 lignes)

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

<!-- Chapitre 2: Laisser la boîte derrière soi : pourquoi un émulateur recompilé est lent -->

*Chapitre 2 · Architecture*

# Laisser la boîte derrière soi : pourquoi un émulateur recompilé est lent

Beaucoup de projets de recompilation liftent le CPU, puis emportent le reste de la console avec lui : un décodeur pour ses commandes graphiques, une copie de sa mémoire vidéo, un rastériseur logiciel, des shaders interpréteurs et un repli pour chaque échec. Le résultat est un émulateur dans une nouvelle boîte. Il tourne comme un émulateur, voire plus mal, car le coût n'a jamais été dans le CPU. Ce chapitre montre où passe le temps d'image quand la boîte est emportée, mesures prises sur nos propres jeux, et comment la voie directe et native le récupère. Un cœur lifté est le début d'un portage, pas le portage.

Rien d'émulé · Commandes typées directes · Un seul moteur de rendu partagé · Aucun chemin de repli · Mesuré sur des jeux publiés · Code de référence réutilisable inclus

*Section 01 · Principes d'ingénierie fondamentaux*

## La boîte : ce qui est emporté

Avec la recompilation statique, le code machine d'un jeu est recompilé en code natif à l'avance. Cela supprime l'interpréteur du CPU, et c'est là que la plupart des projets cessent de réfléchir. Le jeu parle toujours à une puce graphique, à une puce sonore, à des unités vectorielles et à des registres mappés en mémoire. Si le portage leur répond comme le faisait la console (en décodant les mêmes octets de commande, en gardant la même disposition mémoire et en exécutant le même pipeline en logiciel), le matériel de la console a simplement été reconstruit en logiciel autour d'un code CPU natif. Le CPU est rapide ; tout ce qui l'entoure est un émulateur.

La règle sur laquelle repose ce projet : **le cœur d'un jeu est le jeu lui-même, recompilé en code natif, qui émet des commandes graphiques typées directes vers un seul moteur de rendu partagé. Il n'y a dessous ni émulation, ni interpréteur, ni matériel simulé, ni chemin de repli.** Si vous vous surprenez à construire quelque chose qui se fait passer pour la console, vous avez mal compris la tâche.

*Figure 1 — Le cœur lifté est le même dans les deux rangées. Tout ce qui se trouve à sa droite décide si le portage est rapide.*

> Libellés du schéma: MÊME CŒUR LIFTÉ · DEUX FAÇONS DE DESSINER UNE IMAGE · LA BOÎTE · Code CPU lifté · (natif) · Octets de commande · bruts, au décodeur · Copie mémoire vidéo, · registres, horloge · Rastériseur logiciel, · relecture, interpréteur · GPU, tardif et · sous-employé · LA VOIE DIRECTE · Code CPU lifté · Appels typés : draws, état, transferts, · posés par générateurs aux sites d'appel · Moteur de rendu partagé : cibles · indexées par adresse, mélange en état GPU · Le GPU travaille

*Section 02 · Les preuves*

## Où passe le temps d'image

Chaque chiffre ci-dessous a été mesuré sur l'un de nos propres jeux et provient de son journal de travail. Lisez-les ensemble et un motif ressort : une fois le code CPU lifté, il ne représente qu'une petite part de l'image, et les parties emportées de la console en représentent l'essentiel.

| Jeu et partie | Ce qui a été mesuré |
|---|---|
| [GC] **Premier cœur statique, encore dans un backend graphique issu d'un émulateur** | 57 fps non plafonnés à 1x, alors que l'émulateur standard affichait 267 fps sur le même portable. Un thread de l'hôte était saturé ; 14.5% de ses échantillons étaient du traitement de la FIFO de commandes. La conclusion du profil : compiler à l'avance, à lui seul, « ne transforme pas ce code au niveau des instructions en algorithmes natifs efficaces de matrices et de rendu ». |
| [GC] **Le même jeu, terminé : cœur natif, enregistrements typés, moteur de rendu partagé** | Le cœur final faisait tourner la même scène sur le même portable à 301–317 fps à 1x et 172 fps à 5x, contre 297–305 et 135–136 pour l'émulateur standard. Lors de la course de publication précédente : 297.0 contre 263.8 fps à 1x (+12.6%) et 165.7 contre 86.8 à 5x (+90.9%). |
| [PS2] **Unité vectorielle exécutée par un modèle exact** | Temps d'occupation du thread de travail pour 300 images de combat : 5,619 ms. Avec des programmes vectoriels natifs : 1,087 ms, soit environ 3.6 ms par image. Le verdict du journal : « le modèle exact, c'était l'image ». |
| [PS2] **Lectures du framebuffer via un rastériseur logiciel** | 1.3 à 2.2 secondes par lecture, et 192 secondes de rendu logiciel sur une seule exécution. La refonte directe lit plutôt la cible propre du GPU : environ 10 à 13 ms par lecture, mesuré sur un GPU de portable. |
| [GC] **Un shader interpréteur pour le combineur de couleurs de la console** | Correct pour les 824 configurations récoltées, et de 9.55 fois (variante allégée, moyenne géométrique) à 29–34 fois (variante complète) le coût de remplissage des shaders par programme sur un GPU de console portable, dans un test de remplissage synthétique. Le coût « est l'interpréteur lui-même ». |
| [PS2] **Un repli sur le CPU pour les lots que le chemin rapide n'a pas pris** | 6 des 10 lots du décor passaient par le programme de sommets sur CPU : 5 MB de sommets développés par le CPU dans une image de 8–10 MB. Envoyés plutôt au GPU : 215.4 contre 193.8 fps à 2x sur 1.87 contre 2.69 cœurs, et 449 KB contre 2,326 KB de données d'image par trame. |
| [PS2] **Shaders génériques sur une console portable** | Chaque passe utilisait des variantes génériques, avec 13.6 copies d'instantané par image pour le test d'alpha de destination de la console. Avec le framebuffer fetch : 24.99 à 28.56 fps. Avec en plus des lignes natives pour les passes du jeu : 41.70, puis 46.50 plus tard, à environ 45 passes par image. |
| [PS2] **Le code CPU lifté lui-même** | Sur un profil d'un combat sur ordinateur de bureau, tout le code de jeu lifté représentait 7.83% du processus. Le thread du moteur de rendu tournait à 65% d'un cœur et le collecteur graphique à 59%. Du C réécrit à la main pour les fonctions les plus chaudes n'aurait pu gagner qu'au plus 1.87%. |

> **Ce que disent les chiffres**
>
> Lifter le CPU est nécessaire, et loin d'être suffisant. Le premier cœur ci-dessus était entièrement lifté et tournait à environ un cinquième de la vitesse de l'émulateur dont il venait, parce que le rendu graphique était encore traité à la manière de l'émulateur. Le portage terminé du même jeu, sans la boîte, bat cet émulateur, de 91% à 5x. Chaque gain important de ce tableau vient de la suppression d'un élément du matériel de la console qui avait été reconstruit en logiciel.

*Section 03 · Anatomie*

## Les parties de la boîte, et ce qui remplace chacune

Une boîte est rarement construite exprès. Chaque partie arrive comme le moyen le plus rapide d'afficher des images à l'écran, et chacune reste parce que la retirer oblige à réécrire le chemin. Apprenez à les reconnaître :

| Partie de la boîte | Comment la reconnaître | Ce qui la remplace |
|---|---|---|
| **Décodeur de flux de commandes** | Le cœur écrit les octets de commande bruts de la console (une FIFO graphique, des display lists, des paquets DMA) et quelque chose les analyse à chaque image | Des appels typés placés aux propres sites d'appel graphiques du jeu ; zéro octet brut analysé à l'exécution |
| **Miroir mémoire** | Une copie côté CPU de la mémoire vidéo de la console, avec suivi des pages et swizzle | Des transferts immuables et des cibles de rendu conservés comme textures GPU, indexés par adresse guest |
| **Rastérisation logicielle et relecture** | Des pixels calculés sur le CPU pour que le jeu puisse les relire, ou pour qu'une image corresponde à la console | Des passes GPU ; les lectures sont servies depuis la cible propre du GPU |
| **Interpréteur** | Une boucle, ou un uber shader, qui lit les programmes de la console et les exécute à la volée | Des programmes compilés à l'avance ; un programme manquant provoque un arrêt bruyant, il est trouvé et compilé avant la publication |
| **Chemin de repli** | « Si le chemin rapide échoue, prendre le lent », et personne ne compte les échecs | Aucun repli dans un build de production ; un échec est une erreur qui se nomme elle-même |
| **Exactitude par rapport à un émulateur** | Le critère de publication est « les mêmes pixels que l'émulateur », donc la construction de la console est conservée partout | Une loi par jeu, choisie délibérément (Section 06) ; les émulateurs ne servent de référence que pendant le développement |

Le test à appliquer à tout morceau de code avant de l'optimiser : **émule-t-il du matériel de console ?** Les miroirs mémoire, le swizzle et le suivi des pages, ainsi que les contrôles d'exactitude contre un oracle, en sont les signes. Si c'est le cas, ne l'optimisez pas. Faites passer son travail dans le moteur de rendu partagé, comme le font les autres consoles.

*Section 04 · Architecture*

## La voie directe, console par console

Quatre consoles aux puces graphiques très différentes passent par un seul moteur de rendu partagé, et la règle est la même pour chacune : les propres appels du jeu deviennent du travail GPU natif, sans puce de console reconstruite entre les deux. Voici comment chaque frontal procède, ou est tenu de procéder :

**GameCube : des enregistrements typés au lieu des octets de FIFO.** Sur la console, la bibliothèque graphique écrit des octets de commande dans un gather pipe et la puce les analyse. Ici, des générateurs de code donnent à chaque site d'écriture graphique du cœur lifté une branche directe : écritures de registres, chargements de matrices, configuration des tableaux et draws deviennent des enregistrements typés de 32 octets dans un flux ordonné unique que seul le thread CPU écrit. Chaque enregistrement est l'équivalent exact de la commande qu'il représente, si bien que les positions des jetons et des présentations restent là où la FIFO les aurait placées. Le moteur de rendu de publication n'a aucun décodeur de FIFO ; les display lists sont converties une fois par version.

**GBA : l'hôte capture, il ne dessine jamais.** Au début de chaque ligne visible, l'hôte vérifie si la mémoire vidéo, la palette, la table des sprites ou les registres vidéo ont changé depuis le début de la plage en cours. Si c'est le cas, il clôt la plage et remet au moteur de rendu un instantané immuable avec sa première ligne et son nombre de lignes. Le moteur de rendu construit l'image en passes GPU : une résolution des arrière-plans, les matériaux des sprites, la fenêtre des sprites et une passe de composition qui applique les effets de couleur de la console d'après ses registres. La règle de frontière figure dans la Section 11 : aucune image rastérisée par le CPU n'est acceptée.

**PS2 : ni mémoire graphique, ni rastériseur.** La refonte directe a supprimé le miroir de 4 MB de la mémoire vidéo, le rastériseur logiciel, la machinerie de relecture et le code de swizzle. Chaque transfert est conservé immuable, et une liste par bloc de 256 octets indique quels transferts le contiennent. Les cibles de rendu sont des textures GPU indexées par adresse. Une lecture dont le jeu a besoin est servie depuis la cible GPU au moyen d'une image cachée. Le mélange (blending), la saturation et les tests correspondent à l'état du pipeline GPU. Les programmes des unités vectorielles sont compilés à l'avance en code natif.

**PSP : la même règle, écrite sous forme de contrôle.** Un portage PSP est soumis à la même règle que les autres : aucun décodage de display list compilé dans un build de publication et, pour chaque jeu, un relevé montrant zéro octet de commande analysé et au moins un draw typé. La Section 07 montre comment le contrôle le vérifie sur la source et sur les binaires finis.

Le schéma est le même pour chaque console : **les propres appels du jeu deviennent du travail typé au site d'appel, et le GPU fait ce que faisait la puce de la console.** Aucune console n'a son propre moteur de rendu et aucune console n'est une exception. Une nouvelle console est la cinquième du même type.

*Section 05 · Résultats*

## Ce que la sortie de la boîte a rapporté

Retirer la boîte ne rend pas un jeu rapide à lui seul. Cela rend l'image optimisable, car le temps se trouve désormais dans des passes natives et du code natif que vous pouvez mesurer un par un.

### GameCube : d'un cinquième de la vitesse de l'émulateur à une avance sur lui

| Build | Notre cœur, 1x / 5x | Émulateur standard, 1x / 5x |
|---|---|---|
| **C statique sur un backend issu d'un émulateur** | 57 / 57 fps | 267 / 106 fps |
| **Optimisation du cœur en cours** | environ 185 / environ 98 | 220–300 / 87 |
| **Course de publication, cœur guidé par profil** | 297.0 / 165.7 | 263.8 / 86.8 |
| **Enregistrements typés directs, sans décodeur de FIFO** | 346 / 185 | 297–305 / 136 |
| **Cœur final** | 301–317 / 172 | 297–305 / 135–136 |

Fps non plafonnés dans une scène, sur un portable. Les lignes proviennent de jours, de builds, de versions d'émulateur et de scripts différents, et chacune se lit avec son propre relevé. La direction ne fait aucun doute : le portage a commencé à un cinquième de la vitesse de l'émulateur tant qu'il emportait le chemin graphique de l'émulateur, et il a fini devant à chaque échelle, près de deux fois plus rapide à 5x.

Le chemin GBA montre la même progression, passe après passe.

| Étape | Résultat sur une console portable à une résolution interne 8x |
|---|---|
| **L'image CPU** | La première conception haute résolution dessinait l'image N fois plus grande sur des threads CPU, exacte par rapport à la console à chaque échelle. À 4x avec un pack HD, c'était cette image, et non le cœur CPU, qui occupait l'essentiel du temps d'image. |
| **Instantanés et compositeur GPU** | L'hôte transmet des instantanés ; le moteur de rendu compose. Les minuteurs par passe ont alors montré que la passe d'arrière-plan reparcourait les cartes de tuiles pour chacun des 64 sous-pixels de chaque pixel d'origine : 25 ms d'une image de 30 ms. |
| **Résoudre une fois par pixel d'origine** | Le matériau de chaque arrière-plan est calculé une fois à 1x, puis seulement échantillonné à 8x : un menu est passé de 32 à 109–118 fps non plafonnés. |
| **Six étapes sur les combats** | Une plage par image avec des registres par ligne, des caches indexés par versions de page, la capture hors du thread de l'hôte : les combats sont passés de 47–50 à 133–162 fps non plafonnés. |

Aucune de ces étapes n'était possible tant qu'une image CPU barrait la route. Il en va de même sur la PS2 : une fois le modèle exact supprimé, le thread de travail des unités vectorielles est descendu à environ 3.6 ms par image et le thread CPU lifté est devenu le facteur limitant. C'est là que doit en être un portage : le coût restant est le propre code du jeu, et les outils suivants sont ceux du chapitre 4, « Accélérer un cœur lifté ».

*Section 06 · Une loi par jeu*

## La console est une référence, pas un juge

Une boîte survit grâce à un seul argument : « il faut que ce soit identique à la console ». La correspondance est un choix, et elle se décide jeu par jeu. Nos jeux publiés ont une image identique à celle de la console parce que cette loi a été choisie pour eux. Un jeu de combat ultérieur a reçu une autre loi (la vitesse face aux autres portages, jugée à l'œil sur de vrais combats) dès qu'il est apparu que la construction exacte de la console coûtait la course. Des portages publics nous avaient battus en temps GPU en dessinant nativement les contours, la lueur et les effets de profondeur au lieu de reconstruire la construction multipasse de la console.

**Ce qui reste exact.** La logique du jeu. Les deux joueurs d'un match en ligne exécutent les mêmes entrées jusqu'au même état, et chaque plateforme calcule les mêmes résultats. Là où le comportement de la console est indéfini, par exemple le résultat d'une division par zéro, le portage donne la réponse du matériel d'origine, à l'identique sur chaque plateforme.

**Ce qui peut changer.** La façon dont une image est construite. Les effets natifs, la fusion de passes et la suppression de passes calquées sur la console sont autorisés jeu par jeu, sous forme d'options propres à chaque jeu dans le code partagé, tandis que les autres jeux restent inchangés, preuve à l'appui.

> **Les émulateurs restent au labo**
>
> Un émulateur est une bonne référence : il montre à quoi une scène doit ressembler et fournit des empreintes à comparer pendant le développement. Il n'est jamais publié, il ne devient jamais le runtime, et « les mêmes pixels que l'émulateur » n'est jamais le critère de publication par défaut.

*Section 07 · Application des règles*

## Des contrôles qui tiennent la boîte à l'écart

Une règle qui n'est pas contrôlée est enfreinte à la prochaine échéance. Le contrôle de publication vérifie la règle deux fois, une fois sur la source et une fois sur les paquets finis, et les décodeurs et l'interpréteur sont exclus de la compilation plutôt que désactivés.

| Vérification | Ce qui fait échouer la publication |
|---|---|
| **Source, GameCube** | La source du moteur de rendu doit contenir le chemin de build sans FIFO, et chaque build de publication du moteur de rendu doit activer l'option sans FIFO |
| **Source, GBA** | L'interface de scène par instantanés doit exister |
| **Source, PSP et PS2** | Les drapeaux de build sans décodeur doivent être activés ; aucun appel actif vers un analyseur de display lists, de DMA ou de paquets ; chaque jeu a besoin d'un relevé avec zéro octet analysé |
| **Binaires finis** | Chaque moteur de rendu et chaque hôte empaquetés sont fouillés à la recherche du marqueur de build et des chaînes de décodeur, dans le paquet de chaque plateforme |
| **Aucun interpréteur** | Le chemin de production des unités vectorielles ne doit jamais atteindre l'interpréteur, un repli rapide ou un mode de vérification ; une table native manquante ou rejetée arrête le jeu |
| **Couverture** | Un programme vectoriel manquant est un arrêt net, jamais un repli. Le balayage de couverture doit montrer 0 échec, 100% de couverture et 0 déroutement |

Les builds de développement peuvent encore exécuter un programme manquant pour qu'une récolte puisse le trouver et l'enregistrer, mais ce code se trouve dans un bloc qu'un build de publication ne compile jamais. Le contrôle retire ce bloc avant de lire le corps des fonctions (listing 2).

*Section 08 · Discipline*

## Pourquoi le travail est recadré

Chaque étape d'un portage offre un raccourci pour revenir dans la boîte, et les filières de ce projet ont pris ces raccourcis encore et encore. Chaque fois, le propriétaire a recadré le travail. Les corrections n'ont jamais été une question de style. Chacune avait une raison, et cette raison est la leçon :

**Parce qu'une boîte tourne horriblement mal.** Un cœur entièrement lifté à 57 fps contre 267 pour l'émulateur n'est pas un portage dont quiconque veut. Personne ne joue à une recompilation plus lente que l'émulateur qu'elle remplace. La vitesse est la raison même de recompiler.

**Parce qu'il n'y a qu'un seul moteur.** Chaque jeu tourne sur le même moteur de rendu, le même hôte et le même lanceur. Un raccourci pris pour un jeu devient un défaut du moteur que tous les jeux partagent, et une modification du moteur est validée sur chaque jeu qu'elle touche. Tout ce qui est propre à un jeu passe derrière les drapeaux et les tables de ce jeu.

**Parce que la parité veut dire construit de la même façon.** Une liste de contrôle a un jour qualifié les unités son et vidéo de « modélisées » et appelé cela la parité. La parité, c'est d'abord l'architecture : le même moteur de rendu partagé, le même runtime partagé, natif, rien d'émulé. Ce qu'un jeu a, chaque jeu l'a, et un correctif arrive une seule fois pour tous.

**Parce que la barre est fixée à l'extérieur.** Les portages publics des mêmes jeux, et les émulateurs que les joueurs ont déjà, sont ce à quoi une publication est comparée : « tous les regards seront braqués dessus ». Un article de recherche ou la conception d'un émulateur est un point de départ, jamais la spécification.

**Parce qu'un repli cache la vérité.** Un repli transforme chaque échec en ralentissement silencieux que personne ne compte : ni le développeur, ni le relecteur, ni le joueur. Une modification enveloppée de replis sur 78,585 accès mémoire a fait grossir le code de 6% et réduit les instructions d'environ 1% ; le propriétaire voulait plutôt la coupe structurelle.

**Parce qu'une architecture négligée au début coûte tout ensuite.** Les cœurs d'un jeu ont été optimisés, enregistrés et signés avant de contenir les hooks de session dont son mode en ligne avait besoin. Les cœurs finaux et la candidate construite dessus ont été jetés et refaits. Réglez dès le début du portage ce que le jeu attend du cœur, puis faites la passe finale sur le cœur une seule fois.

*Section 09 · Manuel de survie*

## Pièges qui ont coûté de vraies heures

- **1. Un CPU rapide dans une boîte lente** *(GameCube, premier cœur)* Un cœur entièrement lifté tournait à 57 fps là où l'émulateur dont il venait tournait à 267, parce que son rendu graphique était encore traité à la manière de l'émulateur. Sans la boîte, le cœur terminé a battu cet émulateur à chaque échelle. Liftez le CPU, puis sortez de la boîte.

- **2. Zéro émulation, pour le CPU seulement** *(Moteur de rendu PS2)* Le CPU et les unités vectorielles sont passés en natif alors que le moteur de rendu gardait un émulateur de puce graphique. Appliquez la règle à chaque partie de la console.

- **3. Optimiser la boîte** *(Moteur de rendu PS2)* Des heures d'optimisation ont été consacrées à un chemin logiciel supprimé par la suite. Demandez-vous « est-ce que ceci émule du matériel ? » avant d'optimiser quoi que ce soit.

- **4. Un repli qui cache ses échecs** *(Lots du décor PS2)* Six des dix lots du décor prenaient discrètement le chemin CPU. Comptez chaque échec, et faites d'un échec une erreur dans un build de production.

- **5. Un shader générique pour chaque passe** *(PS2 sur console portable)* Un jeu sans lignes natives exécutait toute son image avec des variantes génériques. Un draw sans sa ligne doit être visible, pas lent en silence.

- **6. Un interpréteur correct** *(Combineur GameCube)* Un shader interpréteur correspondait à chaque configuration et coûtait de 10 à 30 fois le remplissage. Correct ne veut pas dire acceptable.

- **7. Un marqueur de contrôle absent du binaire de publication** *(Contrôle des binaires)* Une vérification de binaire cherchait un message de statistiques qu'un moteur de rendu final n'affiche pas. Choisissez un marqueur que le binaire de publication contient, et testez le contrôle sur un build de publication.

- **8. L'exactitude par défaut** *(Jeu de combat)* L'égalité au pixel avec un émulateur imposait à un jeu la construction de la console alors que d'autres portages le dessinaient nativement. Choisissez la loi jeu par jeu, délibérément.

*Section 10 · Apportez votre propre jeu*

## Ce que vous pouvez copier tout de suite

**Profilez avant de croire au lifting.** Mesurez où passe l'image une fois le CPU lifté. Si le code lifté n'en représente qu'une petite part, le travail est dans ce qui l'entoure.

**Des appels typés au site d'appel.** Interceptez les propres appels graphiques du jeu avec du code généré et émettez des enregistrements typés ; ne collectez jamais d'octets de commande bruts pour un décodeur.

**Une mémoire côté GPU, indexée par adresse.** Gardez les transferts immuables et les cibles sur le GPU ; servez les lectures depuis la cible GPU, jamais depuis un miroir CPU.

**Un échec est une erreur.** Ni interpréteur ni repli dans un build de production ; un programme manquant provoque un arrêt bruyant et est compilé avant la publication.

**Contrôlez la source et le binaire.** Excluez les décodeurs de la compilation, puis cherchez-les dans les paquets finis, sur chaque plateforme.

**Un moteur de rendu pour toutes les consoles.** Une nouvelle console est un frontal de plus vers le même moteur de rendu, construit de la même façon que les autres.

*Section 11 · Code complet et réutilisable de la boîte à outils Nimbus*

## Code de référence réutilisable (ligne par ligne)

Deux extraits accompagnés de leurs numéros de ligne. Aucune ligne de code n'a été modifiée. Les chemins sont relatifs à l'arborescence des sources.

**Listing — 1. renderer/base/native/sagas/agb_graphics.h lines 9–25 — L'instantané que l'hôte transmet** (C · 17 lignes)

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

**Listing — 2. tools/releases/2.3/gate23.py lines 778–795 — Aucun repli sur l'interpréteur dans un build de production** (Python 3 · 18 lignes)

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

# Partie II · Mettre un jeu en route

D'un disque ou d'une ROM à un cœur natif qui joue un combat, puis à un cœur rapide sans saccade due aux shaders.

---

<!-- Chapitre 3: Du disque au premier combat jouable -->

*Chapitre 3 · Nimbus Lifter*

# Du disque au premier combat jouable

Comment un jeu tout neuf passe d'une image disque ou d'un dump de cartouche à un cœur natif qui tient un vrai combat, avec le Nimbus Lifter — un seul lifter, quatre frontaux de console : la réception, l'exécutable, la liste des imports et des manques, un lifting strict, un build contrôlé, la boucle démarrer-et-combler-les-manques, des parcours de manette déterministes et les sauvegardes du premier lancement. Chaque étape nomme l'outil qui la réalise et le jeu publié qui l'a enseignée, sur quatre consoles et 24 portages natifs.

GameCube · PowerPC · Direct GX · Game Boy Advance · ARM/Thumb · PPU · PSP · Allegrex · GE · PlayStation 2 · EE + VU · GS · Exemples détaillés tirés des portages publiés · Code de référence réutilisable fourni

*Section 01 · Principes d'ingénierie fondamentaux*

## Le parcours et les règles qui ne plient jamais

Un nouveau jeu n'est presque jamais un projet de recherche. C'est le parcours qu'a suivi le dernier jeu de sa console, exécuté dans l'ordre, avec les outils qui existent déjà. L'ordre est le même sur chaque console ; seuls les outils changent. Quand l'ordre a été sauté, un jeu qui démarrait en quatre-vingt-dix minutes a passé les neuf heures suivantes sans rien produire qu'un joueur puisse lancer.

Tout le lifting est fait par le **Nimbus Lifter** : un seul lifter avec un frontal par console, chacun dans son propre dossier — `tools/nimbus-lifter-gc` (PowerPC), `tools/nimbus-lifter-gba` (ARM/Thumb), `tools/nimbus-lifter-psp` (Allegrex) et `tools/nimbus-lifter-ps2` (EE, unités vectorielles et processeur d'E/S). Les frontaux partagent les règles ci-dessous et un seul contrat de runtime ; ils ne diffèrent que par ce dont l'exécutable et le matériel de chaque console ont besoin.

Choisissez d'abord votre **jeu modèle** : le jeu publié le plus récent sur la même console. Son fichier de réception, sa commande de lifting et son journal de démarrage sont votre gabarit. Chaque section ci-dessous nomme le modèle que nous avons utilisé.

*Figure 1 — Les huit étapes de la mise en route. Les étapes 1–4 ne font que lire le disque ; rien n'est lifté tant que des outils n'ont pas répondu à la liste des manques et aux questions de médias.*

> Libellés du schéma: LE PARCOURS DE MISE EN ROUTE · MÊME ORDRE SUR CHAQUE CONSOLE · 01 · RÉCEPTION · Identité, fichiers, conteneurs, · code hors de l'exécutable · 02 · EXÉCUTABLE · La forme exacte que prend · le lifter ; tailles et hashes · 03 · IMPORTS ET MANQUES · Ce que le jeu appelle et que · l'hôte ne sert pas encore · 04 · BESOIN MÉDIA · Codecs décidés par des outils · lisant code et données, pas noms · 05 · LIFTING STRICT · Non pris en charge = échec ; · deux liftings identiques à l'octet · 06 · BUILD CONTRÔLÉ · Cœur de dev ; contrôle avant · et après ; provenance consignée · 07 · DÉMARRER ET COMBLER · Lire la ligne d'arrêt, combler, · recommencer ; arrêts explicites · 08 · PREMIER COMBAT + SAUVEGARDES · Tenu des minutes, zéro trap ; · carte vide : sauve et recharge · Enregistrement, lignes de shader, packs HD, jeu en ligne et vitesse suivent le premier combat, dans cet ordre. Ce sont d'autres chapitres.

> **Les règles qui ne plient jamais**
>
> 1. **Natif, sans émulation, sans interpréteur.** Le code du jeu est lifté à l'avance en C, puis compilé. Il n'y a jamais de repli sur un interpréteur dans un build de produit. Un émulateur peut servir d'*oracle de référence* pour comparer ; son code n'est jamais publié.
> 2. **Une instruction non prise en charge est un lifting échoué, pas un avertissement.** Le lifter refuse d'émettre du C dès que quelque chose d'atteint est inconnu, et deux liftings des mêmes entrées doivent être identiques à l'octet près.
> 3. **N'inventez jamais un succès.** Un appel, un code d'erreur, une disposition de structure ou un comportement que vous n'avez pas observé est un arrêt explicite dans le code. Les modes tolérants existent pour les explorations et ne sont jamais publiés.
> 4. **Un appel que seul le nouveau jeu fait vit dans la table propre au nouveau jeu**, activée par son identifiant de jeu, si bien que les jeux publiés n'y passent jamais.
> 5. **Les noms viennent seulement d'en-têtes sous licence permissive et des chaînes propres à l'exécutable** — jamais de tables GPL, et aucune source GPL n'est jamais copiée.
> 6. **Les faits sont mesurés par des outils, pas lus à l'œil.** Un codec, un conteneur, une taille de sauvegarde ou une base d'overlay est décidé par l'outil qui lit le code et les données, jamais par un nom de fichier ou un comptage.
> 7. **Les données du jeu n'entrent jamais dans l'arborescence des sources.** Disques, exécutables, C lifté, cœurs, sauvegardes et images vivent dans un dossier de travail par jeu ; seuls les rapports et les tables sont versés au dépôt.

### La carte des outils

| Étape | Nimbus Lifter · GC | Nimbus Lifter · GBA | Nimbus Lifter · PSP | Nimbus Lifter · PS2 |
|---|---|---|---|---|
| **Réception** | `new_port.sh` | `agb_intake.py` | `psp_intake.py` | `isomap.py` + le `intake.py` du jeu |
| **Exécutable** | `main.dol` (+ REL) ; fonctions via `recomp discover` | La ROM elle-même ; copies en RAM via `agb_ram_copies.py` | `reference_boot.py` (BOOT à zéro) ou `prx_reloc.py` | ELF + `islands.py`, `mwo3.py`, `irxsplit.py` |
| **Liste des manques** | Matériel, gestionnaire 0xC00, microcode DSP, `dgx_game.py` | Services du BIOS, lignes de périphériques | `imports_report.py` → `HLE-GAPS.tsv` | Stubs de syscalls face au switch du noyau, serveurs IOP |
| **Lifting** | `python3 -m recomp` emit + étages de la chaîne | `build_native_core.sh` | `nimbus-lifter-psp/lift.py` | `nimbus-lifter-ps2/lift.py --strict` |
| **Build + contrôle** | `build_c19_game.sh`, `dgx_gate.sh` | même script (toutes plateformes) | `build_lifted.sh` | `build_lifted.sh` + `core_gate.py` |
| **Boucle des manques** | Démarrage sans affichage, options de trace, `stage_ee.py` | `relift_native.sh` | `relift_loop.sh` + lignes `sys_ext` | Graines + relifting, `vu1native.py` |
| **Sauvegardes** | Image de carte de 16-Mbit | Ligne EEPROM / SRAM / Flash | Dossier `SAVEDATA` | Carte-dossier `port0/` |

*Section 02 · GameCube*

## GameCube : du DOL à Direct GX

Sur GameCube, le SDK — OS, DVD, audio, manettes, GX — est *recompilé avec le jeu*, pas importé. La « liste des manques » n'est donc pas une liste d'appels système : c'est le matériel auquel l'hôte doit répondre, le gestionnaire d'appels système 0xC00 et le microcode DSP que le jeu téléverse. Le frontal GameCube du Nimbus Lifter découvre les fonctions, émet le C et construit le cœur, et les étages de sa chaîne réécrivent les accès au matériel, branchent Direct GX et gèrent les interruptions. Son équivalence a été prouvée sur nos trois portages GameCube publiés ; Budokai 2 est le jeu qui a rendu la chaîne indépendante du jeu, et Budokai 1 a été le troisième à la traverser.

**1 · Réception.** ```bash
bash tools/nimbus-lifter-gc/bin/new_port.sh GAMEID DISC.iso
```

Lit le disque et ne change rien. Écrit `INTAKE.txt` (identifiant, titre, nombre de fichiers, taille et hash du DOL, chaînes du SDK, middleware, indices sur le moteur), `FILES.tsv`, `orig/main.dol` et un `GAME_PROFILE.md` tiré du gabarit. **Vous remplissez** le profil : REL, carte des symboles, date du SDK, mots du gestionnaire 0xC00, microcode DSP, PC de la boucle d'attente.

**2 · Découvrir les fonctions.** ```bash
python3 -m recomp discover --game GAMEID --dol orig/main.dol --out DISCOVERY [--truth MAP]
```

Lit le code du DOL et identifie chaque plage de fonction ; avec une carte connue passée en `--truth`, il indique jusqu'où la découverte concorde. Les noms du SDK sont copiés par signature (`sig_name.py`) et le middleware est nommé d'après ses propres chaînes d'erreur (`strref_name.py`). Les modules REL sont liftés avec `--rel FILE --rel-base N`.

**3 · La liste des manques GameCube.** ```bash
python3 tools/nimbus-lifter-gc/chain/dgx/dgx_game.py --dol MAIN.dol --symbols SYMBOLS.txt --out dgx.json
```

Prouve mot à mot que la bibliothèque GX du jeu correspond à celle que Direct GX branche déjà, ou s'arrête. Faites ensuite correspondre le gestionnaire 0xC00 (7 mots sur un SDK, 9 avec deux nop sur d'autres) et prenez l'empreinte du microcode DSP. **Vous écrivez** `host.conf` (boucle d'attente, octet d'image) et `chain.json` (les points de cession au changement de thread).

**4 · Émettre et construire.** ```bash
python3 -m recomp emit --game GAMEID --dol orig/main.dol --ranges RANGES --out TREE
python3 -m recomp build --tree TREE --out CORE --game GAMEID
```

Emit lifte le DOL (ou un REL lié) en C compilable ; build le compile avec le runtime CPU maison et consigne chaque entrée. Les étages de la chaîne dans `tools/nimbus-lifter-gc/chain` appliquent ensuite la réécriture MMIO d'abord pilotée par un profil de fautes, les branchements Direct GX et les sorties d'interruption, et `build_c19_game.sh GAME OUT` produit la forme du build de publication.

> **Direct GX : aucun FIFO à l'exécution**
>
> La couche GX du jeu remet au moteur de rendu partagé des **enregistrements typés de 32 octets** sur un anneau ; chaque enregistrement est l'équivalent exact de ce que le FIFO aurait transporté. Le moteur de rendu de publication est construit sans le décodeur FIFO. Avant cette passe, le décodage FIFO coûtait 14.5% du thread CPU. Le contrôle est `bash tools/dgx/dgx_gate.sh RENDERER.so LABEL=CORE.so` ; le `replay_gate.sh` propre au jeu vérifie le hash de la RAM, chaque point de contrôle, l'empreinte d'image et **zéro octet FIFO**.

### Démarrer et combler les manques

Démarrez sans affichage pendant une minute avec la trace DVD active. La phase 1 se termine quand il ne reste plus aucune ligne "no native code at" ; la phase 2, quand le démarrage à froid, l'écran titre, les menus, le jeu avec entrées, puis une sauvegarde et un chargement sur carte tournent tous sans ligne "unimplemented instruction". Les événements sont planifiés en cycles invités (CPU à 486 MHz, rapport de base de temps 12) ; les interruptions ne sont prises qu'aux frontières de répartition, et les threads invités tournent sur des fibres. L'audio reste du code invité recompilé ; la boîte aux lettres DSP de l'hôte prend l'empreinte du microcode téléversé et le sert depuis une implémentation partagée.

### Exemple détaillé : les jeux Budokai

| Fait | Budokai 2 (GZ3E70) | Budokai (GD7E70) |
|---|---|---|
| Fichiers du disque · `main.dol` | 6,642 · 3,035,872 B | 5,272 · 2,307,104 B |
| Fonctions trouvées / dans le cœur | 6,800 / 6,821 | 5,186 / 5,207 |
| Sites d'appel · thunks | 55,882 · 3,281 | 46,668 · 2,392 |
| Ce qu'il a enseigné | Un scanner heuristique a laissé 111 fonctions en 29 plages non couvertes → les plages de fonctions sont découvertes et vérifiées contre une carte de vérité | 21,265,451 fautes de registre au démarrage → étage MMIO d'abord, 0 faute ; livelock d'une interruption dans une boucle → étage EE |
| Jalon | Un premier cœur rapide a atteint un combat sans modification le 2026-10-22 ; le portage a été commandé le 2026-10-28 et publié le 2026-11-01 | Troisième jeu à traverser la chaîne ; 437 noms du SDK copiés par signature |

*Section 03 · Game Boy Advance*

## Game Boy Advance : de la cartouche au cœur natif

Le parcours GBA s'appuie sur un **oracle** : un émulateur sous licence MIT, figé sur un commit, exécuté hors ligne pour enregistrer chaque instruction que le jeu exécute et pour comparer la RAM région par région. Il n'est jamais publié. Les portages GBA les plus récents — les applications autonomes Sonic et Kirby — servent de modèle ; Sonic Advance a le relevé le plus net, de la cartouche au jeu.

**1 · Réception.** ```bash
python3 tools/nimbus-lifter-gba/agb_intake.py ARCHIVE ROOT
```

Traite l'archive comme non fiable, lit la ROM en mémoire et écrit une copie en lecture seule ainsi que `INTAKE.txt` : hashes, en-tête et somme de contrôle, identifiant, et chaque chaîne de bibliothèque de sauvegarde (`EEPROM_V`, `SRAM_V`, `FLASH*_V`) et de bibliothèque de liaison avec son offset. **Il ne décide rien** : la puce de sauvegarde est mesurée sur l'oracle.

**2 · Enregistrer les parcours sur l'oracle.** ```bash
agb_step ROM SAVE SCRIPT OUTDIR --to FRAME [--from STATE] [--input2 SCRIPT2]
```

Partez de l'état de passation capturé depuis le vrai BIOS, jamais de l'état de saut d'intro d'un émulateur. `cov_trace` enregistre chaque début d'instruction ; `agb_input_walk.py OUT.in --seed N` écrit des entrées aléatoires, proches de celles d'un joueur, pour atteindre le code que les parcours scriptés manquent. **Vous écrivez** les scripts de parcours.

**3 · Lifter et construire, sur chaque plateforme.** ```bash
bash tools/nimbus-lifter-gba/build_native_core.sh CONF OUTDIR [linux|windows|android]
```

Découverte à partir des traces, liste acceptée, recompilateur ARM/Thumb, découpage en unités de compilation et une seule bibliothèque partagée. Une instruction non prise en charge fait échouer le build. **Vous écrivez** le CONF du jeu : hash de la ROM, traces, points d'entrée, copies en RAM, et des clés comme `LZ77_IMAGES` quand le jeu décompresse un second programme en RAM.

**4 · Combler les manques automatiquement.** ```bash
bash tools/nimbus-lifter-gba/relift_native.sh CONF HOST WORK [ROUNDS] [FRAMES]
```

Chaque tour construit le cœur, l'exécute sans affichage sur les scripts du CONF et transforme chaque arrêt "missing translation at ADDR" en point d'entrée. Il s'arrête sur du code en RAM qu'aucune ligne de copie ne couvre, sur une faute, ou après ROUNDS tours — il ne devine jamais.

> **Périphériques, BIOS et sauvegardes**
>
> Tous les périphériques — horloge, LCD, bus, DMA, timers, IRQ, liaison, EEPROM, sauvegarde — vivent dans un seul runtime, chacun avec son test de contrat ; un nouveau jeu n'écrit normalement aucun code de périphérique. Le BIOS ne s'exécute jamais : ses services sont réimplémentés, leur durée est imputée d'après une table ajustée sur l'oracle, et ils sont interruptibles. L'hôte capture l'image à chaque ligne sous forme de segments immuables, et le moteur de rendu partagé les compose une seule fois. La puce de sauvegarde est choisie par une ligne propre au jeu ; mesurez d'abord avec `agb_backup_trace`, qui journalise chaque accès à la fenêtre de sauvegarde et les identifiants Flash qu'accepte la bibliothèque du jeu.

### Exemple détaillé : Sonic Advance (ASOE78)

| Étape | Ce qui s'est passé |
|---|---|
| **Réception** | 8,388,608 B, somme de contrôle de l'en-tête correcte ; `FLASH_V126` et une bibliothèque de liaison multijoueur trouvées par offset |
| **Puce de sauvegarde** | La bibliothèque accepte trois identifiants Flash et en refuse trois ; l'identifiant décide du chemin d'effacement, donc la ligne répond celui que présente l'oracle |
| **Parcours** | Un seul script, du choix de la langue au premier acte, exécuté jusqu'à l'image 7,000 (35,564 enregistrements de trace) |
| **Premier cœur** | 59,171 enregistrements, 0 non pris en charge ; le premier arrêt, à la trame 7, était une traduction manquante sur un hôte sans périphérique Flash |
| **Exactitude** | 7,000 images en natif avec 0 octet de différence de RAM face à l'oracle toutes les 500 images, et une sauvegarde identique |
| **Depuis l'application** | Jeu dans la première zone depuis la Library ; sauvegarde identique à l'octet près à celle de l'oracle et relue au second lancement — environ 50 minutes après la réception, d'après l'horodatage des fichiers |
| **Croissance** | 103,688 enregistrements au quatrième cœur, après l'ajout du Chao Garden décompressé en RAM et de six traces de marche aléatoire |

*Section 04 · PSP*

## PSP : ISO, imports et table propre au jeu

Le parcours PSP est le plus complet, avec une commande pour chaque étape. Le modèle est le portage PSP publié le plus récent, Bleach: Heat the Soul 7, qui est passé de la réception à une exécution atteignant un combat en environ 66 minutes.

**1 · Réception.** ```bash
python3 -I tools/psp-intake/psp_intake.py GAME.iso OUTDIR
```

Écrit les descripteurs de volume, l'arborescence des fichiers, `PARAM.SFO`, `UMD_DATA`, les en-têtes de modules et une vérification de BOOT à zéro, plus `FILES.tsv` avec les hashes. **Vous écrivez** `INTAKE.md` : vérifiez que les identifiants UMD et disque concordent, consignez la forme de l'exécutable, les conteneurs, les médias et les overlays.

**2 · L'exécutable.** ```bash
python3 tools/nimbus-lifter-psp/prx_reloc.py IN.prx OUT.elf --base 0x08804000
```

Un `BOOT.BIN` ordinaire est relogé. Quand il n'est fait que de zéros, une capture de référence produit l'exécutable déchiffré — exécutez-la deux fois et exigez des dumps identiques à l'octet près. **Vous écrivez** une ligne dans la table de réception des exécutables de l'hôte : tailles et les deux hashes. Une ligne dont le hash est entièrement nul est refusée.

**3 · Imports et liste des manques.** ```bash
python3 -I tools/nimbus-lifter-psp/imports_report.py EBOOT.bin OUTDIR PSPSDK_ROOT UOFW_ROOT
```

Écrit `IMPORTS.tsv` (bibliothèque, NID, nom, stub, sites d'appel). **Vous écrivez** `HLE-GAPS.tsv` : chaque NID est cherché dans la couche système et classé en « ne fait pas partie d'un portage natif » (réponse « non disponible ») et « nécessaire au jeu ».

**4 · Besoin média, puis lifting.** Un outil de besoin média décide si le jeu a besoin du composant audio construit séparément. Un « oui » exige une preuve dans le code *et* une preuve dans les données, et l'outil cherche à l'intérieur des archives. Enregistrez ensuite le jeu dans `games.py`, créez un fichier de graines vide et liftez avec `lift.py --main ... --imports-tsv ... --game-id ID --seeds ...`. Un `unsupported.json` non vide signifie pas de C.

```bash
NIMBUS_PSP_INCLUDE=runtime/nimbus-cpu-psp/include GAME_ID=ID tools/nimbus-lifter-psp/build_lifted.sh LIFT/split -O1 CORE
GAME_ID=ID LIFT_ARGS="--main ... --imports-tsv ..." tools/nimbus-lifter-psp/relift_loop.sh WORKDIR
```

> **La table propre au jeu**
>
> Les appels que seul le nouveau jeu importe vont dans une nouvelle table `sys_ext<version>.c`, enregistrée derrière une vérification d'identifiant de jeu en une seule ligne, si bien que les jeux plus anciens ne l'atteignent jamais. Bleach a eu besoin de 15 lignes ; la table complète figure à la section 10. Chaque modification du code partagé est listée avec le fichier, ce qui a changé et la raison pour laquelle les jeux publiés restent sur le même chemin — puis on joue aux jeux publiés via le lanceur pour le montrer.

### Exemple détaillé : Bleach (NPHG00087)

| Fait | Valeur |
|---|---|
| Disque | 559,153,152 B, 1,012 fichiers ; `BOOT.BIN` entièrement à zéro → deux captures de référence de 25 secondes ont donné le même exécutable de 2,314,320 B |
| Imports | 39 bibliothèques, 348 fonctions (310 nommées, 38 inconnues) ; 254 servies, 94 absentes |
| Premier lifting | 7,724 fonctions, rien de non pris en charge, aucune graine nécessaire |
| Besoin média | « Non » : les 47 flux musicaux utilisent tous l'ancien format simple |
| Chronologie | Réception 16:22 · premier démarrage natif jusqu'aux logos 16:38 · écran titre et menus 16:54 · exécution atteignant le combat 17:28 |
| Preuve de combat | 18,000 trames (300.3 s de temps de jeu), 0 import non implémenté, 25,272,318 draws dont 0 non pris en charge |

*Section 05 · PlayStation 2*

## PlayStation 2 : ELF, îlots, VU1 et contrôle des cœurs

La PS2 a le plus de pièces mobiles : le CPU principal, deux unités vectorielles, le Graphics Synthesizer et un processeur d'E/S qui exécute ses propres modules. Chaque programme d'unité vectorielle devient du C natif à l'avance, et un contrôle refuse de compiler un cœur qui ne suit pas les jeux publiés. Le modèle est Yu Yu Hakusho Forever, le portage PS2 le plus récent.

**1 · Réception : disque, ELF, îlots, modules.** ```bash
python3 -I tools/un5/isomap.py GAME.iso OUT/iso --extract OUT/files
python3 -I tools/nimbus-lifter-ps2/islands.py ELF --text LO:HI
```

Cartographiez chaque secteur, puis classez le code situé hors de la plage de texte : les îlots exécutés sur place sont liftés avec `--code` ; le code que le jeu copie ailleurs ne l'est pas. Les overlays passent par `mwo3.py`, les modules d'E/S empaquetés par `irxsplit.py`.

**2 · Syscalls et liste des manques.** Listez les stubs de syscalls et confrontez-les au switch du noyau et aux serveurs d'E/S auxquels l'hôte répond. Les E/S en mode noyau apparaissent comme des sites `lui 0xB000`, qui signifient `--io-kseg1`. **Vous écrivez** les notes de manques et les éventuelles lignes optionnelles pour ce jeu seulement.

**3 · Lifting strict.** ```bash
python3 -I tools/nimbus-lifter-ps2/lift.py --elf ELF --seeds SEEDS.tsv --out LIFT --game-id ID --code LO:HI --strict [--io-kseg1] [--overlay FILE:BASE:END]
```

`--strict` transforme toute instruction inconnue dans le code atteint en lifting échoué ; le lifter se relance lui-même avec une graine de hachage fixe, si bien que deux liftings sont identiques à l'octet près. Chaque trap "no entry" à l'exécution signifie : ajoutez une graine, re-liftez.

**4 · Build contrôlé.** ```bash
NIMBUS_PS2_INCLUDE=runtime/nimbus-cpu-ps2/include SONAME=libID.so bash tools/nimbus-lifter-ps2/build_lifted.sh LIFT -O2 OUT
```

Le contrôle des cœurs s'exécute avant la compilation (chaque bloc de téléversement d'unité vectorielle couvert, le chemin GIF brut présent, pas de `vu1_aot.c`, `-ffp-contract=off`) et après l'édition de liens (aucun symbole d'interpréteur ; le cœur lance des programmes VU1 natifs). En cas d'échec, le cœur est supprimé.

> **Programmes d'unité vectorielle : du C natif, découvert statiquement**
>
> Trouvez les chaînes de téléversement dans l'ELF (`elfmpg.py`), construisez la couverture statique (`mkstatic_entries.py`) et générez le C avec `vu1native.py --dump DIR --out LIFT --efu-zero --own-entries --carry` (le mode micro VU0 ajoute `--vu0`). Les cibles de saut viennent de `vu1jrscan.sh`, jamais de la main. Un programme non compilé est un trap explicite à l'exécution. `vu1diff.sh` compare avec le modèle exact ; ajouter des étiquettes d'entrée à un programme prouvé a un jour re-segmenté son timing, d'où `--baseline`.

### Exemple détaillé : Yu Yu Hakusho Forever (SLPS-25499)

| Fait | Valeur |
|---|---|
| Disque | 98 fichiers ; ELF principal de 2,213,936 B, pas d'overlay ; 15 modules d'E/S, dont cinq identiques à l'octet près à ceux d'Ultimate Ninja 5 |
| Recensement | 442,660 instructions, 0 inconnue ; 7,013 fonctions ; 168 stubs de syscalls ; deux îlots — un patch du noyau (non lifté) et une table d'initialiseurs statiques de 159 entrées (liftée) |
| Premier lifting | 8,013 fonctions, 461,694 instructions, 45,231 entrées de répartition, 0 non prise en charge ; second lifting identique à l'octet près |
| Unités vectorielles | 20 chaînes de téléversement ; sur la candidate finale, 1,590 programmes VU1 sur 1,590 et 3 programmes VU0 sur 3 liés, 0 échec de recherche |
| Nouveau matériel | Le FIFO mémoire du contrôleur DMA ; VU0 exécutée dans le mode flottant VU sous forme de ligne propre au jeu |
| Matinée de mise en route | Un cœur de développement a chargé l'état de sélection des personnages avec 0 trap à 08:30 ; le premier match en ligne via le lanceur a eu lieu vers 12:17 le même jour |

*Section 06 · Exécutions reproductibles*

## Parcours de manette, états sauvegardés et déterminisme

Une mise en route est une boucle de la même exécution, répétée de nombreuses fois. Un **parcours de manette** joue le jeu du démarrage au combat sans les mains ; un **état sauvegardé** saute les minutes qui précèdent ; une **empreinte** prouve que deux exécutions ont fait la même chose. Chaque hôte lit un format de script simple.

| Console | Format de script | Exemple |
|---|---|---|
| [PS2] | `<frame> <buttons hex, active-low> [LX LY RX RY]` ; une ligne s'applique à partir de son image ; la valeur analogique 80 est le centre | `900 ffbf` (Croix) · `906 ffff` (relâchement) |
| [PSP] | `FIELD BUTTONS [FIELDS_HELD=6] [LX LY]` ; noms ou hexadécimal ; `+N` est relatif | `1200 START` |
| [GameCube] | En ligne de commande, `--input "9:A,12:A,25:START"` en secondes émulées ; plages sous la forme `a-b:BTN` | `--input "9:A,25:START"` |
| [GBA] | `FROM TO KEYS`, images incluses, touches jointes par `+` | `1000 1005 START` |

Un bouton PS2 enfoncé est un bit à 0 : START `0800`, CROSS `0040`, CIRCLE `0020`, DOWN `4000`. Les parcours peuvent être enregistrés en jeu réel dans un build de développement et rejoués trame pour trame depuis le démarrage. Après le chargement d'un état, l'hôte saute les lignes déjà appliquées, si bien qu'un même script sert à la fois pour une exécution depuis le démarrage et pour une exécution depuis un état.

### Les quatre commandes de toute mise en route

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

Une ligne d'image porte le hash de la RAM, le scratchpad, l'état des unités vectorielles, les compteurs de draws et de transferts, et le nombre de traps. L'hôte PSP affiche une empreinte finale et a besoin de `--rtc-base fixed`, car son horloge par défaut est l'horloge murale. Les hôtes de publication rejettent purement et simplement les options de test.

> **Les vieux états portent de vieux bugs**
>
> Un état capturé avec un cœur antérieur rejoue la mémoire de ce cœur. Lors de la vérification finale, régénérez chaque état depuis le démarrage avec l'hôte et le cœur exacts que vous prouvez, et indiquez dans le rapport si une exécution est partie du démarrage ou d'un état.

*Section 07 · Preuve*

## Ce qui compte comme premier combat, et sauvegardes du premier lancement

**Un premier combat, c'est.** - un vrai combat, pas un menu, un logo ou une démo automatique ;
- tenu pendant des minutes et arrêté proprement ;
- zéro import non implémenté et zéro draw non pris en charge dans le rapport ;
- regardé : une personne confirme que l'image est un vrai combat en 3D avant que le contrôle ne l'enregistre ;
- enfin, lancé via le vrai lanceur sur le vrai build — les exécutions sans affichage ne sont que des vérifications de développement.

**Sauvegardes du premier lancement.** 1. Partez d'une carte vide.
2. Jouez jusqu'à ce que le jeu écrive sa sauvegarde.
3. Un second lancement doit la charger.
4. Seulement ensuite, essayez une sauvegarde fournie — et mesurez-la d'abord.

Un service de sauvegarde copie ce qui tient et renvoie un succès, si bien qu'un mauvais fichier ressemble à un chargement. La sauvegarde fournie pour Bleach faisait 147,472 B à 7.999 bits par octet : une sauvegarde de console chiffrée. La propre sauvegarde du jeu faisait 147,456 B et s'est rechargée.

| Console | Support de sauvegarde que l'hôte donne au jeu |
|---|---|
| [GameCube] | Une image brute de carte de 16-Mbit, au niveau octet de l'interface de carte ; une carte par jeu |
| [GBA] | La sauvegarde sur pile de la puce et de la taille exactes, choisie par une ligne propre au jeu (EEPROM, SRAM ou Flash avec son identifiant) |
| [PSP] | Un dossier `SAVEDATA/<ID>/<slot>/` ; un dossier qui ne contient qu'un fichier de paramètres chiffré est refusé |
| [PS2] | Une carte-dossier avec `port0/` ; un dossier graine nommé exactement comme la vraie sauvegarde y est copié, sauf si la carte le contient déjà |

Le contrôle de combat PS2 lie tout cela à un seul cœur : il consigne le hash du cœur, refuse une exécution comportant le moindre trap ou arrêt explicite, refuse un dossier de sauvegarde qui n'est pas le vrai dossier du jeu, et exige un `fight.ok` écrit seulement après que quelqu'un a regardé le combat. Il figure à la section 10.

*Section 08 · Manuel de survie*

## Pièges qui ont coûté de vraies heures

Chaque ligne ci-dessous est arrivée sur un portage publié. Le correctif est la règle que nous suivons désormais.

- **1. Un codec décidé d'après un nombre de fichiers** *(PSP · Bleach)* 47 flux musicaux ont été pris pour le format audio le plus récent, et une décision a été prise sur cette base ; l'outil de besoin a indiqué le format simple 45 minutes plus tard. Interrogez l'outil, qui lit à la fois le code et les données.

- **2. L'outil de besoin ne regardait jamais dans les archives** *(PSP · Gundam)* Les cinématiques se trouvaient dans une archive, si bien que le jeu a été publié sans son composant audio et que les builds de bureau s'arrêtaient au lancement d'une cinématique. L'outil examine désormais chaque fichier.

- **3. Une sauvegarde chiffrée comptée comme chargée** *(PSP · Bleach)* Le service a copié ce qui tenait et a renvoyé un succès. Mesurez d'abord la taille et l'entropie ; créez la sauvegarde fournie en jouant.

- **4. Une règle partagée a cassé quatre jeux plus anciens** *(PSP · Gundam)* Une barrière de préchargement du pack entier fermait les jeux PSP plus anciens quand leurs packs étaient liés. Un nouveau comportement est sélectionné à un seul endroit par identifiant de jeu, et on joue aux jeux publiés après chaque modification partagée.

- **5. Le lifting a manqué de mémoire** *(PSP · Gundam)* 56,771 fonctions ne tenaient pas dans environ 8 GB. `lift.py --stream-emit` écrit le C via un spool sur disque ; la sortie reste identique à l'octet près.

- **6. Une interruption activée dans une boucle n'était jamais prise** *(GameCube · Budokai)* La boucle audio réactivait les interruptions en milieu de tranche, chaque tranche se terminait avec les interruptions désactivées, et le jeu tombait en livelock. L'étage EE sort vers le répartiteur quand une interruption est en attente.

- **7. Vingt et un millions de fautes de registre au démarrage** *(GameCube · Budokai)* Les registres matériels étaient atteints par le chemin des fautes. Un profil de fautes pilote l'étage MMIO d'abord, jusqu'à zéro faute.

- **8. Des plages non couvertes qu'aucune passe ne pouvait cibler** *(GameCube · Budokai 2)* Un scanner heuristique a fusionné 111 fonctions en 29 blocs. La découverte trouve désormais chaque plage et indique sa concordance avec une carte de vérité.

- **9. Une disposition d'état sauvegardé décalée de 0x60 octets** *(GameCube · les trois)* Une seule définition provisoire a déplacé une section ; les rejeux ont divergé sur 870 des 6,912 images, et le contrôle l'a manqué parce qu'il testait l'ancien binaire. Une vérification de disposition s'exécute désormais, et le contrôle vise le binaire testé.

- **10. Démarrer depuis l'état de saut d'intro d'un émulateur** *(GBA · Supersonic Warriors)* Un registre DMA restait positionné, la table des interruptions était encore vide au premier VBlank, et le jeu a sauté à l'adresse 0. Capturez le vrai état de passation.

- **11. Un second programme décompressé en RAM** *(GBA · Sonic Advance)* Tiny Chao Garden est décompressé en RAM et réutilise les adresses du jeu principal, si bien que la découverte l'a mal lu. Déclarez-le avec `LZ77_IMAGES` et vérifiez la graine.

- **12. Les parcours scriptés manquent du code** *(GBA · Kirby)* Du code de menu atteint seulement en jouant à la main a arrêté le cœur. Les graines de marche aléatoire de `agb_input_walk.py` le trouvent avant les joueurs.

- **13. La taille de sauvegarde donnée dans le brief était fausse** *(GBA · Supersonic Warriors)* L'EEPROM faisait 512 octets, pas 8 KB, et chaque bloc est stocké à l'envers. Mesurez la puce sur l'oracle.

- **14. Écran noir : les écritures du timer allaient en RAM** *(PS2 · Ultimate Ninja 5)* Le timer 2 était écrit via le miroir du segment noyau, si bien que l'ordonnanceur restait en attente pour toujours. `--io-kseg1` ; le jeu suivant l'a repris dès la réception.

- **15. Des cibles de saut redécouvertes sur six rebuilds** *(PS2 · Yu Yu Hakusho)* Une tentative de nuit a débogué les blocages d'unité vectorielle un par un et a été annulée. `vu1jrscan.sh` les trouve tous en une passe, et les indicateurs de timing du jeu modèle passent en premier.

- **16. « Zéro trap » sur une exécution qui n'a jamais atteint de combat** *(PS2 · 1.8)* Le dossier de sauvegarde avait le mauvais nom, si bien que le parcours n'a jamais quitté les menus. Le contrôle de combat refuse désormais tout dossier autre que la vraie sauvegarde du jeu.

*Section 09 · Apportez votre propre lifter*

## Ce que vous pouvez copier tout de suite

Les scripts de réception, les rejeux déterministes de scripts de manette, les boucles de relifting automatisées, les tables d'isolation HLE par jeu et les contrôles binaires (`core_gate.py` / `fight_gate.py`) ne se soucient pas du lifter qui a émis le C. Vous pourriez entourer un lifter open source comme PS2Recomp, N64Recomp ou XenonRecomp de ces mêmes garde-fous et éviter d'emblée 90% des maux de tête habituels de la mise en route.

**La réception avant tout lifting.** `new_port.sh`, `agb_intake.py`, `psp_intake.py` et le modèle de réception PS2 lisent le disque ou la cartouche, en calculent le hash, listent chaque fichier et chaque conteneur, et ne décident rien. Pointez-les d'abord sur votre jeu ; ils ne font que lire.

**Rejeux déterministes de scripts de manette.** Un fichier de parcours, un état sauvegardé à une image fixe et une empreinte par image. Deux exécutions sur des cartes neuves doivent afficher les mêmes lignes d'image ; quand ce n'est pas le cas, votre lifter ou votre runtime a un bug non déterministe, et vous connaissez l'image où il a commencé.

**Boucles de relifting automatisées.** `relift_native.sh` et `relift_loop.sh` transforment chaque arrêt "missing translation" ou "no entry" en nouvelle graine et re-liftent, et s'arrêtent sur tout ce qu'ils ne savent pas expliquer. Tout lifter qui accepte des points d'entrée supplémentaires s'insère dans cette boucle.

**Tables d'isolation HLE par jeu.** Les appels que seul le nouveau jeu fait vont dans sa propre table, enregistrée derrière son identifiant de jeu en une seule ligne (`sys_ext23.c` et son enregistrement). Vos jeux publiés ne passent jamais par les réponses d'un nouveau jeu.

**Contrôles binaires.** `core_gate.py` refuse de compiler un cœur qui enfreint les règles, avant et après l'édition de liens : chaque bloc d'unité vectorielle couvert, aucun symbole d'interpréteur. `fight_gate.py` lie une preuve de combat — zéro trap, la vraie sauvegarde du jeu, un combat que quelqu'un a regardé — au hash exact du cœur.

**Ce que vous apportez encore.** Le lifter lui-même, un runtime qui répond au matériel de votre console, et le chemin du moteur de rendu. Les garde-fous ci-dessus vous disent, tôt et clairement, où chacun d'eux se trompe.

*Section 10 · Code complet et réutilisable de la boîte à outils Nimbus*

## Code de référence réutilisable (ligne par ligne, dans l'ordre du parcours)

Chaque listing est un fichier complet du Nimbus Lifter tel que l'utilisent les portages publiés, sauf l'extrait de script de manette, qui reprend trois fonctions entières de l'hôte PS2. Les commentaires qui nommaient des relecteurs internes ou des dossiers de travail ont été raccourcis ; aucune ligne de code n'a été modifiée. Les chemins sont relatifs au dossier de l'outil ou à l'arborescence des sources.

**Listing — 1. tools/nimbus-lifter-gc/recomp/frontend/rel.py — Le lecteur de modules REL** (Python 3 · 131 lignes)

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

**Listing — 2. tools/nimbus-lifter-gc/recomp/frontend/dol.py — Le lecteur de DOL** (Python 3 · 67 lignes)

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

**Listing — 3. tools/nimbus-lifter-gc/chain/stage_ee.py — Rendre la main au répartiteur sur une interruption en attente** (Python 3 · 68 lignes)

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

**Listing — 4. tools/nimbus-lifter-gba/agb_intake.py — Réception d'une cartouche non fiable** (Python 3 · 166 lignes)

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

**Listing — 5. tools/nimbus-lifter-gba/build_native_core.sh — Un cœur natif à partir des entrées enregistrées** (Bash · 69 lignes)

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

**Listing — 6. tools/nimbus-lifter-gba/relift_native.sh — La boucle de relifting** (Bash · 38 lignes)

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

**Listing — 7. tools/nimbus-lifter-psp/imports_report.py — Le rapport des imports** (Python 3 · 62 lignes)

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

**Listing — 8. tools/nimbus-lifter-psp/games.py — Les champs du lifter propres à chaque jeu** (Python 3 · 31 lignes)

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

**Listing — 9. runtime/nimbus-psp-hle/src/sys/sys_ext23.c — La table système propre à un jeu** (C · 45 lignes)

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

**Listing — 10. host-n6/nimbushost_psp_machine.c line 700 — L'enregistrer derrière l'identifiant du jeu** (C · 1 lignes)

```c
  if (is_bleach) { m->tables[n] = nimbus_psp_sys_ext23_hle(); m->table_names[n++] = "sys-ext(2.3)"; }   /* 2.3: NIDs only NPHG00087 imports */
```

**Listing — 11. tools/product/games/SLUS21678/tools/intake.py — Modèle de réception du disque** (Python 3 · 121 lignes)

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

**Listing — 12. tools/nimbus-lifter-ps2/elfmpg.py — Trouver les chaînes de téléversement des unités vectorielles** (Python 3 · 29 lignes)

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

**Listing — 13. tools/nimbus-lifter-ps2/mkstatic_entries.py — La couverture statique des unités vectorielles** (Python 3 · 66 lignes)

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

**Listing — 14. tools/nimbus-lifter-ps2/core_gate.py — Le contrôle des cœurs** (Python 3 · 100 lignes)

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

**Listing — 15. host-n6/nimbushost-ps2.c lines 220–267 — Le lecteur de scripts de manette** (C · 48 lignes)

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

**Listing — 16. tools/nimbus-lifter-ps2/fight_gate.py — Une preuve de combat liée à un seul cœur** (Python 3 · 46 lignes)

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

<!-- Chapitre 4: Accélérer un cœur lifté -->

*Chapitre 4 · Nimbus Lifter*

# Accélérer un cœur lifté

Un cœur lifté qui tient un combat est correct, pas rapide. Ce chapitre montre comment nos cœurs ont été rendus rapides sans perdre un seul bit d'exactitude. Mesurez d'abord, corrigez l'architecture, ajoutez des chemins rapides dans le Nimbus Lifter, écrivez des natifs à la main là où le profil l'indique, et terminez par PGO et BOLT. Le fil conducteur est C19B, le cœur GameCube qui a fixé la norme pour les 23 autres.

GameCube · C19B · Game Boy Advance · PSP · PlayStation 2 · Chiffres avant/après tirés des portages publiés · Code de référence réutilisable inclus

*Section 01 · Principes d'ingénierie fondamentaux*

## Mesurez avant de toucher à quoi que ce soit

Chaque levier de ce chapitre a été conservé ou abandonné sur la foi d'un chiffre, et ce chiffre obéit à des règles. Cinq choses sont mesurées, et chacune a un rôle.

| Mesure | Ce qu'elle décide | Comment |
|---|---|---|
| **Fps de jeu non plafonnés** | Si une modification est conservée | Cadencement désactivé, réglages appariés, A/B contre le build d'avant la modification |
| **Fps stables (cadencés)** | Si elle entre dans une publication | Via le vrai lanceur, plafonnés ; ils doivent tenir la fréquence d'origine du jeu |
| **Pics et creux** | Si la sensation est bonne | Série de fps par seconde : moyenne, p95, plus basse seconde complète, pic, et le 1% low (1000 / p99 de l'intervalle entre images) |
| **Temps d'image** | Si la moyenne ment | p50, p99, max, et chaque image hors budget (16.7 ms à 60, 33.3 ms à 30) listée avec son instant |
| **Où va le temps** | Ce qu'il faut changer ensuite — jamais le verdict | GPU par passe et CPU par thread, dans une exécution de développement séparée |

> **Règles pour un chiffre fiable**
>
> 1. **Combats soutenus uniquement.** Jamais de menus, de logos ni de démos d'attraction. Rapportez la moyenne de fenêtres de 300 images, jamais un pic.
> 2. **A/B apparié.** Même replay, même échelle, même pack, horloge épinglée et même taille réelle en pixels de la swapchain ; vérifiez la ligne de taille du framebuffer du moteur de rendu dans les deux exécutions.
> 3. **Alternez A B B A**, laissez refroidir entre les bras, changez un seul levier à la fois, et rien d'autre de lourd sur la machine chronométrée.
> 4. **Des fps de jeu, pas des pourcentages de vitesse.** Comparez d'abord les instructions par image, cœur simple contre cœur simple ; des écarts de fps en direct inférieurs à environ 5% ne sont pas des résultats.
> 5. **Le profilage est retiré à la compilation de ce que vous chronométrez.** Sur Gundam vs. Gundam, le profilage coûtait 174 contre 187 fps à 1x.
> 6. **Gardez le dernier meilleur résultat prouvé.** Un levier qui ne le bat pas n'est pas conservé, aussi astucieux soit-il.

```bash
# the guided runner: uncapped, paced and instrumented legs in order, with an A1 B1 B2 A2 array
tools/nimbus-bench/perf_pass/perf_pass.sh run PLAN.json

# the canonical stats (1% low, nearest-rank p95, full-second buckets, over-budget list)
tools/releases/2.4/perf66.py

# Android fight: fps per 300 frames, GPU ms, clocks and temperature
SER=... SCALE=2 PACK=1 tools/android/device_fight.sh TAG GAME PAD STOP_FIELD
```

> **Un vrai piège : moins d'instructions, moins de fps**
>
> C19B a retiré 8.7–9.3% des instructions par image du thread CPU par rapport à C18B. Pourtant, sa moyenne de fps sur une exécution de 30 secondes était de 300.6 contre 326.2, sur un portable à 88–97 °C ; son p95 et son pic étaient plus élevés. C'est la chaleur, et non le code, qui a fixé la moyenne. Voilà pourquoi les règles ci-dessus existent.

*Section 02 · L'échelle*

## L'ordre du travail

L'architecture d'abord, les cœurs finaux en dernier. Les gros gains n'ont presque jamais été des passes du compilateur : c'étaient une tempête de verrous, un chemin de textures, un masque de framebuffer, une passe du moteur de rendu qui faisait deux fois le travail. Le travail sur le compilateur vient une fois ces points corrigés, et PGO et BOLT viennent en dernier parce qu'ils figent le code exact sur lequel ils ont été entraînés.

*Figure 1 — L'échelle. Chaque échelon conserve les empreintes d'image de l'échelon inférieur, sinon il n'est pas conservé.*

> Libellés du schéma: L'ÉCHELLE DE VITESSE · CHAQUE ÉCHELON PROUVÉ EXACT AVANT LE SUIVANT · 01 · MESURER · A/B non plafonné · sur combat soutenu · 02 · ARCHITECTURE · Runtime, rendu, · verrous, allègement · 03 · VOIES RAPIDES · Dans Nimbus Lifter · et le rendu · 04 · NATIFS MANUELS · Fonctions chaudes, · test de différence · 05 · PGO · Entraînée sur replays · à empreintes fixées · 06 · BOLT · Sur le build PGO, · tables vérifiées · PGO et BOLT exigent une architecture gelée : la chaîne de publication ne les lance qu'avec une confirmation explicite du gel de l'architecture.

### D'où sont vraiment venus les gros gains

| Jeu | Levier | Avant → après | Nature |
|---|---|---|---|
| [PS2] Super DBZ | Un masque de framebuffer de 1 bit traité comme une absence de masque | Combat sur RP5 d'environ 6 → 60 fps ; rendu 167 → 6.38 ms | Moteur de rendu |
| [PS2] Infinite World | Test stencil d'alpha de destination + mélange exact | Passes d'ombre 502 → environ 32 par image ; portable 30 → 58 fps à 1x | Moteur de rendu |
| [PS2] Infinite World | Correction de la jonction du worker graphique (tempête de verrous) | Temps console par image sur RP5 −11 à −21% | Runtime |
| [PS2] Tenkaichi 3 | Chemin allégé des données d'image | 2,326 → 449 KB par trame ; 97.6 → 232.6 fps à 2x | Runtime |
| [PS2] Ultimate Ninja 5 | Cinq leviers du moteur de rendu et de VU1 | Portable 63 / 53 / 41 → 130 / 111 / 70 fps à 1x / 2x / 3x | Moteur de rendu + lifter |
| [PSP] Ridge Racer 2 | Une seule passe dual-source au lieu de deux | Fenêtre RP5 à 12 voitures 124.5 → 195 fps | Moteur de rendu |
| [GBA] Supersonic Warriors | Temps des périphériques paresseux (46k appels d'avance par image) | Parcours Story 14.5 → 10.7 s ; environ 400 fps pour une seule console | Hôte |
| [GC] Sagas | GX direct au lieu d'une FIFO | Le travail de la FIFO représentait 14.5% du thread CPU | Architecture |
| Pour comparaison | PGO + BOLT | Ridge Racer 2 : −3.7% / −6.4% de CPU par trame sous Linux ; Tenkaichi 3 sur RP5 : aucun gain mesurable (limité par le GPU) | Compilateur |

*Section 03 · GameCube · La référence*

## La référence : C19B, échelon par échelon

C19B est le cœur de Sagas auquel tous les autres cœurs ont été comparés. C'est une bibliothèque native x86-64 que l'hôte charge à la place du CPU de la console : 9,969 fonctions invitées, 155 MB après BOLT. Budokai et Budokai 2 suivent la même recette. Chaque échelon ci-dessous n'a été conservé qu'une fois que les replays correspondaient aux hashs RAM de référence.

| Échelon | Ce qu'il fait | Mesuré |
|---|---|---|
| **Premier cœur simple** | Une fonction C par fonction invitée, rien d'autre | 57 fps non plafonnés à 1x |
| **Générateur de code** | Registres invités dans des variables locales C, budgets de boucle, champ de condition 0 dans sa propre variable locale, écritures gather-pipe groupées ; 42,089 appels rendus directs | Environ 413% du temps réel |
| **Passes d'en-tête** | `fpfast`, `f32bits`, une garde FMA pour les cas d'égalité, le compteur de cycles dans un registre (`dcreg`), une garde en ligne | `fpfast` seul −3.1% de cycles ; tous ensemble −8.3% de cycles, −4.6% d'instructions, −38.7% d'échecs du cache d'instructions ; C17 : 297 fps à 1x, 165.7 à 5x |
| **Deux natifs écrits à la main** | Fonctions chaudes réécrites, testées par différence (section 07) | −9.7% de cycles, −10.5% d'instructions |
| **MMIO d'abord** | Registres matériels atteints directement au lieu de passer par le chemin des fautes, guidé par un profil des fautes | Budokai : 21,265,451 fautes au démarrage → 0 |
| **GX direct** | Les écritures GX deviennent des enregistrements typés sur un anneau de 32 MiB ; aucun décodeur FIFO dans le moteur de rendu | C18B : 346 fps à 1x, 185 à 5x |
| **Thunks d'appel** | Une petite fonction par fonction appelée ; un site d'appel passe d'environ 200 octets à environ 15 | −3.1 à −5.5% d'instructions par image |
| **Fastmem nu** | Chargements et écritures invités sans branchement par accès ; un échec déclenche une faute et l'hôte exécute l'accès sur le modèle matériel | Texte du cœur 164.7 → 103.3 MB (−37.3%) ; conservé comme base plus légère, pas pour les fps |
| **Recette finale de C19B** | Clang `-O2`, x86-64-v3, ThinLTO, IR PGO seule sur 17 profils de replay, BOLT à partir de 15 replays échantillonnés (ext-tsp, cdsort, séparation chaud/froid, ICF ; tables de sauts : 0 à risque, 0 cassée) | 301–317 fps à 1x, 172 à 5x (C15B : environ 185 et 98) |

**Pourquoi -O2, et pourquoi IR PGO seule.** Par rapport à la recette précédente, `-O2` a remplacé `-O3`, et les profils IR seuls ont battu les profils IR plus sensibles au contexte avant BOLT. Tout l'entraînement provient de replays exacts, si bien qu'aucun joueur n'est nécessaire. La contraction en virgule flottante est désactivée et il n'y a pas de fast-math : l'exactitude est le contrat.

**À l'exécution.** L'hôte place le code du cœur sur des pages de 2 MiB et épingle le thread CPU sur un cœur rapide, en écartant les autres threads. Les interruptions ne sont prises qu'aux frontières de dispatch, et les boucles d'inactivité sont sautées grâce à un `idle_pc` propre à chaque jeu. Sur Arrival à 1x, le thread CPU est le plus chargé ; à 5x, c'est le GPU qui fixe la limite.

```bash
# the chain stages that produced C19B live in the GameCube front end of the Nimbus Lifter
tools/nimbus-lifter-gc/chain/stage_b.py      # code generator (cg/ passes: regalloc, loopbudget, cr0, gpbatch, callproto ...)
tools/nimbus-lifter-gc/chain/stage_d.py      # header passes (fpfast, fmatie, f32bits, dcreg, inlguard)
tools/nimbus-lifter-gc/chain/stage_cg12.py   # MMIO-first, fed by fm_profile.py from a NIMBUS_FM_DIAG=1 run
tools/nimbus-lifter-gc/chain/stage_f.py      # call thunks
tools/nimbus-lifter-gc/chain/release_game.sh # release recipe: PGO, BOLT, gates
```

*Section 04 · Game Boy Advance*

## Game Boy Advance

Le CPU de la GBA est petit, donc le lifter comptait moins que l'hôte et le compositeur. La première sonde passait 99.86% de son temps dans un seul switch de dispatch, environ 235 µs par instruction invitée, et un seul fichier en -O0 demandait 6.9 GB pour être compilé.

| Levier | Où | Mesuré |
|---|---|---|
| **Build découpé** | `agb_native_recomp.py --block-size 64`, puis `agb_native_split_tu.py` (32 blocs par unité) | Build en 53 s à environ 200 MB par processus au lieu d'un seul fichier de 6.9 GB |
| **Cœur final en -O2** | Options de build | Taiketsu 113 → 131 fps sur une seule console ; Supersonic Warriors : empreintes identiques et pas plus rapide sur x86 |
| **Temps des périphériques paresseux** | Hôte : les périphériques avancent à la demande au lieu de 46k appels par image | Parcours Story 14.5 → 10.7 s ; parcours link 62 → 43 s ; environ 400 fps pour une seule console, environ 306 sur le RP5 |
| **Chemins rapides de l'hôte** | Taiketsu exécute 2.74x plus d'instructions par image que Supersonic Warriors | ×1.061, puis ×1.077 ; 153.1 fps pour un combat à un joueur |
| **Paire multithread** | Deux consoles sur deux threads (`NIMBUS_AGB_PAIR_THREADS=0` rétablit un seul thread) | 76.8 → 123.9 fps rendus à 8x ; 10 exécutions sur 10 identiques, aucun signalement de concurrence |
| **Le compositeur résout une seule fois** | Moteur de rendu : résolution à 1x, échantillonnage à Nx | RP5 à 8x : 32 → 109–118 fps ; combats après six étapes 47–50 → 133–162 fps |

Chaque niveau doit donner les mêmes empreintes par région mémoire (`agb_digest_compare.py`), et les modifications partagées sont à nouveau prouvées sur l'empreinte de Supersonic Warriors avant d'être intégrées.

*Section 05 · PSP*

## PSP

| Levier | Jeu | Mesuré |
|---|---|---|
| **Ignorer les présentations répétées ; arrondir les copies de tampon à 4 KiB** | Tag Team | Environ +30% ; soumission 4.4 → 1.6 ms ; portable en 6x 145 / 40 (1% low) → 299 / 89–92 fps |
| **PGO du cœur + réglages de l'allocateur Android** | Tag Team | RP5 337 → 494 trames/s (+46%), surtout grâce à l'allocateur ; PGO seule 1.5–6% |
| **Cache de registres et déplacements vectoriels en ligne** | Tous les jeux PSP (par défaut dans `tools/nimbus-lifter-psp` ; `--no-reg-cache`, `--no-vfpu-inline` les désactivent) | Conçus pour les plus de 10,500 sites d'appel d'assistants dans le code lifté ; aucun chiffre de fps isolé n'a été relevé |
| **Une seule passe dual-source** | Ridge Racer 2 | RP5 124.5 → 195 fps ; fenêtre la plus faible 38–42 → 147 ; empreinte finale inchangée |
| **Capture et profilage retirés à la compilation** | Gundam vs. Gundam | 174 → 187 fps à 1x, 182 → 191 à 4x |
| **PGO + BOLT** | Ridge Racer 2 | CPU par trame −3.7% / −6.4% sous Linux, −2.5% / −3.0% sous Windows (PGO seule), −1.6% / −0.8% sur arm64 |

*Section 06 · PlayStation 2*

## PlayStation 2

Sur PS2, les unités vectorielles et le chemin graphique dominent. Le frontal PS2 du Nimbus Lifter oblige chaque option activable à prouver que, lorsqu'elle est absente, sa sortie reste identique à l'octet près.

| Levier | Jeu | Mesuré |
|---|---|---|
| **Pliages au lifting** — opérations VU0 macro et MMI en ligne, FlushCache en ligne, appels système autorisés sans étiquettes de reprise | Infinite World | 81.45 → 62.35 ms par image de combat, empreintes identiques |
| **Générateur VU1 natif** — `vu1native.py`, drapeaux SIMD sans branchement | Infinite World | Worker 5,619 → 1,087 ms par 300 images ; du démarrage au combat 424 → 129 s |
| **Natifs VU0 écrits à la main** — `lift.py --hand` | Tenkaichi 3 | 28 routines de 4.00% → 1.00% des échantillons ; thread EE −18% ; transformation sur RP5 87.79 → 22.89 ns |
| **Forme rapide VU1** — `vu1native.py --fast` avec `vu1_fast.h` | Tenkaichi 3 | Thread VU1 27.5% → 11.7% d'un cœur ; RP5 par exécution 964 → 391 ns |
| **Saut des boucles d'attente** — `lift.py --spin-skip HEAD:BRANCH` | Yu Yu Hakusho | Temps réel du parcours de combat 223 → 101 s ; série d'empreintes 130 / 130 égales |
| **PGO + BOLT** | Tenkaichi 3 sur RP5 | 4.695 / 4.654 → 4.613 (PGO) → 4.645 / 4.667 ms (BOLT) : aucun gain mesurable, l'appareil est limité par le GPU |

> **Comment les leviers PS2 sont prouvés**
>
> `vu1diff.sh` vérifie le VU1 natif par rapport au modèle exact (6,000 exécutions Infinite World sur 6,000 identiques). `vu1same.sh` compare au bit près : tout l'état VU1, toute la mémoire de données, chaque kick et chaque trap (forme rapide de Tenkaichi 3 : 3,000 et 9,282 exécutions, 0 différence). Le fuzzing tourne aussi sur arm64, et le flux de paquets GS d'un combat entier est comparé par hash. Le contrôle du cœur et le contrôle du combat du chapitre 3 s'appliquent toujours à chaque cœur plus rapide.

*Section 07 · Natifs écrits à la main*

## Natifs écrits à la main, prouvés exacts

Un natif écrit à la main remplace, par du code rédigé par un humain, une fonction liftée chaude. Il ne vaut la peine d'être écrit que là où le profil situe le temps : sur Tenkaichi 3, le code lifté représentait 7.83% du temps CPU, et le mieux qu'un remplacement pouvait atteindre était 1.87%.

**Exact sur une région déclarée, refus ailleurs.** Un natif lié avec `lift.py --hand` renvoie 1 quand il s'est exécuté et 0 quand il a refusé ; sur 0, son jumeau lifté s'exécute. Un natif peut donc ne couvrir que le cas courant sans jamais être faux.

**Le test de différence.** `hy_diff` exécute le natif et le code lifté côte à côte et compare au bit près les 1,312 octets de contexte et chaque page mémoire touchée, les pages non touchées étant rendues inaccessibles. Les réécritures GameCube passent 2,000 cas avec deux graines ; `f32bits` a été testé sur les 232 entrées.

**Prouvez que le test peut échouer.** `hy_diff_proof.sh` compile des variantes délibérément fausses d'un natif et vérifie que le test de différence les détecte. Un test qui n'a jamais échoué ne prouve rien.

**Prouvez que c'est optionnel.** `hy_regress.sh` relifte les jeux publiés et compare les hashs de leurs sources ; ajouter un natif à un jeu ne change donc, de façon prouvée, la sortie d'aucun autre jeu.

*Section 08 · Derniers échelons*

## PGO et BOLT, en dernier

La PGO indique au compilateur quels chemins sont chauds ; BOLT organise le binaire fini selon l'usage mesuré. Les deux sont liés au code exact sur lequel ils ont été entraînés, ils viennent donc après le gel de tout le reste.

**PGO avec empreintes épinglées.** ```bash
pgo_core.sh train SPLITDIR WORKDIR HOST ISO EXE TOOLS   # -> core.profdata + PGO.txt
pgo_core.sh build SPLITDIR core.profdata OUTDIR -O2
```

Chaque exécution d'entraînement doit reproduire son empreinte attendue, sinon l'entraînement s'arrête. Le build supprime le cœur si le compilateur signale un profil périmé, une discordance de hash ou un changement du flot de contrôle.

**BOLT avec tables de sauts vérifiées.** ```bash
perf record -e cycles:u -c 2000000 -j any,u -t PID
perf2bolt -p perf-N.data -o perf-N.fdata --lite --strict=0 CORE; merge-fdata ...
jt_boundary.py CORE skip-jt.txt
llvm-bolt CORE -o GAME.so -data=perf.fdata -reorder-blocks=ext-tsp \
  -reorder-functions=cdsort -split-functions -split-all-cold -split-eh -icf=1 -skip-funcs=...
jt_boundary.py GAME.so --all   # exit 3 = a broken table: the output is refused
```

> **Prouver qu'un cœur final est vraiment optimisé**
>
> `core_opt.py check GAME PLATFORM CORE` lit BOLT dans le cœur lui-même (sa section de texte d'origine survit au strip) et la PGO dans un relevé écrit au moment du build, qui lie ce cœur exact au profil qui l'a construit. Les cœurs PE Windows ne reçoivent que la PGO. Sur ARM, `arm_check.py` vérifie après BOLT les sauts calculés, les stubs de branchement long et les règles du chargeur.

| Jeu | Étape | Mesuré |
|---|---|---|
| Sagas (GC) | BOLT seul | −5% de cycles du thread CPU ; −7% avec des pages de code de 2 MiB |
| Sagas (GC) | PGO + BOLT (C17 contre C16) | Instructions −9.2% / −9.8% ; fps sur portable dans le bruit ; replay ARM +5.5% RG Slide, +6.5% RP5 |
| Ridge Racer 2 (PSP) | PGO sur 42 exécutions | −3.7% / −6.4% de CPU par trame (Linux) ; BOLT 1.2% plus lent que la PGO seule sur le Slide |
| Tenkaichi 3 (PS2) | PGO + BOLT sur RP5 | Aucun gain mesurable : le cœur représente environ 4.7 des 33 ms |

Un résultat neutre est tout de même conservé : sur les consoles portables, la même image pour moins de CPU signifie moins de chaleur et moins de batterie, donc l'efficacité est gardée même quand les fps sont plafonnés.

*Section 09 · Manuel de survie*

## Pièges qui ont coûté de vraies heures

- **1. Des cœurs finaux avant que l'architecture soit arrêtée** *(PS2 · Tenkaichi 3)* Des cœurs PGO et BOLT ont été signés, puis on a découvert qu'il leur manquait les hooks de vue par joueur. Les deux passes, une candidate et des heures de tests ont été jetées. PGO et BOLT exigent désormais une confirmation explicite du gel de l'architecture.

- **2. Une table de sauts BOLT vers du remplissage** *(GC · Sagas)* BOLT a lu une entrée qui visait le fragment froid adjacent d'une fonction comme une « fin de fonction » et l'a laissée pointer vers du remplissage ; le cœur plantait vers la trame 6,040. `jt_boundary.py` ignore maintenant ces fonctions et refuse une sortie cassée.

- **3. BOLT a cassé un saut calculé ARM** *(PSP · Ridge Racer 2)* La première sortie BOLT arm64 a déplacé une fonction à saut calculé. `arm_check.py` l'a détecté ; un cœur ultérieur a réussi 88 exécutions de contrôle sur 88.

- **4. Une PGO entraînée sur une seule scène** *(PSP · Gundam vs. Gundam)* Seules 3.2% des fonctions étaient profilées. Après un nouvel entraînement sur un combat de 18,400 trames depuis le démarrage : 6.1%.

- **5. Un glob a perdu neuf enregistrements sur dix** *(GC · entraînement BOLT)* D'anciens builds ont été déplacés et l'ensemble d'entraînement a rétréci sans que rien ne le signale. Un manifeste explicite des enregistrements arrête maintenant l'exécution s'il en manque un.

- **6. Seize heures d'A/B au lieu de lire le code** *(PS2 · Tenkaichi 3)* La lecture du chemin du moteur de rendu a révélé le chemin allégé qui a fait passer 2x de 97.6 à 232.6 fps. Profilez d'abord, puis choisissez quoi réécrire.

- **7. Des fps cités depuis des menus et des fenêtres non appariées** *(Windows · 2.x)* Un gros chiffre venait de passages de logos et de menus à une autre taille de fenêtre. Combats soutenus uniquement, et vérifiez la ligne de taille du framebuffer.

- **8. Des étiquettes ont re-segmenté le timing VU** *(PS2 · filière VU)* Des étiquettes d'entrée ajoutées à un programme prouvé ont fait diverger 5,346 exécutions sur 42,671 du modèle exact. D'où `vu1native.py --baseline`.

- **9. Correct sur x86, faux sur ARM** *(PS2 · Tenkaichi 3)* Un masque de voies dans la forme rapide VU1 perdait le bit S persistant, uniquement sur NEON. Le fuzzing sur le RP5 l'a trouvé. Lancez aussi chaque test de différence sur arm64.

- **10. La première passe du compteur de cycles n'était pas exacte** *(GC · Sagas)* Les sorties par fall-through perdaient des imputations de cycles et 12 mots de RAM différaient. Synchronisation à la fin de chaque corps, plus un vérificateur statique.

- **11. Un worker audio s'opposait au saut d'inactivité** *(GC · Sagas)* Une échéance de mixage de 4 ms en temps invité a rencontré un saut d'inactivité qui couvre le temps invité d'un seul coup : 41,622 attentes et −9.3% de fps. Le worker reste désactivé.

- **12. Un cœur PGO issu d'un lifting plus ancien** *(PSP · Tag Team)* Il déclenchait un trap dans le menu Customize. Un seul lifting canonique par publication, et le build refuse un profil périmé.

- **13. Un pic de fréquence de présentation pris pour un gain** *(PS2 · 1.8)* Un shader allégé affichait 79.8 / 119.7 fps en pic alors que les moyennes sur toute l'exécution passaient de 60.2 → 57.1. Ce sont les moyennes des fenêtres soutenues qui décident.

- **14. « Sans pack » tournait quand même avec le pack** *(Script de mesure Android)* Les réglages réactivaient un pack lié, si bien que les bras A/B différaient. Le script écrit maintenant explicitement l'interrupteur de désactivation du pack.

*Section 10 · Apportez votre propre lifter*

## Ce que vous pouvez copier tout de suite

Aucun des garde-fous de ce chapitre ne dépend du lifter qui a émis le C. Placez-les autour de tout cœur compilé à partir de C, et le travail d'accélération habituel cesse de casser les jeux.

**La boucle de combat A B B A.** Non plafonnée, appariée, alternée et refroidie, sur un combat soutenu, avec les statistiques de `perf66.py` et sa fonction `timing_stats` (imprimée à la section 11).

**Natif ou refus.** Le contrat « renvoyer 1 ou 0 » des natifs écrits à la main, le test de différence côte à côte, et la preuve par mutants que le test peut échouer.

**PGO épinglée par empreintes.** `pgo_core.sh` : des exécutions d'entraînement qui doivent reproduire leurs empreintes, et un build qui refuse un profil périmé.

**Un BOLT digne de confiance.** `jt_boundary.py` avant et après BOLT, `arm_check.py` sur ARM, et `core_opt.py` pour prouver qu'un cœur final est bien ce qu'il prétend être.

*Section 11 · Code complet et réutilisable de la boîte à outils Nimbus*

## Code de référence réutilisable (ligne par ligne)

Chaque listing est un fichier Nimbus complet, tel que l'utilisent les portages publiés, sauf l'extrait de `perf66.py`, qui est sa fonction `timing_stats` entière. Les commentaires qui nommaient des filières internes, des relecteurs ou des machines ont été raccourcis ; aucune ligne de code n'a été modifiée. Les chemins sont relatifs au dossier de l'outil ou à l'arborescence des sources.

**Listing — 1. tools/releases/2.4/perf66.py lines 150–177 — timing_stats** (Python 3 · 26 lignes)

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

**Listing — 2. tools/nimbus-bench/unc_fps.py — Fps non plafonnés depuis le journal de l'hôte** (Python 3 · 26 lignes)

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

**Listing — 3. tools/nimbus-lifter-gba/agb_native_split_tu.py — Découper le cœur en unités** (Python 3 · 55 lignes)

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

**Listing — 4. games/SLUS21678/natives/vu1/vu1_fast.h — Assistants de la forme rapide VU1** (C · 122 lignes)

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

**Listing — 5. tools/ps2hy/hy_diff_proof.sh — Prouver que le test de différence peut échouer** (Bash · 20 lignes)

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

**Listing — 6. tools/nimbus-lifter-psp/pgo_core.sh — PGO épinglée par empreintes** (Bash · 91 lignes)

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

**Listing — 7. tools/nimbus-bolt/jt_boundary.py — Vérification des tables de sauts BOLT** (Python 3 · 95 lignes)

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

**Listing — 8. tools/releases/2.2/core_opt.py — Prouver qu'un cœur est PGO + BOLT** (Python 3 · 77 lignes)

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

<!-- Chapitre 5: Zéro saccade due aux shaders -->

*Chapitre 5 · Moteur de rendu*

# Zéro saccade due aux shaders

Un portage natif qui accroche chaque fois qu'un nouvel effet apparaît donne une pire impression qu'un émulateur. Notre règle est simple : chaque pipeline GPU dont un jeu peut avoir besoin est construit avant l'image 1, et en construire un après provoque volontairement un plantage. Ce chapitre montre comment cette règle tient sur quatre consoles et trois sortes de GPU : des ensembles de démarrage indépendants du contenu, des lignes de shader rapides, une passe unique de première ouverture, une récolte sur quatre appareils, et la preuve qu'un jeu publié ne compile rien en cours de jeu.

Desktop · état par draw · Adreno · mélange fixe · Mali · sans double source · PS2 · PSP · GBA · Chiffres issus des portages publiés · Avec code de référence réutilisable

*Section 01 · Principes d'ingénierie fondamentaux*

## La règle : rien ne compile après le démarrage

Sur une console portable, construire un seul pipeline GPU coûte bien plus qu'une image. Sur le RP5, la construction d'un pipeline d'état seul a pris 118–150 ms, pour un budget d'image de 16.7 ms. Construisez-en trois pendant un combat, et le joueur le voit. Mettre en cache après coup ne règle rien, car c'est justement la première fois qui fait mal.

Chaque pipeline et chaque module de shader dont un jeu peut avoir besoin est donc construit au démarrage, avant l'image 1. Le moteur de rendu appelle ensuite `lock()`. À partir de ce moment, toute création affiche sa clé et appelle `abort()`. Il n'existe aucun chemin de repli qui compilerait discrètement avant de continuer : un état manquant est un bug à corriger avant la publication, pas un à-coup que les joueurs découvriront.

```bash
[pipes] LOCKED: 284 pipelines and 4 shader modules built at boot; any later creation aborts
[pipes] FATAL: pipeline creation after the boot lock (...). Nothing may compile after boot: this state is missing from the boot precompile set. Aborting.
```

| Jeu | Avant le verrou | Après |
|---|---|---|
| [PSP] Ridge Racer 2 | 37 pipelines construits en pleine course sur le RP5, dont 10 bloquants pendant 118–150 ms ; un premier lancement sans manifeste en a créé 130 pendant une course | 0 après le verrou |
| [PS2] Infinite World | 75 pipelines créés pendant un combat, 3.7 s au total, 149.5 ms au pire | 0 |
| [PS2] Ultimate Ninja 5 | 17 créations en cours de jeu | 0, avec ses propres lignes |

*Figure 1 — Les quatre moments qui gardent un jeu sans saccade.*

> Libellés du schéma: DE L'OUVERTURE À UNE PREMIÈRE IMAGE VERROUILLÉE · 01 · PREMIÈRE OUVERTURE · Tous les ensembles de démarrage · dans le cache de la console · 02 · DÉMARRAGE DU JEU · Ensemble de cette classe : · chargé du cache, 0 stored · 03 · LOCK() · Toute création ultérieure · affiche sa clé et abandonne · 04 · CHAQUE DRAW · Ligne exacte si la forme correspond, · sinon l'uber shader (ou RMW) · Les lignes ne décident que de la vitesse. L'ensemble de démarrage et le verrou garantissent que rien ne compile en cours de jeu.

Chaque création passe par un petit ensemble de fonctions d'enveloppe qui vérifient d'abord le verrou ; une analyse des sources fait échouer le build si un appel les contourne. Il existe une seule exception, et elle est comptée : le frontal PS2 peut construire un pipeline *spécialisé* en arrière-plan après le verrou, en dessinant avec son pipeline de démarrage jusqu'à ce que le pipeline spécialisé soit prêt — jamais d'attente, jamais de draw sauté, au plus 512 par session.

*Section 02 · Ce qui est construit*

## Des ensembles de démarrage indépendants du contenu

Le raccourci tentant consiste à jouer au jeu, à journaliser chaque pipeline qu'il demande et à précompiler cette liste. Nous l'avons rejeté : « 151 exécutions pour un seul jeu, et toujours un échantillon ». La liste de ce qu'un joueur a vu par hasard n'est jamais l'ensemble de ce que le jeu peut dessiner.

L'ensemble de démarrage découle plutôt des règles de registres de la console et des capacités de l'appareil, jamais de ce qui a été joué :

**Un uber shader par console.** L'état graphique de chaque console est exprimé par un shader général et une liste fixe de variantes. L'ensemble des variantes est fini, car l'espace de registres de la console est fini.

**Clé statique contre bloc dynamique.** L'état de chaque draw se divise en une *clé statique*, intégrée à un pipeline, et un *bloc dynamique* envoyé par des setters au moment du draw. Seules les clés statiques ont besoin de pipelines.

**Un en-tête, deux utilisateurs.** `for_each_boot_key(caps, f)` et `resolve_static(...)` résident dans un seul en-tête constexpr par console. Le constructeur de démarrage et le chemin de draw utilisent le même code ; ils ne peuvent donc pas diverger.

**Les capacités de l'appareil dans la clé.** `BootCaps` indique ce que l'appareil sait faire par draw (mélange dynamique, mélange à double source). Chaque classe d'appareil reçoit l'ensemble de démarrage dont elle a réellement besoin.

### Relevés de démarrage des jeux publiés

| Jeu(x) | Pipelines / modules de shader au démarrage |
|---|---|
| [GBA] Supersonic Warriors, Taiketsu | 24 / 1 |
| [PSP] Tag Team, Shin Budokai, Another Road, Ridge Racer 2 | 146 / 8 |
| [PSP] Gundam vs. Gundam | 169 / 8 |
| [PSP] Bleach | 205 / 8 |
| [PS2] Infinite World, Super DBZ, Tenkaichi 3, Ultimate Ninja 5 | 93 / 5 |
| [PS2] Yu Yu Hakusho | 284 / 4 |

Un relevé de démarrage (`renderer/base/precompile/<ID>/boot-set.json`) stocke les comptes, `locked: true`, zéro création après le verrou, la règle de stencil propre au jeu et une empreinte des sources de shaders de la console. Le build refuse un moteur de rendu dont le relevé est périmé. Un relevé doit être réalisé sur un vrai GPU ; les relevés réalisés sur un adaptateur CPU ont tous été supprimés et sont refusés. La logique de démarrage PS2 a été balayée sur le CPU sur 650,798,560 clés réparties sur 8 classes d'appareils, avec 0 échec.

GameCube est la seule console qui n'est pas encore sous le verrou. Elle garde son propre chemin, et une version ultérieure y ajoutera des shaders spécialisés.

*Section 03 · Trois sortes de GPU*

## État par draw contre tables de mélange des consoles portables

Notre moteur de rendu tourne sur notre propre build de Dawn (WebGPU), auquel nous avons ajouté des setters pour l'état de primitive, de profondeur, de stencil et de cible de couleur. Sur Vulkan, ils correspondent aux extensions d'état dynamique étendu ; sur les GPU de bureau qui les prennent en charge, l'état de mélange est donc défini par draw et ne demande aucun pipeline supplémentaire.

Les consoles portables sans mélange par draw intègrent une courte **table de mélange fixe** à leur ensemble de démarrage. Tout état de mélange absent de la table est dessiné par un programme **lecture-modification-écriture** qui effectue le mélange dans le shader. La table décide seulement quels états profitent du chemin fixe, plus rapide. Elle ne peut jamais rendre un état inaccessible.

| Classe d'appareil | Exemple | Mélange par draw | Mélange à double source |
|---|---|---|---|
| **desktop** | RTX 5070, Intel Arc, RADV | Oui | Oui |
| **adreno** | Retroid Pocket 5 (Adreno 650) | Non — table fixe + RMW | Oui |
| **mali** | RG Slide (Mali-G57) | Non — table fixe + RMW | Non |

*Section 04 · Le chemin rapide*

## Lignes de shader rapides

L'uber shader est correct pour chaque draw, mais sur une console portable le chemin général est lent. Une **ligne** est un pipeline de démarrage dans lequel chaque champ de la forme d'un draw est intégré : {mot de forme complet, programme, classe de profondeur, entrée de mélange, classes d'appareils}. Une passe n'utilise une ligne que si la forme lui correspond exactement ; tout le reste se replie sur le shader général, qui reste exact.

**Où se trouvent les lignes.** PS2 : `kExact` dans `gs_boot.hpp`, avec des drapeaux par jeu ; Yu Yu Hakusho a sa propre table et sa propre clé d'empreinte. PSP : `kRows` dans `ge_regs.hpp`. Une assertion statique vérifie chaque table à la compilation.

**Les jumeaux pack activé.** Une texture HD de remplacement est liée dans un autre mode de texture ; chaque état de draw a donc besoin d'une deuxième ligne pour jouer avec le pack activé. La 2.0 a publié 26 jumeaux.

**La règle de parité.** Chaque draw de combat a une ligne sur chaque classe d'appareil, avec le pack HD activé et désactivé. Le contrôle de publication le vérifie dans les relevés de récolte.

**Comment trouver les lignes.** Les builds de développement écrivent chaque draw sous forme d'entrée de journal `[rows] ROW|off` (`GSCORE_DBG_ROWS`, `GECORE_DBG_ROWS`, `AGB_DBG_ROWS`). Chaque forme `off` est une ligne qui reste à écrire.

| Jeu | Ce que les lignes ont changé |
|---|---|
| [PS2] Tenkaichi 3, RP5 en 2x | 34.9 → 83.0 fps pack désactivé, 35–37 → 77.7 pack activé, après la suppression d'un plafond qui laissait 28% / 59% des draws sur le shader général |
| [PS2] Tenkaichi 3, RG Slide en 2x | 25.0 → 41.7 fps ; 0 création en cours de jeu |
| [PS2] Yu Yu Hakusho | 41 → 51 lignes ; ensemble de démarrage 274 → 280, puis 284 pipelines |
| [PSP] Gundam vs. Gundam | Une clé de ligne sans état de mélange résolvait mal chaque ligne sur les téléphones à mélange fixe (280 pipelines, 0 ligne utilisée) ; après correction, 23 lignes sur 23 |

*Section 05 · Une fois par installation*

## Le cache partagé et la passe de première ouverture

Chaque console a un cache de pipelines partagé par ses jeux (`shader-cache/<gc|gba|psp|ps2>/dawn_cache.db`). À la première ouverture de l'application, une passe construit l'ensemble de démarrage de chaque jeu enregistré et écrit un marqueur. Si l'adaptateur GPU change, le marqueur est supprimé et la passe s'exécute de nouveau. Le joueur voit une seule fois "Preparing shaders for all games. This happens once." et n'attend plus jamais les shaders au démarrage d'un jeu.

```bash
[pipes] pipeline cache ...: A rows loaded, B not found, C stored     # "0 stored" = this start compiled nothing
```

| Appareil (classe) | Pipelines préparés | Passe de première ouverture | Premier démarrage de chaque jeu ensuite |
|---|---|---|---|
| RP5 (adreno) | 2,936 | 32.1 s | 0 not found, 0 stored |
| RG Slide (mali) | 2,596 | 34.4 s | 0 not found, 0 stored |
| PC portable, Intel Arc (desktop) | 1,879 | 5.2 s | 0 not found, 0 stored |

Les 13 jeux ont été préparés à chaque passe, et chacun des cinq jeux qui ne peuvent pas faire l'objet d'une dérogation a stocké 0 pipeline à son premier démarrage. Le cache ne fait qu'accélérer le démarrage. Ce n'est jamais lui qui rend le jeu correct ; c'est le verrou.

*Section 06 · Ne devinez pas*

## Quand récolter (et quand ne pas le faire)

Une récolte mobilise quatre appareils ; on ne la fait donc que lorsque les relevés sont périmés, et jamais à un autre moment. **Seule une modification des tables de shaders rend les relevés périmés** : les lignes, un nouveau pipeline de démarrage, le texte des shaders ou les régions marquées du moteur de rendu matériel. Les modifications des menus, du lanceur, du code Android, des sauvegardes, du netplay, des hôtes ou des cinématiques ne demandent aucune récolte. Un *lot de dev* périmé ne rend pas périmés les *relevés de lignes*.

> **L'ordre, à chaque fois**
>
> 1. **Interrogez l'outil :** `tools/orch/what_is_stale.sh GAME` indique l'état des relevés de démarrage, des relevés de lignes, du lot de dev et des appareils. Il ne fait que lire.
> 2. **Regroupez** toutes les modifications de tables en attente et récoltez une seule fois.
> 3. **Modifiez** la table, puis **vérifiez qu'elle compile** (l'assertion statique).
> 4. **Comparez les nouvelles lignes à la dernière récolte** avant de dépenser du temps d'appareil : `rows_cover.sh TREE GAME RECORDS` doit afficher "0 differ from the harvest" sur l'ancienne table et "0 have no row" sur la nouvelle.
> 5. **Réenregistrez les relevés de démarrage** sur un vrai GPU.
> 6. **Construisez un seul lot de dev**, figez l'arborescence et **récoltez**.

```bash
python3 -I renderer/base/tests/precompile_gate/verify_precompile.py renderer/base --fingerprint PS2   # or PSP, GBA, SLPS25499
```

*Section 07 · Une commande, quatre appareils*

## La récolte sur quatre appareils

```bash
tools/android/harvest_rows.sh --game ID --dev-build SET --pack-dir ANDROID_PACK --iso DISC --pc-pack PC_PACK [--pad P --stop N --save S] [--perf-states 1,4,8,13]
```

**Vérification préalable, sinon rien ne tourne.** L'outil compare les hashes du lot de dev à l'arborescence, puis vérifie sur chaque console portable le hash de l'APK installé, le nombre de fichiers du pack, l'espace libre, la batterie, et qu'aucun jeu ne tourne. Un seul appareil qui n'est pas prêt, et rien ne tourne nulle part. Il n'existe volontairement aucune option pour récolter sur un sous-ensemble.

**L'exécution.** Les consoles portables tournent en parallèle, pack activé puis désactivé ; puis le PC portable tourne avec affichage et le pack PC (jamais celui d'Android) ; puis l'étape RTX 5070 tourne sous Windows. Chaque exécution est un vrai combat, piloté par un script de manette jusqu'à une trame d'arrêt.

**Des relevés, puis une session scellée.** `make_rows_record.py` transforme chaque journal en relevé et refuse un journal sans ligne d'ensemble de démarrage, sans formes, avec un mauvais état de pack ou avec une ligne fatale. Ce n'est que lorsque toutes les exécutions réussissent que `devset24.py session` place les relevés dans l'arborescence avec un `HARVEST-SESSION.json` scellé.

**Lire le résultat.** La table des formes sans ligne (`facts.shapes` où `row` vaut false) est la liste des tâches. `check-session TREE GAME` doit afficher `ROWS-SESSION-OK`.

### Exemple concret : une journée de la 2.4

| Étape | Ce qui s'est passé |
|---|---|
| **L'oubli** | Les tables de shaders ont changé deux jours différents et personne n'a récolté ; les lignes manquantes sont apparues quelques heures avant un gel. Depuis, la signature d'un APK de dev exécute `harvest_due.sh`, qui annonce de lui-même une récolte due. |
| **Récolte DEV 20370** | Yu Yu Hakusho : 28 entrées de forme sur 184 n'avaient pas de ligne. Tenkaichi 3 : 8 relevés, 2–3 formes sans ligne. Ultimate Ninja 5 : 40 relevés sur cinq états de performance. |
| **Lignes écrites** | 10 lignes Yu Yu Hakusho, 3 lignes Tenkaichi 3, 3 drapeaux et 7 lignes pour Ultimate Ninja 5 ; `rows_cover` a reproduit l'ancienne récolte avec 0 différence et a laissé 0 forme sans ligne ; 649,406,887 vérifications du test de démarrage, 0 échec |
| **Relevés de démarrage** | Réenregistrés sur l'Intel Arc pour 5 jeux PS2 ; Yu Yu Hakusho 274 → 284 pipelines avec une nouvelle empreinte |
| **Récolte DEV 20371** | Les trois jeux à 0 forme sans ligne sur RP5, RG Slide, PC portable et RTX 5070, pack activé et désactivé : `ROWS-SESSION-OK` |
| **Relevés de première ouverture** | Réalisés sur le même build pour adreno, mali et desktop (Section 05) |

*Section 08 · Preuves*

## Prouver l'absence de saccades

Un jeu publié prouve qu'il ne compile rien en cours de jeu grâce à quatre relevés, chacun produit par un outil et vérifié par un contrôle :

**1 · Relevé de démarrage.** La ligne `LOCKED`, des comptes égaux à ceux de l'en-tête et 0 création après le verrou, le tout réalisé sur un vrai GPU avec une empreinte à jour.

**2 · Relevés de lignes.** Une session de récolte scellée avec 0 forme sans ligne par classe d'appareil, pack activé et désactivé.

**3 · Relevés de première ouverture.** Un par classe d'appareil : chaque jeu préparé, et 0 pipeline stocké au premier démarrage de chaque jeu ensuite (`make_firstopen_record.py`).

**4 · Le contrôle des saccades.** `quick_gate.sh` lance chaque frontal deux fois, d'abord avec des caches vides, puis à nouveau ; les deux lancements doivent afficher `mid-game pipeline creations: 0`. Une vérification croisée par une couche Vulkan peut le confirmer au niveau du pilote.

Sous Windows, la couche au niveau du pilote a donné le même résultat sur Infinite World : aucune création de pipeline après la présentation 445 sur 22,456.

*Section 09 · Au-delà de ce que nous avons publié*

## Aller plus loin : récolter davantage, tout automatiser

L'ensemble de démarrage garantit qu'aucun jeu ne compile jamais en cours de jeu. Les lignes décident de la part d'un combat qui passe par le chemin *rapide*, et nos récoltes sont un ensemble de parcours sur quatre appareils. Vous pouvez aller plus loin sur ces deux axes : récolter de façon plus étendue, et automatiser toute la boucle jusqu'à ce qu'aucune étape ne demande d'intervention manuelle.

**Récolter de façon plus étendue.** - **Plusieurs parcours par jeu :** laissez la table des jeux contenir plusieurs scripts de manette et plusieurs trames d'arrêt par jeu — chaque mode, arène, personnage, transition de round et super attaque — au lieu d'un seul combat. Une trame d'arrêt de Bleach manquait une transition de round et ses effets, jusqu'à ce qu'elle soit repoussée de 8,546 à 11,546.
- **Chaque état :** chaque échelle, pack activé et désactivé, chaque état des options de performance (Ultimate Ninja 5 en récolte déjà cinq).
- **Plus de familles de GPU :** chaque nouveau GPU de console portable est une classe d'appareil à part entière ; ajoutez-le à la table des appareils et aux bits de classe.
- **Des parcours trouvés en jouant :** enregistrez la partie d'une personne ou d'un agent sous forme de script de manette, pour qu'un parcours trouvé à l'œil soit rejoué sur les quatre appareils.

**Automatiser chaque étape.** - **Déjà automatisé :** la vérification de récolte due à la signature, toute la boucle sur les appareils à partir d'une seule commande, les vérifications de relevés, la session scellée et les contrôles de publication.
- **Des ébauches de lignes à partir des formes sans ligne :** envoyez directement les formes sans ligne d'une récolte à `rows_cover` et affichez une ébauche de patch de lignes par classe d'appareil, comme le fait déjà le générateur de lignes PSP pour Gundam.
- **Des relevés de première ouverture automatiques :** après une installation de dev, exécutez la passe de première ouverture et le premier démarrage de chaque jeu sur chaque appareil, puis écrivez le relevé.
- **Une seule chaîne quand une récolte est due :** réenregistrement de démarrage, lot de dev, récolte, vérification, derrière une seule confirmation.
- **Un rapport de péremption chaque nuit** sur tous les jeux.

> **Ce que l'automatisation ne doit pas remplacer**
>
> Récolter davantage rend plus de draws rapides ; cela ne remplace jamais l'ensemble de démarrage indépendant du contenu ni le verrou. Une liste de ce qui a été joué reste un échantillon, quelle que soit sa longueur. Gardez le verrou comme garantie et n'utilisez la récolte que pour accélérer.

*Section 10 · Manuel de survie*

## Pièges qui ont coûté de vraies heures

- **1. « Zéro compilation » d'après une exécution qui n'a jamais quitté les menus** *(PSP · Ridge Racer 2)* Le joueur a ensuite subi 10 constructions bloquantes sur un circuit qu'aucune récolte n'avait vu. Correctif : l'ensemble de démarrage indépendant du contenu et le verrou.

- **2. Des récoltes sur des appareils à moitié prêts** *(2.2)* Une installation ratée et une copie de pack non vérifiée, et les exécutions ont quand même eu lieu : deux récoltes périmées en une nuit. Correctif : la vérification préalable dans l'outil ; un seul appareil en échec arrête tout.

- **3. Une option de sous-ensemble a laissé des relevés périmés** *(Outil de récolte)* Récolter sur une partie seulement des appareils a laissé périmer les relevés du PC portable. L'option a été supprimée.

- **4. Une récolte pour une modification de menu** *(Règles de récolte)* Du temps d'appareil dépensé pour rien. Correctif : `WHEN-TO-HARVEST.md` et `what_is_stale.sh`.

- **5. Tables modifiées, et personne n'a récolté** *(PS2 · 2.4)* Les lignes manquantes sont apparues quelques heures avant un gel. Correctif : `harvest_due.sh` s'exécute à chaque signature d'un APK de dev.

- **6. Une clé de ligne sans état de mélange** *(PSP · Gundam)* Chaque ligne était mal résolue sur les téléphones à mélange fixe ; le RP5 construisait 280 pipelines et n'utilisait aucune de ses lignes.

- **7. Un plafond de pipelines** *(PS2 · Tenkaichi 3)* Un plafond à 150 pipelines laissait la plupart des draws sur le shader général : 35 contre 83 fps. Le préchargement ne coûte presque rien ; ne le plafonnez donc pas.

- **8. Des relevés de démarrage sur un adaptateur CPU** *(Tous)* Ils ont tous été supprimés ; les relevés doivent venir d'un vrai GPU.

- **9. Une exécution plantée étiquetée OK** *(RG Slide · 2.4)* Le GPU a été perdu à l'image 6,473 sur 13,000, et un relevé partiel a été accepté. Correctif : toute ligne fatale fait refuser le relevé.

- **10. L'empreinte ignorait les tables de lignes** *(PSP · Gundam)* Une console portable mise à jour a compilé 28 pipelines à son premier démarrage. L'empreinte couvre désormais les tables de lignes rapides.

- **11. La première ouverture ne construisait qu'un jeu par console** *(2.0)* Les jeux dotés de leurs propres lignes étaient laissés de côté ; un premier démarrage en a donc compilé 372. La passe construit désormais chaque jeu enregistré.

- **12. Compter au total, et non par frontal** *(Moteur de rendu)* Un démarrage a abandonné sur "39 built, 38 declared". Comptez par frontal de console.

*Section 11 · Apportez votre propre moteur de rendu*

## Ce que vous pouvez copier tout de suite

**Le verrou.** Un booléen et un abort autour de chaque création de pipeline et de module de shader, appelé une fois avant l'image 1. C'est la garantie la moins coûteuse de ce livre (reproduite en Section 12).

**Des clés tirées des règles, pas du jeu.** Une clé statique énumérée à partir des règles de registres de la console et des capacités de l'appareil, partagée par le constructeur de démarrage et le chemin de draw.

**Des lignes vérifiées hors appareil.** `rows_cover` : exécutez le comparateur de lignes du moteur de rendu lui-même sur les formes de la dernière récolte avant de dépenser du temps d'appareil.

**Contrôle des saccades en deux lancements.** Caches vides, puis un second lancement ; les deux doivent signaler zéro création en cours de jeu.

*Section 12 · Code complet et réutilisable de la boîte à outils Nimbus*

## Code de référence réutilisable (ligne par ligne)

Chaque listing est un fichier Nimbus complet tel que l'utilisent les portages publiés, sauf le premier, qui reprend les fonctions du verrou issues de l'en-tête du moteur de rendu. Les commentaires qui nommaient des filières internes, des personnes ou des machines ont été raccourcis ; aucune ligne de code n'a été modifiée. Les chemins sont relatifs au dossier des outils ou à l'arborescence des sources.

**Listing — 1. renderer/base/include/nimbus/pipeline_events.hpp lines 119–161 — lock() et la garde** (C++ · 43 lignes)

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

**Listing — 2. tools/android/rows_cover/rows_cover.sh — Vérifier les nouvelles lignes par rapport à une récolte** (Bash · 30 lignes)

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

**Listing — 3. tools/android/rows_cover/rows_cover.cpp — Le comparateur de lignes du moteur de rendu, hors appareil** (C++ · 33 lignes)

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

**Listing — 4. tools/releases/2.4/make_firstopen_record.py — Relevé de première ouverture** (Python 3 · 107 lignes)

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

**Listing — 5. renderer/base/tests/stutter_gate/quick_gate.sh — Contrôle de régression des saccades** (Bash · 31 lignes)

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

# Partie III · Image et son

Des packs de textures HD construits à partir du jeu lui-même, et le son et les cinématiques qui l'accompagnent.

---

<!-- Chapitre 6: Créer des packs de textures HD -->

*Chapitre 6 · Graphismes de jeu et pipeline des ressources*

# Créer des packs de textures HD

Un manuel de terrain complet, éprouvé en production, pour mettre en route des packs de textures HD de production sur un jeu tout juste recompilé statiquement — de l'énumération statique des octets de la ROM ou du disque et de la capture de l'alpha GPU jusqu'aux paliers en couleur droite, à l'encodage BC7/ASTC 4×4 avec tous les mips et à la vérification en jeu réel. Construit à partir des outils, des règles et des cicatrices durement gagnées de 24 portages natifs publiés sur quatre générations de consoles.

GameCube · GX · Game Boy Advance · PPU · PSP · GE · PlayStation 2 · GS · 24 recettes de portages publiés · Code de référence réutilisable inclus

*Section 01 · Principes d'ingénierie fondamentaux*

## Ordre du pipeline non négociable et règles des packs

La plupart des projets de packs de textures HD échouent dès le premier après-midi, pour la même raison : quelqu'un active un outil de dump de textures à l'exécution, joue quelques niveaux, passe tous les PNG arrivés sur le disque dans un outil d'agrandissement par IA, puis publie un zip. Le résultat est un pack impossible à maintenir, dont la couverture dérive à chaque nouveau niveau, dont l'alpha casse les masques d'interface ou les effets translucides, et dont les paliers inférieurs montrent des liserés noirs autour de chaque découpe.

Sur 24 portages natifs couvrant GameCube, GBA, PSP et PlayStation 2, nous avons appris à imposer un ordre strict en six étapes. Chaque étape produit un artefact immuable, vérifié par hash, avant que l'étape suivante ne puisse commencer.

*Figure 1 — Le pipeline de packs de textures HD en six étapes. Sauter l'étape 01 (énumération statique) ou l'étape 02 (capture de l'alpha GPU à l'exécution) provoque des échecs de clé silencieux et une corruption de la transparence, découverts seulement après des heures d'agrandissement sur GPU.*

> Libellés du schéma: ORDRE DES OPÉRATIONS DE BOUT EN BOUT · AUCUNE ÉTAPE NE SAUTE LA PRÉCÉDENTE · 01 · INVENTAIRE · ROM / disque statique · Décoder tables et banques. · 0 octet inexpliqué. · Contrôle : ≥96.5% couv. · 02 · ALPHA + CLÉS · Envoi à l'exécution · Mesurer l'alpha GPU · par classe et hash de clé. · Jamais d'alpha deviné · 03 · CLASSER · Dédup. et chaînes · UI, portrait, perso, · décor, effet, sol. · Juger échant. A/B · 04 · MASTERS 4x · Masters sans perte · fp32 déterministe. · Pad. bord/cycl. + rempl. · SHA-256 immuable · 05 · PALIERS + DDS · RGB droit → pack · 2x/3x RGB+A séparés. · BC7 / ASTC 4×4 + mips. · Repli RMS ≤2% · 06 · SCEAU + PREUVE · Preuve en jeu · ZIP texpack-seal-v2. · Clés vérifiées en combat. · Vérif. PC + 2x-lite · Règle d'or : Les dumps en jeu ne remplacent JAMAIS l'étape 01. Une fois l'étape 01 en place, des balayages sur sauvegarde débloquée comblent les trous de palette/disposition liés à l'exécution — chaque capture renvoie à l'inventaire.

> **Règles permanentes des packs de production**
>
> 1. **L'énumération statique passe en premier — les dumps faits en jouant ne sont jamais l'inventaire.** Décodez d'abord les vraies tables, archives et conteneurs compressés de la ROM ou du disque, et rendez compte de chaque octet (« 0 inexpliqué »). Mesurez la couverture comme `replaced_keys / whole_static_inventory`. **En dessous de 96.5%, c'est un échec.** Les balayages de jeu sur sauvegarde débloquée viennent *après* l'inventaire statique, uniquement pour résoudre les palettes ou les dispositions liées à l'exécution — et chaque capture de balayage doit correspondre à un enregistrement de l'inventaire.
> 2. **Capturez le vrai alpha GPU avant d'agrandir quoi que ce soit.** Ne supposez jamais que la plage d'alpha d'un jeu s'applique à un autre jeu de la même console. Sondez ce que CE jeu envoie réellement au GPU pour chaque classe, et consignez la règle exacte à côté de l'inventaire.
> 3. **Un seul master 4× immuable ; produisez le 3× et le 2× par redimensionnement en couleur droite.** Ne reconstruisez jamais les masters à partir d'un pack compressé, et ne redimensionnez jamais du RGBA prémultiplié (qui détruit le RGB caché sous `alpha = 0`). Redimensionnez les canaux RGB et alpha séparément avec Lanczos.
> 4. **Compression GPU de tout le pack, préchargée, avec des chaînes de mips complètes.** Publiez les packs PC en **BC7 (DXGI 98)** et les packs Android en **ASTC 4×4 (DXGI 134)** dans des conteneurs DDS DX10, avec des chaînes de mips complètes construites hors ligne — aucune génération de mips ni aucun décodage PNG à la volée pendant le jeu.
> 5. **La règle d'exception à 2% RMS par texture.** Chaque texture compressée est mesurée par rapport à son master, en RGB comme en alpha (`RMS ≤ 0.02`, c'est-à-dire `PSNR ≥ 33.98 dB` ; les packs GBA par tuile utilisent `3%`). Si un dégradé difficile ou un élément d'interface dépasse la limite, *seule cette texture* est publiée sous forme de DDS RGBA8 non compressé, marqué, avec tous ses mips (`NPSP v3, word 56 = 1`). Ne publiez jamais de PNG isolés dans un pack compressé, et ne laissez jamais une texture délicate bloquer tout le pack.
> 6. **Cinq packs standard + 2×-lite pour les consoles portables.** Construisez PC 2×, PC 3×, PC 4× (BC7), Android 2×-lite (ASTC 4×4) et Android complet (2×/3×/4× ASTC 4×4 fusionnés). Seul le pack `-Android-2x-lite` va sur les consoles portables à mémoire limitée.

*Section 02 · Extraction et inventaire statique*

## Énumération statique, dump et comptabilité des octets

Quand vous commencez un tout nouveau jeu, votre premier travail n'est pas de lancer un outil d'agrandissement — c'est de construire un **inventaire complet et joignable** de chaque texture stockée sur le disque ou la cartouche. Suivez le vrai code de chargement du jeu (déjà lifté dans votre recompilation statique !) en remontant de l'appel de liaison de texture, à travers la décompression et les lectures d'archives, jusqu'aux offsets exacts en octets.

**Cinq tables d'inventaire joignables.** - `ranges.tsv` — Conteneur, membre, offset en octets, longueur stockée, longueur décodée, format et rôle. Triez par offset de début et vérifiez qu'il n'y a aucun trou inexpliqué.
- `images.tsv` — Occurrence, index d'image, taille native, taille stockée, pas de ligne, palette, recadrage et SHA-256 du RGBA décodé.
- `keys.tsv` — Nom de recherche exact du moteur de rendu, associé à l'ID de l'image dédoublonnée, à la variante de palette et à la politique de repli.
- `class.tsv` — ID d'image associé à sa classe de contenu (`ui`, `logo`, `portrait`, `skin`, `stage`, `art`, `effect`, `ground`), chaîne d'agrandissement, mode de padding et politique d'alpha.
- `LAYOUT.tsv` (GBA) — Chemin de la planche, placement natif 1× `(x, y)` et hash attendu de la tuile 8×8.

**Trois vues à conserver par ressource.** 1. **Octets natifs stockés** — Les octets exacts remis au GPU de la console avant décodage. Hasher un PNG décodé produit une mauvaise clé sur GC/PSP/PS2.
2. **PNG RGBA natif décodé** — Image de référence pour le dédoublonnage, la classification, l'inspection de l'alpha et l'agrandissement.
3. **Métadonnées de placement et de géométrie** — Pas de ligne, dimensions avec padding, recadrage d'un sous-rectangle dans un atlas et liaisons de palette. Deux enregistrements peuvent partager un même master visuel tout en exigeant des clés différentes, parce que leur pas stocké diffère.

**Dédoublonnez deux fois :** dédoublonnez les images RGBA décodées avant l'agrandissement (ne payez jamais deux fois du temps GPU pour des pixels identiques), tout en gardant chaque clé et chaque occurrence distinctes dans `keys.tsv`.

### Dump et extraction statiques sur chaque console

**GameCube · extracteur ISO statique gxtex.** Parcourez les archives de l'ISO (`.act`, `.acb`, `.cdd`, `TPL` ou packs de disque propres au jeu) avec un petit plugin par jeu sous `gxtex`. Décodez avec un jumeau Python du décodeur de textures GX, et recoupez avec un dump réel à l'exécution (`--validate`) pour attraper toute ressource construite dynamiquement ou non cartographiée.

```bash
python3 -m gxtex extract --iso GAME.iso --game GAMEID   --out static/ --validate runtime_dump/ --report extract-report.json
```

**GBA · Carte de toute la ROM (le standard Taiketsu).** Cartographiez d'abord toute la ROM de la cartouche : suivez les tables de pointeurs (tables des combattants, tables d'animation, flux de tuiles/cartes/palettes compressés en LZ77/BIOS) et classez chaque région de la ROM jusqu'à ce que tous les octets inexpliqués soient expliqués. Construisez une carte étalon 1× `NAGBMAP1` qui affirme `missing=0, invalid_layout=0`, puis lancez des balayages sur sauvegarde débloquée pour rattacher les combinaisons dynamiques de palettes/OAM à l'inventaire statique.

```bash
python3 tools/agb/agb_rom_inventory.py GAME.gba --out inv/
python3 tools/agb/agb_assets_build.py --original-root static/   --image-root static/ --scale 1 --output yardstick.nagbmap
```

**PSP · Parcours des archives + recoupement des clés du moteur de rendu.** Identifiez le conteneur UMD (archives AFS, `PACKFILE.BIN` unique, FPK/PRS ou tables de blocs EBOOT) et décodez le format natif (GIM, TIM2, RHG, RTS/RCS). Recoupez toujours les clés extraites avec la propre bibliothèque C de clés et de décodage du moteur de rendu (`tex_decode.c` / `nge_tex_make_key`) et vérifiez qu'aucun octet d'archive ne reste inexpliqué.

```bash
python3 build_static.py GAME.iso static/ --ge-check libtex_decode.so
# Cross-check runtime fight keys with a miss-log probe pack:
# NIMBUS_PSP_TEX_MISS_MAX=100000
```

**PS2 · Conteneur du disque + plans d'index.** Dépaquetez le conteneur du disque (AFS+BPE, CVM/CCS brouillés, FPIX/XPIX/TIM2, LGTX/EBTX ou banques #AMT) en PNG décodés uniques, `keys.tsv` et `images.tsv` (avec à la fois les clés de la règle B à octets alpha mis à zéro et `key_full`). Enregistrez des plans d'index de palette sur 8 bits (`.idx.png`) quand un jeu change de CLUT à l'exécution, afin de pouvoir intégrer les variantes de palette tardives sans réextraire.

```bash
python3 build_static.py disc/ static/
# Verify static keys against live 3D gameplay upload logs
# before running GPU upscaling.
```

*Section 03 · Identité au moment du draw et contrat d'alpha*

## Clés au moment du draw, hash et capture de l'alpha GPU

Une texture de remplacement n'apparaît à l'écran que si son nom de fichier correspond à la **clé de recherche exacte** que le moteur de rendu construit au moment du draw. Calculez toujours les clés à partir des octets matériels natifs *avant* l'agrandissement : une texture `128×64` devient `512×256` en 4×, mais sa clé de recherche porte toujours `128x64`.

*Figure 2 — Contrats de clé de texture au moment du draw pour les quatre familles de consoles. Calculez toujours les clés à partir des octets matériels natifs bruts AVANT tout agrandissement, redimensionnement ou correction des couleurs.*

> Libellés du schéma: COMMENT CHAQUE CONSOLE CONSTRUIT SA CLÉ DE REMPLACEMENT AU DRAW · GAMECUBE (GX · schéma tex1_) · tex1_{W}x{H}_{xxh64(base_blocks)}[_{xxh64(tlut[lo..hi])}]_{gxFmt} · Hasher les blocs tuilés complets du niveau 0 (8×8 / 8×4 / 4×4, 32 B ou 64 B). · Indexé (C4/C8/C14X2) : hasher la tranche TLUT contiguë [min_idx .. max_idx] incluse. · PSP (GE · KEYS-V2) · tex1_{SW}x{SH}_{xxh64(active_rows)}[_{xxh64(clut_bank)}]_{psm}[s] · Swizzlé ('s') : blocs 16 B × 8 lignes (SW=pitch, SH=ceil8). Linéaire : lignes serrées. · Repli sans CLUT émis SEULEMENT si 2+ palettes partagent les mêmes texels. · PLAYSTATION 2 (GS · règle A vs règle B) · tex1_{W}x{H}_{xxh64(payload)}[_{xxh64(clut)}]_{psm}[@{full_clut}] · Règle A : Hash de la CLUT complète. Règle B : CLUT aux octets alpha mis à zéro + variante @full_clut. · Ordre de recherche : key@full_clut → key → repli sans CLUT. DDS alignés sur blocs seulement. · GAME BOY ADVANCE (PPU · carte de tuiles NAGBMAP1) · fnv1a64(8x8_RGBA_zero_transparent) [+ 4 voisins] → DDS de tuile · Étendre la tuile en RGBA 8×8, mettre à zéro les 4 octets où A=0, hasher 256 B (4 miroirs). · Découper les planches en DDS par tuile (8·N)² : les mips ne bavent jamais entre tuiles.

### Pièges de pas de ligne et de padding dans le hash des clés

L'un des bugs les plus fréquents quand on écrit un extracteur pour un nouveau jeu consiste à hasher des octets de pixels contigus au lieu de lignes au pas matériel. Supposons une texture linéaire 8 bits large de `13` pixels, avec un pas de ligne de `16` octets : il y a `3` octets de padding inutilisés à la fin de chaque ligne. Si votre extracteur hashe `13 × height` octets contigus depuis l'offset 0, la ligne 1 hashe ces 3 octets de padding et désaligne toutes les lignes suivantes. Sur les textures PSP swizzlées, le pas de ligne est complété à `16` octets et la hauteur est arrondie au multiple de `8` lignes supérieur — dans Ridge Racer 2, **292 clés sur 5,445** différaient des dimensions stockées naïves pour cette raison précise.

### Capturer le vrai alpha GPU avant l'agrandissement

Ne supposez jamais que le format sur disque d'une console est son format d'envoi au GPU. Mesurez l'alpha sur les envois réels, à l'exécution, de **ce jeu-ci** avant de brûler une seule heure de GPU à agrandir des masters :

- **GameCube :** l'opaque vaut `255`. L'alpha non opaque est agrandi en copiant l'alpha dans le RGB, en lançant le modèle et en prenant le canal 0 (alpha binaire recoupé à `128`). Les formats GX `0–3` (I4/I8/IA4/IA8) sont forcés en niveaux de gris. **Correctif HUD essentiel :** les outils d'agrandissement par IA produisent souvent un alpha de `252–254` sur les bords pleins, ce qui fait échouer les tests d'alpha stricts `alpha == 255` de l'interface — intégrez `alpha ≥ 252 → 255` (`alpha_snap: 252`) dans le pack.
- **GBA :** l'alpha matériel des tuiles est strictement binaire `{0, 255}` (index de palette 0 transparent). Vérifiez-le avec une sonde de l'alpha envoyé sur des images réelles, affirmez `np.isin(alpha, (0, 255))` avant l'encodage, et coupez l'alpha à `128` après la réduction Lanczos.
- **PSP :** *l'alpha varie énormément d'un jeu à l'autre !* Certains titres (Tenkaichi Tag Team, Shin Budokai) envoient `128` comme opaque et attendent des packs qu'ils gardent l'alpha max par image `M = 128`. D'autres (Bleach: Heat the Soul 7) stockent `0..128` sur le disque dans des palettes TIM2, permutent les entrées T8 `8–15 ↔ 16–23` par bloc de 32 entrées, et remettent à l'échelle en `min(255, a * 255 // 128)` avant l'envoi au GPU (les valeurs du disque `129..254` saturent donc à `255`). **Comment le prouver en 2 minutes :** liez un minuscule pack sonde via le lanceur avec `NIMBUS_PSP_TEX_MISS_MAX=100000`, collectez les clés réellement dessinées, et testez les règles candidates de conversion de palette sur cette liste d'échecs jusqu'à ce que le taux de réussite atteigne ~99.5% ou plus.
- **PlayStation 2 :** le GS utilise `0x80` comme opaque (`1.0`). Imposez les deux invariants d'alpha PS2 dans chaque master et chaque palier : **Règle (a)** ne jamais écraser le RGB sous `orig_alpha == 0` ; **Règle (b)** préserver la parité du MSB (bit 7) `(hd_a >= 0x80) == (orig_a >= 0x80)` sur chaque texel.

*Figure 4 — Géométrie de l'alpha du GS PlayStation 2 et contrat d'intégration hors ligne implémenté dans ps2_fixup.py (portage exact au bit près de la correction à l'exécution du moteur de rendu PS2, pour que les packs se préchargent sans aucun travail CPU à l'exécution).*

> Libellés du schéma: ÉCHELLE D'ALPHA DU GS PS2 (0x80 = OPAQUE) ET RÈGLES D'INTÉGRATION HORS LIGNE · 0x00 .. 0x7F (MSB = 0) · 0x80 .. 0xFF (MSB = 1) · 0x00 transparent · 0x01–0x7F translucide · 0x80 = 1.0 opaque (frontière MSB du GS !) · INVARIANTS D'INTÉGRATION HORS LIGNE PS2 (ps2_fixup.py) · Règle (a) RGB à alpha 0 : ne jamais réécrire le RGB sous orig_alpha == 0 (restauration · bilinéaire depuis les texels d'origine si a0=True : masques d'effet propres). · Règle (b) parité MSB : (hd_a >= 0x80) == (orig_a >= 0x80) sur chaque texel : · orig>=0x80 && hd<0x80 → clamp 0x80 | orig<0x80 && hd>=0x80 → clamp 0x7F · Mips : RGB pondéré par l'alpha ; alpha du texel haut-gauche si règle MSB active. · Pourquoi franchir le MSB casse les jeux PS2 : · Beaucoup de shaders PS2 testent le bit 7 (AEM / alpha-test / contour). Une · dérive de 1 LSB (0x80 → 0x7F) de l'agrandissement troue les modèles pleins.

*Section 04 · Préservation de l'image et inférence*

## Classification, agrandissement par IA et règles de padding

Passer toutes les textures d'un jeu dans un seul outil d'agrandissement générique fait soit fondre la typographie du HUD, nette au pixel près, soit donne aux personnages en cel-shading un aspect huileux et plastique. Séparez votre inventaire natif dédoublonné en classes vérifiées à la main, jugez 40–150 échantillons représentatifs sur des planches contact A/B côte à côte, et figez les poids exacts des modèles (par SHA-256) avant de lancer le lot complet.

| Classe de contenu | Recette de chaîne publiée | Outils et modèles externes (cités seulement) | Padding et traitement des bords |
|---|---|---|---|
| **UI, HUD, logos, glyphes** | `pp` (4× net) ou `pp-checker` | PyTorch + Spandrel exécutant `4x-PixelPerfectV4` | **Padding par bord (réplication)** — le padding cyclique fait baver les traits sur les bords opposés des glyphes ! |
| **Portraits et art de sélection** | `b50` (50% modèle + 50% plus proche voisin 4×) | `4xHDCube4Compact` (PyTorch + Spandrel) | Padding par bord ; préserve l'épaisseur des traits dessinés à la main sans lissage excessif. |
| **Personnages, décors, art, effets** | `b18s` (0.823 modèle + 0.177 orig., alpha doux) | `4xHDCube4Compact` (sprites GBA : `pp60rb40` + B18) | Padding automatique par axe (cyclique sur les textures répétées, par bord sur les découpes) ; remplissage RGB obligatoire sous les découpes. |
| **Sol et surfaces naturelles** | `gtav` (mélange modèle 0.823) | `4xTextures_GTAV_rgt-s_dither` (fonds GBA : `dd-usv2` + B18) | Padding cyclique `min(16, axis)` pour que les tuiles de sol sans raccord ne montrent jamais de jointure aux bords des blocs. |
| **Rampes toon et art généré à l'exécution** | **Exclure (passage 1× inchangé)** | Aucun — laisser servir les texels matériels 1× d'origine | Les rampes toon 1D (p. ex. 876 rampes dans BT3, 17 dans UN5) et les bandes et textes teintés à l'exécution n'ont jamais leur place dans les packs statiques. |

> **Agrandissement multi-GPU déterministe et remplissage couleur des découpes**
>
> Utilisez une inférence par tuiles (cœur de tuile de `256 px` + contexte de recouvrement de `32 px` ; divisez le cœur par deux, jusqu'à `32`, en cas d'OOM), un `fp32` déterministe (graine 0), et vérifiez un échantillon commun sur tous les GPU avant de répartir un lot — nos fragments calculés sur RTX 5070 et RTX 2080 SUPER concordaient à `≤ 1/255` près par canal. Étalez toujours les couleurs visibles des bords sous les pixels transparents des feuillages et décalcomanies découpés avant l'agrandissement : sur Ridge Racer 2, sauter le remplissage couleur des découpes décalait les bords alpha des flèches de route de `+2.56 px` ; ajouter un remplissage par étalement des couleurs a ramené le décalage à `-0.41 px`.
>
> *Les outils tiers cités ci-dessus (PyTorch, Spandrel, Pillow, NumPy, poids de modèles Real-ESRGAN/ESRGAN, encodeurs Compressonator/BC7 et astcenc) sont des outils externes — leur code source n'est jamais reproduit ici.*

*Section 05 · Paliers et empaquetage compressé pour GPU*

## Paliers en couleur droite, découpage des tuiles GBA et empaquetage DDS

Une fois que vos masters 4× ont passé la validation et que leurs hashes SHA-256 sont consignés, produisez les paliers inférieurs (`3×` et `2×`) à partir des masters 4× — jamais à partir d'un ancien zip compressé ou d'un WebP avec perte. Sur GameCube, PSP et PS2, n'appelez jamais directement `RGBA.resize()` de Pillow : séparez d'abord `RGB` et `A` en canaux distincts pour que le RGB caché sous `alpha = 0` survive intact.

*Figure 3 — Redimensionnement en couleur droite par canaux séparés vs redimensionnement RGBA prémultiplié. Ce seul correctif a réparé le RGB caché de 4,104 masters de Budokai, 6,079 masters de Budokai 2, 1,812 masters de Sagas et 25,690 masters de Taiketsu.*

> Libellés du schéma: POURQUOI LES PALIERS INFÉRIEURS REDIMENSIONNENT RGB ET ALPHA À PART (« RÉPARATION EN COULEUR DROITE ») · ✗ FAUX : Pillow RGBA.resize((2W, 2H), LANCZOS) · Pillow prémultiplie RGB × alpha en interne avant le rééchantillonnage : · Bord du master 4x · RGB=(255,210,80) · A=0 (RGB caché) · → · Prémultiplier · RGB × 0 = (0,0,0) · → · Sortie 2x / 3x · Liseré noir ! · Le RGB caché sous A=0 est effacé en noir ; le filtrage bilinéaire et · les shaders lisant le RGB seul font voir jointures sombres et perte de couleur. · ✓ JUSTE : séparer canaux → redimensionner à part → réunir · Préserver le RGB droit et la politique d'alpha exacte (repair.py) : · rgb = im.convert('RGB') · .resize(sz, LANCZOS) · + · a = im.getchannel('A') · .resize(sz, LANCZOS) · → · putalpha · Propre ! · Le RGB caché survit intact ; l'alpha binaire est recoupé à 128 si nécessaire ; · vérifié en exigeant 100% d'accord octet par octet sur le canal alpha réparé.

### Isolation par tuile GBA et remplissage du RGB caché

Sur Game Boy Advance, encoder des planches entières de sprites ou de fonds en BC7/ASTC fait baver les tuiles 8×8 voisines les unes dans les autres à travers les niveaux de mip et les frontières des blocs 4×4. À la place, `gba_tile_split.py` découpe dans sa planche chaque tuile `(8·N)²` référencée, intègre hors ligne toute courbe LUT couleur linéaire par morceaux sur 5 bits (`lut_id`), affirme un alpha strictement binaire `{0, 255}`, dédoublonne par SHA-256 des pixels intégrés, et remplit chaque texel `alpha = 0` avec le RGB du texel visible le plus proche dans le **même bloc 4×4**, pour que l'encodeur de blocs ne gaspille aucun débit à reproduire le bruit de ringing de Lanczos.

*Figure 5 — Pourquoi les packs GBA découpent les planches en textures DDS par tuile et remplissent les texels transparents avec le RGB visible le plus proche du même bloc (gba_tile_split.py) avant la compression BC7 / ASTC 4×4.*

> Libellés du schéma: PACKS DE TUILES GBA RÈGLE 3.8 : ISOLER LES TUILES 8×8 ET REMPLIR LE RGB CACHÉ POUR BC7/ASTC · 1. Planche master (4× = 32 px/tuile) · Tuile A · Tuile B · Tuile C · Tuile D · Encoder toute la planche · laisse les petits mips · baver la tuile B dans A · à travers les blocs 4×4. · → · 2. gba_tile_split.py (DDS par tuile) · • Découper la tuile (8·N)² exacte · • Intégrer la courbe LUT (lut_id → 0) · • Affirmer l'alpha binaire {0, 255} · • Dédup. par pixels intégrés (SHA-256) · tiles/<hh>/<hash16>.dds + map.nagbmap · Chaque tuile a sa propre chaîne de mips complète. · → · 3. RGB caché voisin, bloc 4×4 · A=0 : RGB du bloc · Les texels A=0 héritent du RGB · du texel A>0 le plus proche · dans le MÊME bloc 4×4. · Aucun pixel visible changé ; · fin du gaspillage BC7/ASTC !

### Format DDS DX10 final et repli à 2% par texture

Les quatre consoles partagent un même conteneur DDS DX10 final, construit par `texpack.py` + `texpack_codec` (enveloppe C++ compilée autour des encodeurs BC7/ASTC). Chaque texture porte une chaîne de mips complète jusqu'à `1×1` (RGB pondéré par l'alpha ; alpha haut-gauche pour la règle MSB PS2, alpha moyen ailleurs) et des métadonnées NPSP dans les mots réservés de l'en-tête `32..68` (alpha max intégré, magique `0x5053504E`, version `2` compressée / `3` exception d'origine, dimensions logiques, alpha max/min décodé mesuré et drapeaux d'intégration PS2).

*Figure 6 — Le contrat DDS DX10 final et le contrôle d'exception à 2% RMS par texture. Un dégradé difficile ou une bande d'interface se replie seul en DDS RGBA8 marqué avec tous ses mips, sans jamais retenir ni alourdir le reste du pack.*

> Libellés du schéma: CONTRÔLE QUALITÉ PAR TEXTURE ET CONTRAT DDS DX10 FINAL (texpack.py) · Palier PNG + intégr. · • GC : alpha≥252 → 255 · • PS2 : hd_fix + MSB · • Chaîne de mips complète · Compresser + mesurer · PC : BC7 (DXGI 98, q=2) · Android : ASTC 4×4 (134) · Vérif. décodage U8 + FP16 · Contrôle par texture · RMS RGB ≤ 2% (≥33.98 dB) · RMS alpha ≤ 2% · et W%4==0, H%4==0* · PASS · Publier en DDS DX10 compressé · NPSP v2 · word56=0 · DXGI 98 or 134 · FAIL · Publier DDS marqué pixels d'origine · NPSP v3 · word56=1 · RGBA8 (DXGI 28) · SEULE cette texture se replie ; pas de PNG publié. · *Les textures non alignées sur 4×4 sur GC/PS2/GBA sont publiées en DDS marqué aux pixels d'origine (« alignement de bloc »), comptées à part des exceptions de qualité à 2% RMS.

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

*Section 06 · Reproductibilité et preuve en jeu*

## Scellement reproductible, couverture et preuve en jeu

Un zip dont le build se termine n'est *pas* la preuve qu'un pack fonctionne. Chaque pack doit passer quatre vérifications objectives avant toute publication :

1. **Scellement déterministe et relecture (`texpack_seal.py` + `texpack_dist.py`) :** chaque DDS sur disque doit correspondre à son `output_sha256` dans le journal. Sortez tous les champs dépendant de l'exécution (`generated`, `host`, `elapsed_seconds`, chemins locaux) vers `seal.json`, apposez `"sealed": "texpack-seal-v2"`, vérifiez que `"game"` et `"keys_version"` figurent dans les 16 premiers KB de `manifest.json` (pour que l'analyseur rapide du lanceur les trouve), écrivez des membres `ZIP_STORED` triés avec l'horodatage fixe `1980-01-01 00:00:00` et le mode `0644`, puis relisez tout le zip octet par octet. Exactement les mêmes entrées produisent exactement le même SHA-256 sur n'importe quelle machine, n'importe quel jour.
2. **Vérification pack contre masters et du chargeur de clés :** vérifiez que chaque clé produite renvoie au master d'origine consigné (cela attrape les mauvaises variantes de palette qui partagent une clé — comme sur 6 textures de Tenkaichi 3) et lancez la vraie vérification du chargeur C++ sur le zip extrait (100% des recherches positives trouvées, 100% des sondes négatives en échec).
3. **Couverture statique de tout l'inventaire (≥ 96.5%) :** calculez `replaced_in_pack / static_inventory_total` et donnez explicitement les deux nombres. Recoupez avec les clés journalisées pendant un vrai combat ou une vraie course (p. ex. 334/334 clés statiques de course sur Ridge Racer 2 ; 99.517% de draws trouvés sur un échantillon mis à part pour Taiketsu).
4. **Preuve dans le vrai lanceur (PC + Android 2×-Lite) :** ne testez jamais par variable d'environnement ni par lancement direct de l'hôte (cela masque les liens cassés du manifeste du lanceur !). Liez le zip via la vraie interface du lanceur, lancez un vrai combat ou une vraie course (les menus ne sont pas une preuve), confirmez qu'aucun travail de texture HD n'a lieu à la volée sur le thread du moteur de rendu, et inspectez visuellement les bords de l'interface, les découpes d'alpha et les costumes, sur PC comme sur une console portable Android exécutant `-Android-2x-lite`.

*Section 07 · Manuel de survie*

## 14 pièges, appris à la dure, qui cassent les packs de textures

Chaque piège ci-dessous s'est réellement produit pendant nos productions sur 24 jeux et a coûté de vraies heures avant que nous n'en fassions une vérification automatique. Lisez cette liste avant de lancer votre premier agrandissement.

- **1. Des dumps faits en jouant déguisés en extraction** *(GBA / TriBA)* Dumper les textures en jouant rate les salles non visitées, les costumes alternatifs et les phases de boss — le compte grossit à chaque partie (+5,570 sur une seule démo d'attente !) sans dénominateur. Construisez toujours d'abord l'inventaire statique de la ROM ou du disque (couverture ≥96.5%).

- **2. Copier la règle d'alpha d'un autre jeu** *(Bleach vs Tag Team)* Tag Team envoie 128 comme opaque, donc son pack garde 128. Bleach stocke 128 sur le disque mais remet à l'échelle en `min(255, a*255//128)` avant l'envoi au GPU. Appliquer à Bleach la règle 128 de Tag Team a rendu les personnages à moitié transparents et cassé toutes les clés de palette.

- **3. Un redimensionnement prémultiplié qui efface le RGB caché** *(GC et GBA)* Le `Image.resize()` standard sur du RGBA prémultiplie par l'alpha, ce qui noircit le RGB caché sous `A=0` et crée des liserés sombres sur les paliers inférieurs. Séparez toujours les canaux RGB et alpha L, et redimensionnez-les à part (`repair.py`).

- **4. Un alpha 252–254 issu de l'agrandissement qui fait échouer le test d'alpha de l'interface** *(Budokai 1)* Les outils d'agrandissement neuronaux laissent 252–254 sur les bords opaques. Les shaders d'interface GameCube qui testent `alpha == 255` transforment ces pixels en trous dentelés. Intégrez `alpha ≥ 252 → 255` via `alpha_snap: 252` dans le profil de pack GC.

- **5. Un padding cyclique qui fait baver les bords des glyphes** *(Tag Team)* Le padding cyclique convient aux tuiles de sol sans raccord, mais sur les glyphes de texte et les icônes du HUD, il copie les traits du bord droit sur le bord gauche. Utilisez toujours un padding par réplication (par bord) pour l'interface, les logos, les portraits et les glyphes.

- **6. Largeur/hauteur stockées ≠ taille de la clé du moteur de rendu** *(RR2 et Another Road)* Les textures PSP dont les dimensions ne sont pas des puissances de deux complètent le pas de ligne à 16 B et la hauteur à 8 lignes. Hasher les tailles stockées naïves a raté 292 clés sur Ridge Racer 2 et 218 sur Another Road. Recoupez les clés avec la propre fonction de clé du moteur de rendu.

- **7. Étalement des couleurs absent sous l'alpha découpé** *(Ridge Racer 2)* Les découpes de feuillage et de flèches de route avec un RGB noir sous `A=0` décalent les bords une fois agrandies et mipmappées (décalage de bord de `+2.56 px`). Étaler le RGB visible sous les texels transparents a réduit le décalage à `-0.41 px`.

- **8. Couper net un alpha doux à 128** *(Tag Team)* Le mélange B18 d'origine seuillait l'alpha à 128, déchiquetant les dégradés doux de fumée, d'aura et de lueur. Réservez les coupes d'alpha nettes aux seules tuiles GBA à alpha binaire ; utilisez `b18s` à alpha doux sur PSP et PS2.

- **9. Trop de replis PSP sans CLUT** *(Pipeline PSP)* N'écrivez une clé de repli sans palette que lorsque *deux palettes ou plus* partagent exactement les mêmes texels. Ajouter des replis aux textures à palette unique masque les bugs de palette et provoque des échanges de costume erronés.

- **10. Franchissement du bit 7 (MSB) de l'alpha PS2 et RGB sous A=0** *(IW, SDBZ, BT3, UN5)* Une dérive de 1 LSB de l'agrandissement, de `0x80` à `0x7F`, bascule le bit 7 du GS et troue les modèles ou casse les passes de contour. Intégrez `ps2_fixup.hd_fix` hors ligne et affinez les blocs dont le décodage BC7/ASTC franchit `0x80`.

- **11. Bavure des mips sur les planches GBA et ringing BC7** *(SABA et KirBA)* Les planches de sprites compressées font baver les tuiles 8×8 adjacentes à partir du mip 1. Découpez les planches en textures DDS isolées par tuile (`gba_tile_split.py`) et remplissez les texels `A=0` avec le RGB visible le plus proche dans le même bloc 4×4.

- **12. Traiter la règle des 2% comme un échec de tout le pack** *(Shin Budokai)* Avoir 186 textures au-delà de 2% RMS ne fait PAS échouer le pack — ces 186 sont publiées en exceptions DDS RGBA8 non compressées et marquées, tandis que les ~90% restantes restent compressées. Rapportez le nombre d'exceptions ; ne relâchez jamais la règle et ne faites jamais échouer tout le pack.

- **13. Reconstruire les masters à partir de packs ou de WebP** *(SSW, BT3, UN5)* Reconstruire les masters 4× à partir d'un palier inférieur ou d'un WebP avec perte n'a retrouvé que 1 image sur 346 dans Supersonic Warriors. Les masters sont des sources sacrées, sans perte, figées par hash ; produisez toujours chaque palier et chaque DDS directement à partir des masters d'origine.

- **14. Donner des tailles non alignées sur 4×4 aux codecs GPU** *(GC et PS2)* WebGPU et le chargeur PS2 rejettent les dimensions de bloc complétées sur les textures dont la largeur ou la hauteur logique n'est pas un multiple de 4. Envoyez automatiquement les textures de niveau 0 non alignées vers un DDS RGBA8 marqué aux pixels d'origine (`block alignment`).

*Section 08 · Référence de terrain sur 24 portages natifs*

## Matrice de référence de terrain des packs de textures sur 24 jeux

Avant de concevoir un pipeline pour un nouveau jeu, trouvez ci-dessous le titre publié le plus proche du vôtre (même console, puis même famille d'archives/conteneurs ou même comportement d'alpha) et adoptez ses réglages et ses leçons éprouvés.

### GameCube · 3 portages publiés (GD7E70 · GZ3E70 · GZEE70)

| Console | Jeu et ID | Source statique et échelle | Contrat de clé | Contrat d'alpha | Recette de modèle et leçon clé |
|---|---|---|---|---|---|
| [GameCube] | **DBZ: Budokai**GD7E70 | ISO statique (.act/.acb/.cdd/TPL ; 5,281 uniques) | `tex1_ + TLUT [lo..hi]` | Opaque 255 + arrondi ≥252 ; paliers en RGB droit | 4xHDCube4Compact (fp16) ; correction de l'alpha HUD 252–254 et de 4,104 masters à RGB caché |
| [GameCube] | **DBZ: Budokai 2**GZ3E70 | ISO statique (.act/.acb/.cdd ; 6,677 uniques) | `tex1_ + TLUT [lo..hi]` | Opaque 255 + arrondi ≥252 ; paliers en RGB droit | 4xHDCube4Compact ; 6,079 masters à RGB caché réparés par Lanczos à canaux séparés |
| [GameCube] | **DBZ: Sagas**GZEE70 | Archive statique du disque + union à l'exécution (4,167 uniques) | `tex1_ + TLUT [lo..hi]` | Opaque 255 + arrondi ≥252 ; paliers en RGB droit | 4xHDCube4Compact (tuile 256+32, padding cyclique 16) ; packs BC7 et ASTC 4×4 |

### Game Boy Advance · 10 portages publiés (2 TNRP · 3 SABA · 2 KirBA · 3 TriBA)

| Console | Jeu et ID | Source statique et échelle | Contrat de clé | Contrat d'alpha | Recette de modèle et leçon clé |
|---|---|---|---|---|---|
| [GBA] | **DBZ: Taiketsu (modèle)**BDBE70 | Carte statique de toute la ROM + table d'anim. @0x6fc9c0 + balayages | `8×8 RGBA FNV-1a (A=0 zeroed) · NAGBMAP1` | Binaire {0,255} ; réparation en RGB droit (25,690 masters) | Standard GBA : comptabilité des octets de la ROM, relevé de draws sur échantillon mis à part 99.517%, mélange B18 0.823 |
| [GBA] | **DBZ: Supersonic Warriors**AZJE70 | Table statique des combattants @0x608004 + LZ77 + dumps | `8×8 RGBA FNV-1a · NAGBMAP1 (23,456 char)` | Binaire {0,255} ; paliers en RGB droit | Chaînes par classe (pp, pp-checker, hdcube-blend, gtav) ; pas de mélange B18 |
| [GBA] | **Sonic Advance**ASOE78 | Inventaire statique de la ROM (68,441 tuiles, borne 96.75%) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binaire {0,255} vérifié par sonde à l'exécution | spr : pp60rb40+B18 ; bg/métatuiles : dd-usv2+B18 ; DDS par tuile + RGB caché du plus proche |
| [GBA] | **Sonic Advance 2**A2NE78 | Inventaire statique de la ROM (120,015 tuiles, borne 98.11%) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binaire {0,255} vérifié par sonde à l'exécution | 11,328 planches fusionnées ; 5 unités mono-pak avec leur propre index.tsv ; sample40 pré-approuvé |
| [GBA] | **Sonic Advance 3**B3SE78 | Inventaire statique de la ROM (121,937 tuiles, borne 98.37%) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binaire {0,255} vérifié par sonde à l'exécution | 16,080 fichiers fusionnés (9,677 spr / 6,403 bg) ; couverture du pack 98.27% |
| [GBA] | **Kirby: Amazing Mirror**B8KE01 | Inventaire statique de la ROM (143,272 non uniformes) + balayages | `8×8 RGBA FNV-1a + 364 4-neighbor contexts` | Binaire {0,255} (vérifié par agb_alpha_probe) | Bug de comptage du masque de chargement 11 bits attrapé ; 820,348 entrées de tuile simples + 364 avec contexte |
| [GBA] | **Kirby: Nightmare in Dream Land**A7KE01 | Inventaire statique de la ROM (124,514 tuiles, 96.67% placées) | `8×8 RGBA FNV-1a + 635 4-neighbor contexts` | Binaire {0,255} (alpha envoyé audité) | 33 flux mono-pak séparés ; rails Air Grind procéduraux explicitement exclus |
| [GBA] | **Zelda: A Link to the Past**AZLE01 | Ancien pack de planches GBA (ses leçons ont mené à la règle statique) | `8×8 RGBA FNV-1a · NAGBMAP1 + LUT curve` | Binaire {0,255} ; LUT couleur ALTTP intégrée | A montré pourquoi l'extraction en jouant dérive — à l'origine de la règle d'inventaire statique ≥96.5% |
| [GBA] | **Zelda: Four Swords**AZLE01 | Cartouche AZLE01 partagée (parcours multijoueur séparé) | `8×8 RGBA FNV-1a · NAGBMAP1 + FS LUT` | Binaire {0,255} ; LUT couleur FS_TMC intégrée | Une cartouche multijeu exige une comptabilité séparée par parcours et un dédoublonnage des tuiles après intégration des LUT |
| [GBA] | **Zelda: The Minish Cap**BZME01 | Ancien pack de planches GBA (associé à ALTTP/FS) | `8×8 RGBA FNV-1a · NAGBMAP1 + TMC LUT` | Binaire {0,255} ; LUT FS_TMC_DARK/BRIGHT | A démontré l'intégration de LUT couleur 5 bits linéaires par morceaux avant la compression par blocs |

### PlayStation Portable · 6 portages publiés

| Console | Jeu et ID | Source statique et échelle | Contrat de clé | Contrat d'alpha | Recette de modèle et leçon clé |
|---|---|---|---|---|---|
| [PSP] | **Gundam vs. Gundam NEXT PLUS (modèle)**NPJH50107 | 4 AFS → XOR par mot → .pzz → GIM (3,456 uniques, 0 échec) | `KEYS-V2 swizzled 16×8 pitch (0 fallbacks)` | 0..255 complet (M=255 ; jamais 0x80) | Standard PSP 2.2/2.4 : C1 + sol gtav_b18s ; BC7/ASTC préchargés ; 37/3,453 exc. à 2% |
| [PSP] | **Bleach: Heat the Soul 7**NPHG00087 | 707 FPK → PRS → TIM2/TTD (3,580 uniques, 0 inexpl.) | `KEYS-V2 tight linear rows + GE palette banks` | Disque 0..128 → GE min(255, a*255//128) + permutation T8 | A enseigné la leçon d'alpha n° 1 : mesurer d'abord l'envoi réel au GPU via un pack sonde à miss-log |
| [PSP] | **DBZ: Tenkaichi Tag Team**ULUS10537 | PACKFILE.BIN unique (14,097 entrées, 71,391 zlib) | `KEYS-V2 level-0 TSIZE; multi-palette fallback` | M par image conservé (beaucoup d'opaques à 128) ; b18s doux | A enseigné le b18s à alpha doux (pas de coupe nette à 128) et le padding par bord sur les bandes de glyphes |
| [PSP] | **DBZ: Shin Budokai**ULUS10081 | 5 AFS → banques #AMT + EBOOT (1,524 uniques) | `KEYS-V2 stride×padded rows (9 fallbacks)` | M par image de Tag Team conservé (b18s doux) | A enseigné la règle des 2% par texture (186 exceptions rapportées, jamais traitées comme un échec du pack) |
| [PSP] | **DBZ: Shin Budokai Another Road**ULUS10234 | 8 AFS → banques #AMB/#AMT (2,431 uniques, 0 inexpl.) | `KEYS-V2 stride×padded rows (32 fallbacks)` | M par image de Tag Team conservé (b18s doux) | 218 clés au mauvais pas attrapées tôt ; 99.54% de draws réels trouvés, prouvés via un canonicaliseur |
| [PSP] | **Ridge Racer 2**UCES00422 | Table de blocs EBOOT → RRP.DAT byte-LZ → .RTS/.RCS | `KEYS-V2 padded pitch & ceil-8 height (5,445)` | M par image conservé ; remplissage RGB des découpes obligatoire | 292 clés NPOT différaient de la taille stockée ; le remplissage couleur des découpes a supprimé le décalage des bords |

### PlayStation 2 · 5 portages publiés

| Console | Jeu et ID | Source statique et échelle | Contrat de clé | Contrat d'alpha | Recette de modèle et leçon clé |
|---|---|---|---|---|---|
| [PS2] | **Ultimate Ninja 5 (modèle)**SLES55605 | DATA.CVM brouillé → gzip → CCS (9,962 uniques) | `KEYS-V2 Rule B (alpha-0 CLUT) + @fullclut` | ps2-un5 : msb=2, own_alpha, a0=off ; 0x80 opaque | Modèle PS2 2.2/2.4 : intégration hd_fix hors ligne, 17 rampes ignorées, zips reproductibles à l'octet près |
| [PS2] | **Yu Yu Hakusho Forever**SLPS25499 | DATA.DAT (839 entrées) → LZ LGTX/EBTX (2,682 uniq.) | `KEYS-V2 Rule A (full CLUT, 2,625 keys)` | Règles PS2 (a) et (b) ; 0x80 opaque | Vérification en combat 3D réel (1,901 images / 591,759 draws de texture adossés à un envoi) |
| [PS2] | **DBZ: Budokai Tenkaichi 3**SLUS21678 | AFS + BPE → TexFile/TexEntry (13,225 uniques, 0 inexpl.) | `KEYS-V2 Rule B (876 toon ramps pass-through)` | ps2-bt3 : msb=2 + own_alpha à ±8 près, a0=off | 6 bugs de palette à clé partagée attrapés par la vérification pack contre masters ; inter-GPU ≤1/255 |
| [PS2] | **DBZ: Infinite World**SLUS21842 | Banques #AMT USR du disque (2,788 banques, 8,465 uniques) | `KEYS-V2 Rule A + 106 CLUT-free fallbacks` | ps2-iw : msb=1 + a0=on (7,427 textures bornées) | 1,086 textures entièrement à alpha 0 préservées ; 4,722 originaux recadrés traités proprement |
| [PS2] | **Super Dragon Ball Z**SLUS21442 | Chiffrement GAME.DAT / INFO.DAT → FPIX/XPIX/TIM2 (1,443) | `KEYS-V2 Rule A + 5 CLUT-free fallbacks` | ps2-sdbz : règles (a) et (b), msb=1 + a0=on (579) | Premier pack PS2 à intégrer proprement les règles (a) et (b) ; le validateur accepte la valeur de borne 0x7F |

*Section 09 · Code complet et réutilisable de la boîte à outils Nimbus*

## Modules de référence réutilisables (ligne par ligne, dans l'ordre de lecture)

Voici la boîte à outils Nimbus réutilisable, complète et autonome, nécessaire pour hasher les clés, produire les paliers en couleur droite, découper les tuiles GBA, intégrer les corrections GS PS2, valider les packs DDS DX10 avec le contrôle à 2% RMS par texture, et sceller des zips de publication reproductibles pour un **tout nouveau jeu** sur les quatre consoles. Les dépendances tierces (`numpy`, `Pillow`, encodeurs BC7/ASTC) sont nommées, jamais reproduites ; tous les chemins propres à un jeu sont paramétrés.

**Listing — 1. xxh64.py — Hacheur de clés XXH64 en Python pur (graine 0)** (Python 3 · 26 lignes)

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

**Listing — 2. gx.py — Tailles de blocs GX GameCube, plage TLUT contiguë et nommage des clés tex1_** (Python 3 · 88 lignes)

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

**Listing — 3. repair.py — Production des paliers inférieurs en couleur droite, alpha séparé (4x → 3x / 2x)** (Python 3 · 185 lignes)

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

**Listing — 4. gba_tile_split.py — Découpeur de tuiles GBA NAGBMAP1, intégrateur de LUT et remplissage du RGB caché par bloc 4×4** (Python 3 · 198 lignes)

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

**Listing — 5. ps2_fixup.py — Borne MSB de l'alpha GS PS2 hors ligne exacte au bit près, restauration du RGB sous A=0 et chaînes de mips** (Python 3 · 83 lignes)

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

**Listing — 6. texpack.py (contrat central) — Validateur DDS DX10, contrôle à 2% RMS, réécriture des fichiers annexes et planificateur des variantes PS2** (Python 3 · 186 lignes)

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

**Listing — 7. Contrats de profil par console (gc / gba / gba-tiles / psp / ps2)** (JSON · 54 lignes)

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

**Listing — 8. texpack_seal.py — Scelleur de packs déterministe et reproductible (texpack-seal-v2)** (Python 3 · 101 lignes)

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

**Listing — 9. texpack_dist.py — Empaqueteur ZIP stocké reproductible 1980-01-01 et relecture exacte à l'octet près** (Python 3 · 54 lignes)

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

<!-- Chapitre 7: Son et cinématiques -->

*Chapitre 7 · Son et cinématiques*

# Son et cinématiques

Un portage qui a la bonne image mais le mauvais son donne toujours l'impression d'être cassé. Ce chapitre montre comment nos portages reproduisent exactement le matériel audio de chaque console, en arithmétique entière et en temps virtuel, pour que le son soit identique sur un PC et sur un téléphone. Il explique pourquoi l'audio fait partie du déterminisme et de chaque état sauvegardé, comment le bon décodeur est choisi par un outil plutôt que par un nom de fichier, et comment les cinématiques restent celles du jeu pendant qu'une couche partagée y substitue des images HD.

GameCube · mixeur DSP · GBA · PWM + PSG · PSP · SAS + codecs · PS2 · SPU2 + IOP · Packs de cinématiques HD · Code de référence réutilisable inclus

*Section 01 · Principes d'ingénierie fondamentaux*

## Le son fait partie de l'état du jeu

Les jeux attendent leur son. Un séquenceur avance sur l'horloge audio, une scène cinématique attend la fin d'une réplique, une boucle de streaming décide quoi charger ensuite selon l'avancement de la lecture. L'audio n'est donc pas quelque chose que l'on peut jouer « à peu près juste » : si le modèle dérive, le jeu dérive, et deux appareils dans une partie en ligne ne sont plus d'accord. Chaque modèle audio de ce chapitre suit quatre règles :

**Arithmétique entière.** Le processeur sonore de la PS2, les voix de la PSP, le mixeur de la GameCube et le décodeur du flux disque n'utilisent que l'arithmétique entière, avec des décalages écrits explicitement pour qu'aucune gestion des nombres négatifs par un compilateur ne puisse modifier un échantillon. Les décodeurs audio compressé de la PSP utilisent des flottants, mais dans un ordre fixe, avec la contraction désactivée et des tables stockées sous forme de motifs binaires, si bien qu'ils sont identiques au bit près partout.

**Temps virtuel.** Rien ne lit l'horloge de l'hôte. Le processeur d'E/S de la PS2 ne tourne que depuis l'ordonnanceur du CPU principal, à raison d'un échantillon tous les 6,144 cycles du CPU principal (48 kHz). La sortie de la PSP se réveille à des instants virtuels exacts, à 44.1 kHz. Le son de la GBA est piloté par des horodatages en cycles fournis par l'hôte.

**Dans chaque état sauvegardé.** Chaque voix, enveloppe, tampon circulaire et enregistrement de décodeur est sauvegardé et restauré. Un état de départ capture tout cela dans un instantané, donc **toute modification d'un modèle sonore impose de refaire chaque état de départ**.

**Bruyant, jamais silencieux.** Un microcode non pris en charge, un composant audio manquant ou un format inconnu arrête l'exécution avec un message. Un repli silencieux a un jour masqué un composant manquant, jusqu'à ce qu'une comparaison d'empreintes avec une autre plateforme le révèle.

*Figure 1 — Exact jusqu'à la dernière étape : seul le rééchantillonneur de l'appareil se trouve hors du jeu déterministe.*

> Libellés du schéma: DU CODE INVITÉ AU HAUT-PARLEUR · EXACT JUSQU'À LA DERNIÈRE ÉTAPE · 01 · CODE INVITÉ · Séquenceur, lecteur de flux · et mixeur du jeu, liftés · 02 · MODÈLE MATÉRIEL · Entier, en temps virtuel, · sauvegardé dans chaque état · 03 · TAMPON DE L'HÔTE · Environ 40 ms en file, · un hash de chaque échantillon · 04 · APPAREIL · Rééchantillonné à la fréquence de · l'appareil ; seule étape inexacte · Tout ce qui précède le tampon de l'hôte est identique au bit près sur x86-64 et arm64, et le hash du tampon le prouve.

*Section 02 · GameCube*

## GameCube : le DSP, modélisé en natif

Sur GameCube, les mixeurs, le streaming et le séquenceur musical du jeu sont du code invité recompilé. Ce que l'hôte fournit en natif, c'est le DSP auquel le jeu parle : la boîte aux lettres, le microcode que le jeu envoie, le mixeur de voix que ce microcode aurait exécuté, la temporisation DMA de la mémoire d'échantillons et le décodeur de l'audio lu en flux directement depuis le disque.

**Identifier le microcode, puis le servir.** Le jeu envoie le microcode DSP par la boîte aux lettres. L'hôte le hache et le recherche dans un catalogue de 30 empreintes connues réparties en cinq familles. Seule la famille utilisée par nos jeux est implémentée ; toute autre arrête l'exécution. Budokai et Sagas envoient un microcode de 7,872 octets, Budokai 2 un autre de 7,936 octets, et les deux sont servis par le même mixeur.

**Le mixeur.** 160 échantillons par liste de commandes (5 ms à 32 kHz), 9 bus, un décodage ADPCM avec un prédicteur sur 11 bits borné à ±32,767, un rééchantillonneur polyphasé à 4 coefficients et un compresseur, avec un chemin vectoriel pour la vitesse. Le message de fin de liste revient après un nombre fixe de cycles, comme le ferait celui du vrai DSP.

**L'audio lu en flux depuis le disque.** Un bloc disque de 32 octets devient 28 échantillons stéréo grâce à quatre filtres ADPCM et un décalage explicite arrondi vers le bas (imprimé en Section 11). L'hôte lit le disque à travers un cache de 32 KiB.

**Pourquoi le thread de travail est désactivé.** Le mixage sur un second thread a été essayé. Son échéance était exprimée en cycles invités, et le saut des temps d'inactivité fait avancer le temps invité par grands blocs : le thread du CPU a donc attendu 41,622 fois (3.2 s) et perdu 9.3% de vitesse. Il reste désactivé par défaut.

*Section 03 · Game Boy Advance*

## Game Boy Advance : PWM, FIFO et PSG

Le son de la GBA est entièrement natif : deux FIFO direct-sound de 32 octets alimentées par DMA quand elles se vident, des débordements de timer fournis par l'hôte qui cadencent la sortie des échantillons, et les quatre canaux de tonalité classiques (deux carrés, onde, bruit) avancés par événements plutôt qu'à chaque échantillon. La période PWM donne 32,768 Hz par défaut. L'état complet est un bloc versionné de 537 octets à l'intérieur de l'instantané de la machine, et son chargement vérifie chaque champ. Un hôte qui transmet un instant antérieur au précédent reçoit une erreur, pas une supposition.

*Section 04 · PSP*

## PSP : voix, codecs et un composant séparé

**Sortie et voix.** Huit canaux de sortie plus une seconde sortie, sur une horloge à 44.1 kHz, avec un tampon circulaire de 16,384 frames et une conversion exacte entre nanosecondes et frames. Le processeur de voix fait tourner 32 voix au format ADPCM de la console, avec un rééchantillonnage linéaire à fraction sur 12 bits. Une sortie bloquante se réveille à un instant virtuel exact (imprimé en Section 11).

**Les formats compressés.** Les jeux stockent musique et voix dans les formats audio compressés propres à la console : un ancien format simple et un format plus récent. Le format simple dispose d'un décodeur clean-room dans l'arborescence des sources. Le plus récent est décodé par notre propre code de synthèse avec un composant construit séparément, qui est construit pour chaque plateforme sur la machine de build et n'est jamais versionné dans le dépôt.

**Un outil décide, pas un nom de fichier.** Le besoin du composant pour un jeu est décidé par un outil de détection des besoins à partir de deux types de preuves : le code du jeu appelle le décodeur, *et* le disque contient des données dans ce format, recherchées aussi à l'intérieur des archives. Un jeu qui a besoin du composant et ne l'a pas s'arrête bruyamment ; le silence n'est permis que par une option de développement.

**Mesures.** Tag Team : 8,318 flux sur 8,318 décodés avec 0 erreur, à au plus 1 LSB de la référence, environ 710× le temps réel sur x86 et 284× sur le RP5. Another Road : 1,439 flux sur 1,439 au format récent, PCM identique à l'octet près sur x86 et arm64.

*Section 05 · PlayStation 2*

## PlayStation 2 : le SPU2 et le processeur d'E/S

Sur PS2, les pilotes sonores tournent sur le processeur d'E/S sous forme de modules chargés depuis le disque. Ces modules sont liftés comme l'exécutable principal, liés à nouveau à partir du disque du joueur lui-même et vérifiés par hash quand le jeu les charge. Sous eux se trouve un modèle natif, uniquement entier, du processeur sonore : deux cœurs de 24 voix, 2 MB de mémoire d'échantillons, des enveloppes ADSR, l'ADPCM, une table d'interpolation gaussienne de 512 entrées et une réverbération avec un filtre à demi-fréquence à 39 coefficients. Un bloc de statistiques compte tout ce que le modèle ne couvre pas, si bien qu'un manque est visible au lieu d'être silencieux.

| Mesure | Résultat |
|---|---|
| Multiplateforme | Le même hash audio aux 55 points de contrôle sur x86, Windows et arm64 |
| Table d'interpolation | 512 entrées sur 512 correspondent à la table publiée |
| Coût | Tout le chemin audio reste sous 0.5% d'une image de combat |
| Une correction de bascule | Un hash Infinite World sur 42,000 images inchangé par la correction de la bascule de boucle |

*Section 06 · Sortie*

## Du modèle au haut-parleur

Chaque console remet ses échantillons à la sortie audio du moteur de rendu partagé : un flux par canal, rééchantillonné à la fréquence de l'appareil, qui abandonne des blocs si plus de 150 ms sont un jour en file. Les hôtes PS2 et PSP cadencent leurs propres tampons circulaires en amont : environ 40 ms en file, plafonnés à 120 ms, avec un silence amorcé une seule fois après une pénurie. Le tampon de la PS2 est vidé toutes les 4 ms sur son propre thread et hache chaque échantillon qu'il produit ; c'est ainsi que l'identité entre architectures est prouvée.

> **Android en arrière-plan**
>
> Quand l'application passe en arrière-plan, les flux audio sont fermés, pas mis en pause : un flux en pause gardait le chemin audio de l'appareil éveillé. Au retour, un fondu d'entrée de 10 ms est appliqué.

*Section 07 · Vidéo animée*

## Cinématiques : le jeu les joue, nous remplaçons les images

Nous ne remplaçons jamais le lecteur de cinématiques d'un jeu. Le jeu recompilé lit, décode et cadence toujours sa propre cinématique et joue son propre son. L'hôte indique seulement **quelle cinématique et quelle image** sont à l'écran, et le moteur de rendu remplace toute cette image par l'image HD correspondante d'un pack de cinématiques. Si l'image HD a plus de deux images de retard, l'original s'affiche à la place : un appareil lent ne bloque donc jamais le jeu.

| Console | Sur le disque | Comment l'hôte connaît l'image |
|---|---|---|
| [GameCube] | Un format vidéo sous licence, décodé par le code natif du jeu lui-même | Parcourt la table des fichiers au démarrage pour trouver les plages des cinématiques ; trouve la structure du lecteur en RAM par sa largeur, sa hauteur et son nombre d'images, et lit son numéro d'image à chaque trame |
| [PSP] | Du H.264 dans le conteneur vidéo de la console, décodé par notre couche système avec un décodeur open source | Une image affiche l'image P exactement quand elle prend sa texture dans le tampon où P a été décodée ; rien n'est compté ni deviné |
| [PS2] | Des flux MPEG-2, décodés par le code du jeu lui-même sur l'unité de traitement d'image modélisée | Image = la k-ième image complète convertie depuis le début de la cinématique, affichée quand l'envoi graphique lit son tampon |
| [GBA] | Pas de vidéo | Un parcours de toute la ROM le prouve |

Pour garder les états sauvegardés exacts pendant la lecture d'une cinématique, la couche PSP renvoie au décodeur, après un chargement, les octets depuis la dernière image clé. Sur PS2, les rapports de cinématique sont mis en file avec l'image à laquelle ils appartiennent, si bien qu'un rapport s'applique exactement à cette image.

*Section 08 · Cinématiques HD*

## Packs de cinématiques HD

**Comment un pack est fabriqué.** Extrayez chaque cinématique en images PNG et en audio sans perte. Agrandissez 4× avec un seul modèle en une seule passe, puis encodez deux fois : AV1 pour PC et HEVC pour Android. Le nombre d'images doit être égal à celui du disque, et le PSNR RGB doit atteindre 36 dB sur la première, la médiane et la dernière image. Les scènes cinématiques plus petites peuvent d'abord être centrées sur une image noire pleine taille.

**Comment un pack est associé.** Un manifeste nomme le jeu et chaque cinématique avec ses images, sa taille et sa fréquence. Le lanceur a un emplacement de cinématiques par jeu et n'accepte un pack que par l'identifiant de jeu du manifeste, jamais par le nom de fichier. Le bureau prend le pack AV1, Android le pack HEVC, et chacun refuse l'autre.

**La règle.** Chaque jeu qui a des cinématiques a des cinématiques HD, décodées par le matériel sur Android, et les cinématiques d'un jeu ne tournent jamais sous le temps réel sur un appareil pris en charge. L'AV1 logiciel coûtait 79 ms (RP5) et 152 ms (RG Slide) de CPU par image ; le HEVC matériel 5.6 et 33.7 ms. Voilà pourquoi Android utilise le HEVC.

**Calibrage sur Android.** Au chargement du pack, le lecteur décode une image de deux façons et n'utilise le chemin le plus rapide que si les deux sont égales à l'octet près. Le décodeur d'une console portable écrivait un format en tuiles que le lecteur lisait comme linéaire, ce qui donnait une image verte stroboscopique, jusqu'à ce que le calibrage le détecte.

| Jeu | Cinématiques | Images |
|---|---|---|
| [GC] Sagas | 52 | 57,999 (pack en 2560×1920, AV1 1.30 GB) |
| [PS2] Yu Yu Hakusho Forever | 77 | 83,436 |
| [PS2] Infinite World | 38 | 56,845 |
| [PS2] Ultimate Ninja 5 | 11 | 25,654 |
| [PSP] Ridge Racer 2 | 14 | 39,185 (quatre intros en différentes langues partagent un fichier : identiques au pixel près sur 1,710 images) |

*Section 09 · Manuel de survie*

## Pièges qui ont coûté de vraies heures

- **1. Cinq heures d'essais et d'erreurs** *(PSP · Bleach)* Le décodage joint-stereo a été deviné pendant cinq heures sans lire les références. Les cinq bits qui suivent le gain latéral sont un compte tonal, pas du remplissage. Lisez d'abord le format.

- **2. Un codec choisi d'après un nombre de fichiers** *(PSP · Bleach)* Les flux étaient lus comme le format récent ; l'outil de détection des besoins indiquait le format simple. Interrogez l'outil.

- **3. Un repli silencieux** *(PSP · Ridge Racer 2)* Musique et voix étaient muettes sur les paquets de test Linux et Windows ; seule une différence d'empreinte avec Android l'a montré. Les composants manquants arrêtent désormais l'exécution bruyamment.

- **4. Des cinématiques cachées dans une archive** *(PSP · Gundam)* L'outil de détection des besoins ne regardait que les fichiers vidéo de premier niveau ; le jeu a donc été publié sans le composant audio et s'arrêtait à chaque cinématique sur les ordinateurs de bureau. Il cherche désormais à l'intérieur des archives.

- **5. Un état de départ créé avant une correction du son** *(PS2 · Super DBZ)* La correction de la boucle a été intégrée, mais Quick Play continuait de répéter des mots jusqu'à ce que l'état de départ soit refait. Refaites chaque état après toute modification du son.

- **6. Des sons à jouer une fois qui bouclaient sans fin** *(PS2 · SPU2)* La bascule de boucle était effacée au key-on différé au lieu de l'être à l'écriture du registre.

- **7. Aucun effet sonore ne démarrait jamais** *(PSP · voix)* « Lecture terminée » seul faisait paraître chaque voix occupée ; un drapeau de fin de son unique doit terminer la voix même quand la boucle est activée.

- **8. Les vraies données utilisent des filtres absents de la spécification** *(PSP · Ridge Racer 2)* Des octets d'en-tête écrits dans le tampon circulaire des voix ressemblaient à des filtres ADPCM au-dessus de 4 et arrêtaient une course après 7m44s. Ils sont désormais décodés comme le filtre 0 et comptés.

- **9. Une cinématique qui finissait deux fois trop tôt** *(GC et PS2)* Les lecteurs lisent en avance : une cinématique se termine donc 20 trames après l'arrêt de son numéro d'image, pas à l'arrêt des lectures disque. Sur PS2, l'appel de fin coupait autrefois la dernière image, jusqu'à ce que les rapports soient mis en file avec leurs images.

- **10. Des cinématiques HD qui ne s'affichaient jamais** *(PSP · Ridge Racer 2)* Le point d'entrée PSP n'était jamais exporté, et chaque nom de cinématique recevait une mauvaise extension ajoutée. Les noms qui ont une extension sont désormais utilisés tels quels.

*Section 10 · Apportez votre propre jeu*

## Ce que vous pouvez copier tout de suite

**Sortie en temps virtuel.** Une sortie audio bloquante qui se réveille à un instant virtuel exact au lieu de suivre l'horloge de l'hôte : déterministe par construction.

**Enveloppes entières.** L'enveloppe d'un processeur sonore sous forme de tables entières et d'une machine à états : identique sur chaque CPU.

**Remplacez les images, pas les lecteurs.** Laissez le jeu lire sa propre cinématique et indiquer l'image ; ne remplacez que l'image affichée. La temporisation et le son du jeu ne changent jamais.

**Des packs vérifiés par manifeste.** Acceptez un pack par l'identifiant de jeu qu'il contient, jamais par son nom de fichier, et refusez le mauvais codec pour la plateforme.

*Section 11 · Code complet et réutilisable de la boîte à outils Nimbus*

## Code de référence réutilisable (ligne par ligne)

Chaque listing est un fichier Nimbus complet, ou un extrait signalé par ses numéros de ligne. Les commentaires qui nommaient des relecteurs internes ou un produit ont été raccourcis ; aucune ligne de code n'a été modifiée. Les chemins sont relatifs à l'arborescence des sources.

**Listing — 1. runtime/nimbus-psp-hle/src/audio_hle/audio_out.c — Sortie déterministe en temps virtuel** (C · 142 lignes)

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

**Listing — 2. runtime/nimbus-ps2-hle/src/ps2_spu2.c lines 330–453 — Enveloppes entières** (C · 124 lignes)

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

**Listing — 3. runtime/nimbus-gcdev/nimbus_gcdev.c lines 1–94 — Décodeur ADPCM du flux disque** (C · 94 lignes)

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

**Listing — 4. renderer/base/native/sagas/movie_player.cpp lines 67–119 — Charger un pack de cinématiques** (C++ · 53 lignes)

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

**Listing — 5. launcher/tests/movie_pack_test.c — Les règles de l'emplacement de cinématiques du lanceur** (C · 106 lignes)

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

# Partie IV · Publier

Le jeu en ligne entre plateformes, des publications qui ne cassent jamais les jeux plus anciens, et un seul moteur publié sous forme de plusieurs applications.

---

<!-- Chapitre 8: Mettre un jeu recompilé en ligne -->

*Chapitre 8 · En ligne*

# Mettre un jeu recompilé en ligne

Un jeu recompilé nativement est déterministe, et c'est tout ce dont le jeu en ligne a besoin. Si chaque appareil exécute le même code sur les mêmes entrées à partir du même état de départ, chaque appareil calcule le même jeu, et seules les entrées des manettes doivent traverser le réseau. Ce chapitre montre comment nos portages sont passés en ligne sur Linux, Windows et Android : le lockstep des entrées pour les jeux console TNRP et un rollback de type GGPO pour les applications GBA autonomes. Il couvre le choix de l'architecture d'après le jeu lui-même, le maintien de x86-64 et arm64 identiques au bit près, l'identité netplay, les états de départ de Quick Match, le passage en ligne des câbles link et du sans-fil ad hoc, et la traque des désynchronisations qui passent malgré tout.

GameCube · lockstep · GBA · rollback · PSP · ad hoc · PS2 · lockstep · Exemples concrets tirés des portages publiés · Avec code de référence réutilisable

*Section 01 · Principes d'ingénierie fondamentaux*

## Même code, mêmes entrées, même jeu

Les quatre hôtes de console partagent un seul module netplay, écrit pour le projet, sans protocole tiers et sans rien d'autre que libc et zstd. Chaque bouton en ligne du lanceur démarre le jeu par le même chemin. Le module transporte un petit ensemble de messages : hello, welcome, refuse, ping, blob, start, input, bye, desync, resync. Chaque paquet d'entrées répète les 16 dernières trames, si bien qu'un paquet perdu ne coûte rien.

*Figure 1 — Le lockstep des entrées avec délai d'entrée, l'architecture avec laquelle les jeux console TNRP sont publiés. Les applications GBA autonomes utilisent plutôt le rollback (section 07).*

> Libellés du schéma: LOCKSTEP DES ENTRÉES · SEULES LES MANETTES TRANSITENT · APPAREIL HÔTE · PORT 0 · Lit sa manette à la trame F, · la programme pour la trame F + D, · n'exécute la trame F qu'après · réception des entrées F de tous · APPAREIL INVITÉ · PORT 1 · La même console, le même · cœur, le même état de départ, · la même paire de manettes figée · → la même image, au bit près · ENTRÉES · par trame, 16 dernières répétées · EMPREINTE RAM · comparée, toutes les 60 trames · D vient de l'aller-retour mesuré. Si une empreinte diffère, l'état de l'hôte est envoyé et la session se resynchronise.

> **Règles du jeu en ligne**
>
> 1. **Le déterminisme d'abord.** Le jeu en ligne ne vaut que si deux appareils calculent la même image ; tout ce qui suit existe pour que cela reste vrai.
> 2. **Refusez une différence plutôt que de vous désynchroniser dessus.** Une image disque, une version de cœur ou des réglages différents sont refusés lors de la poignée de main (handshake), avec un message qui explique pourquoi.
> 3. **Le menu en jeu ne met jamais une session en pause**, et la vitesse est verrouillée à 100%.
> 4. **Chaque démarrage d'un jeu de combat arrive directement dans le match** via Quick Match, sur un état de départ créé par l'hôte et le cœur qu'utilisent les joueurs.
> 5. **Seul le jeu rendu, lancé depuis le lanceur, fait foi.** Des exécutions cadencées sans affichage ont déjà réussi alors qu'un combat en temps réel n'atteignait jamais l'écran de résultat.

*Section 02 · Pas de solution universelle*

## Choisir l'architecture d'après le jeu

La bonne architecture est celle que le jeu possède déjà pour le multijoueur local. Transportez-la sur le réseau et rien dans le jeu n'a besoin de changer.

| Le jeu a… | Architecture | Fonctionnement | Modèles |
|---|---|---|---|
| [GC] [PS2] un mode deux joueurs sur une seule console | **Lockstep des entrées** | Les deux appareils exécutent toute la console ; la manette de l'invité devient le port 1. Délai d'entrée D tiré de l'aller-retour mesuré. | Budokai 2, Ultimate Ninja 5, Yu Yu Hakusho |
| [GBA] 2–4 consoles reliées (applications autonomes) | **Rollback, de type GGPO** | Chaque appareil exécute toutes les consoles reliées. L'entrée locale est utilisée immédiatement, l'entrée distante est prédite, et une prédiction erronée revient à un instantané puis rejoue les images, jusqu'à 45 images pour deux consoles ou 30 pour trois ou quatre. | Four Swords (TriBA), Sonic Advance 1–3 (SABA), Kirby (KirBA) |
| [GBA] un mode câble link | **Paire reliée sur chaque appareil** | Chaque appareil exécute les deux consoles reliées en lockstep, image par image ; seules les manettes circulent. Chaque joueur voit et entend la console que pilote sa propre manette. | Taiketsu, Supersonic Warriors |
| [PSP] un mode sans fil ad hoc | **Une console par appareil** | Les paquets ad hoc du jeu lui-même circulent sur un canal de datagrammes, en étoile via l'hôte de la session. Une console portable ne peut pas exécuter quatre PSP, et l'échange de combat du jeu est déjà un lockstep des entrées. | Gundam vs. Gundam (4 places), Another Road, Bleach |

> **Pourquoi pas le rollback partout ?**
>
> Le rollback exige une sauvegarde et une restauration d'instantané bien moins coûteuses qu'une image. Une paire GBA coûte 0.16 ms à sauvegarder ou à charger, c'est pourquoi les applications autonomes utilisent le rollback (section 07). Une PSP est bien plus lourde. Un essai sur Tag Team a mesuré un instantané de 1.2 ms, une restauration de 0.37 ms et 240 rollbacks forcés exacts au bit près, mais chaque vraie restauration faisait sortir le jeu de son propre lockstep ad hoc, et les consoles portables n'avaient pas le budget pour cela. Les jeux console TNRP sont donc publiés avec le lockstep et un délai d'entrée bien choisi. Another Road n'a eu besoin d'aucun délai supplémentaire, car le jeu lui-même s'exécute jusqu'à trois ticks en avance et a tenu la pleine vitesse jusqu'à environ 160 ms d'aller-retour.

*Section 03 · Jeu multiplateforme*

## Identique au bit près sur x86-64 et arm64

Un PC et un téléphone doivent calculer la même image. Quatre choses menacent cela, et chacune a sa solution :

**Virgule flottante.** Les cœurs PS2 et PSP sont compilés avec les mêmes drapeaux (reproduits à la section 12) : pas de contraction en FMA, pas de fast-math, précision excédentaire standard. Les flottants PS2 ne sont pas IEEE ; ils sont calculés en double et tronqués à 23 bits par du code entier, si bien que le résultat est identique partout, à un ulp près sur la division et la racine carrée.

**Temps.** Les appareils s'exécutent en temps virtuel : les événements du processeur d'E/S sur l'ordonnanceur principal, l'hôte PSP trame par trame. Rien ne lit l'horloge murale de l'hôte pour décider du comportement du jeu.

**L'horloge temps réel.** L'horloge de l'hôte voyage dans la poignée de main, et chaque console démarre avec la même horloge, quoi qu'indique sa propre horloge murale.

**Octets non initialisés.** Des octets périmés de la pile de l'hôte ont fui dans la RAM de la console via le listing d'un répertoire de carte mémoire et ont séparé x86 et arm64 sur Infinite World. Après le correctif : 36 points de contrôle égaux sur x86-64, arm64 et Windows.

| Preuve | Résultat |
|---|---|
| [GBA] arm64 contre x86-64 | Même hash de RAM sur 4,301 images |
| [PSP] Tag Team | Empreintes par trame identiques sur Linux, Windows, RP5 et RG Slide |
| [PSP] Shin Budokai | 100 empreintes jusqu'à la trame 10,000, égales dans cinq configurations |
| [PS2] Infinite World | 36 points de contrôle égaux sur trois plateformes |
| [PS2] échelle de rendu | 205 points de contrôle égaux aux échelles de rendu 1 et 4 (les pages que le jeu relit depuis le GPU sont masquées) |

*Section 04 · Refuser tôt*

## L'identité netplay

Avant qu'une session ne commence, les appareils échangent une identité et refusent de jouer si quoi que ce soit qui change le jeu diffère. Un refus motivé vaut bien mieux qu'une désynchronisation deux minutes après le début d'un combat.

**Ce qu'elle contient.** - l'identifiant du jeu et la taille de la RAM
- la version du cœur (elle doit correspondre)
- le hash du cœur : un simple avertissement, puisque les binaires x86 et arm64 diffèrent ; c'est l'empreinte de la RAM qui tranche
- le build de l'hôte et une empreinte des réglages (ils doivent correspondre)
- le hash de l'état de départ (0 = démarrage depuis le disque)

**Ce qu'elle refuse.** - un jeu, une taille de RAM ou une version de cœur différents
- des images disque différentes : "NKit or trimmed copy against a full dump"
- des réglages différents
- un hôte qui démarre depuis le disque face à un invité qui apporte un état

| Console | Ce que son hôte intègre |
|---|---|
| [GameCube] | Hash du cœur ; une empreinte du disque (en-tête plus table des fichiers) ; une empreinte de 15 réglages de déterminisme ; les options qui feraient diverger les jeux sont refusées |
| [PS2] | Un hash des sources couvrant le runtime et l'hôte ; build, jeu, hash de l'exécutable, compteurs de lifting et drapeaux de déterminisme ; le hash du corps de l'état de départ |
| [PSP] | Réglages de la machine, drapeaux de déterminisme, version du cœur, jeu, point d'entrée, hash de l'exécutable, ABI ad hoc et constantes de délai, et l'identifiant du composant son seulement quand le jeu en a besoin ; une constante fixe de ligne netplay garde les anciennes et les nouvelles versions publiées compatibles |

Deux règles sont nées d'erreurs. D'abord, une identité qui intègre tout un manifeste de publication refuse tous les clients plus anciens ; la compatibilité est donc une constante qui ne change que volontairement. Ensuite, tout ce qui dépend de la plateforme dans l'identité, comme un fichier de composant qui diffère selon l'OS, casse le jeu multiplateforme : hachez ce que voit le jeu, pas le fichier qui le transporte.

*Section 05 · Directement dans le match*

## Quick Match : états de départ et sauvegardes fournies

Personne ne veut que les deux joueurs traversent un écran titre et cinq menus. Chaque démarrage netplay d'un jeu de combat s'ouvre sur un **état de départ** publié, arrêté à l'écran de versus, avec une sauvegarde de session neuve initialisée à partir d'une **sauvegarde fournie** qui débloque tous les personnages. La sauvegarde du joueur n'est jamais touchée.

> **Un état de départ doit être**
>
> 1. **Créé depuis le démarrage par l'hôte et le cœur qu'utilisent les joueurs**, avec un relevé de création (hashes de l'état, de l'hôte et du cœur). L'hôte refuse un état dont la disposition mémoire, l'exécutable ou le lifting diffère.
> 2. **Refait après tout changement de ce qu'il fige.** Un état capture l'état de l'audio, du système et du temps ; un changement du modèle sonore oblige donc à refaire chaque état.
> 3. **Pris avant tout ce qui est à moitié ouvert.** Un état PSP pris pendant l'établissement d'une connexion réseau casse cette connexion au chargement.
> 4. **Fait autorité sur l'hôte.** L'état de l'hôte est envoyé à un invité qui ne l'a pas ; charger un état des deux côtés indépendamment a provoqué un interblocage.

| Jeu | Où arrive Quick Match |
|---|---|
| [PS2] Yu Yu Hakusho | Sélection des personnages du mode Duel, 1P et 2P inscrits, personne de choisi ; état à l'image 7000 issu d'un script de manette de 35 lignes ; la sauvegarde fournie ouvre 20 combattants sur 20 |
| [PS2] Ultimate Ninja 5 | Sélection versus ; il faut une seconde manette qui appuie sur START, donc le créateur d'état prend un second script de manette ; sauvegardé à la trame 4,450 |
| [PSP] Bleach | Liste des adversaires de Free Battle avec l'autre joueur affiché ; paire hôte/invité prise à la trame 6100, réunie dans un seul fichier groupé de 10.6 MB |
| [PSP] Another Road | Lobby réseau à la trame 7300, avant toute connexion ; refait quatre fois |
| [GBA] Taiketsu | Sélection des personnages avec la vérification du link réussie, image 3000 ; la sauvegarde fournie a été refaite sans codes de triche après des rounds qui se terminaient au premier coup |
| [GC] Budokai | Sélection Duel 1P-vs-2P, plus une carte mémoire déverrouillée copiée sur une carte de session privée |

*Section 06 · Câbles et sans-fil*

## Mettre le multijoueur local en ligne

**Le câble link GBA.** Le mode série multijoueur est implémenté nativement, et chaque accès à un registre de link est horodaté d'un cycle et appliqué dans l'ordre. En ligne, chaque appareil exécute les deux consoles et seules les manettes circulent ; l'état n'est envoyé que pour resynchroniser. Un bug qui n'apparaissait que sur le câble a été trouvé en comparant des traces par transfert : identiques pendant 17,172 transferts, puis la console enfant a répété son mot d'envoi.

**Le sans-fil ad hoc PSP.** La couche système implémente nativement la pile ad hoc et son service de mise en relation, par-dessus un « medium » : une boucle locale initialisée par une graine pour les tests, ou le canal de datagrammes en ligne. Les adresses MAC viennent de la place, elles sont donc identiques sur chaque appareil. Another Road a eu besoin d'une nouvelle couche de flux fiable (datagrammes de données d'au plus 1,200 octets et retransmission rapide sous 5% de pertes).

**Écran partagé.** Le mode deux joueurs de Budokai Tenkaichi 3 partage l'écran. Des hooks qui faisaient croire au jeu que l'écran n'était pas partagé se désynchronisaient dès la première seconde. Le correctif change seulement la caméra que chaque appareil *affiche*, via trois hooks d'entrée du recompilateur, et la session hache l'état du combat au lieu de toute la RAM.

**Des lobbies à quatre places.** Le lobby de Gundam s'interrompt quand la liste des pairs contient quatre entrées, la sienne comprise ; la couche système ne liste donc que les autres consoles. Depuis la 1.7, les sessions PSP se resynchronisent aussi : instantanés à des points de coupe cohérents, puis retour en arrière jusqu'au dernier point de coupe convenu.

*Section 07 · Rollback*

## Le rollback tel que l'utilisent les applications GBA autonomes

TriBA, SABA et KirBA exécutent un rollback de type GGPO pour 2 à 4 consoles reliées. Chaque appareil exécute toutes les consoles. Votre propre entrée est appliquée immédiatement, l'entrée distante est prédite à partir de la dernière reçue, et quand l'entrée réelle arrive et diffère, la session restaure l'instantané de cette image et rejoue jusqu'à l'instant présent. Tout cela se passe dans une seule image de l'hôte ; le joueur n'attend donc jamais le réseau.

| Réglage | Valeur publiée | Pourquoi |
|---|---|---|
| **Délai d'entrée** | Choisi d'après l'aller-retour mesuré : 1 image sous 35 ms, 2 sous 85 ms, 3 sous 130 ms, sinon 4 (plafonné à 8 s'il est réglé à la main) | Une ou deux images de délai suppriment la plupart des rollbacks pour une latence presque imperceptible |
| **Fenêtre de prédiction** | 45 images pour deux consoles, 30 pour trois ou quatre (environ 750 / 500 ms à 59.73 Hz) | Rejouer plus de consoles coûte plus cher par image |
| **Instantanés** | Emplacements rapides en mémoire, au nombre de prédiction + 2 ; un état complet zstd seulement pour resynchroniser un pair | Sauvegarder et charger doivent coûter une fraction d'image |
| **Sommes de contrôle** | Toutes les 30 images | Repérer une désynchronisation en moins d'une demi-seconde |
| **Synchronisation temporelle** | Un appareil en avance sur ses pairs allonge son temps d'image de 12% au plus | Garde tous les appareils près de la même image pour que les rollbacks restent courts |
| **Entrée** | 2 octets par joueur et par image : les 10 bits de touches de la GBA | Petits paquets ; l'anneau d'entrées contient 256 images |

**Ce qu'une réexécution ne doit pas faire.** Pendant la resimulation des images, la capture vidéo, la présentation et la sortie audio sont ignorées. Après un chargement, l'audio fait un fondu enchaîné pour qu'un rollback ne produise jamais de clic. Les résultats de jeu (qui a gagné) sont capturés avec l'état et restaurés au rollback ; un KO prédit qui n'a jamais eu lieu n'est donc jamais signalé.

**Échantillonner au front de VBlank.** Une paire reliée est exécutée exactement jusqu'au prochain front de VBlank de la console 1, le même point où s'arrête une console seule. Instantanés, empreintes et états sont donc tous pris à un endroit bien défini de chaque image.

**Synctest avant le réseau.** Un mode de développement revient en arrière volontairement toutes les N images sur un seul appareil et vérifie que les images rejouées donnent le même hash. Si la sauvegarde, le chargement ou l'avance n'est pas déterministe, cela apparaît ici, avant que le moindre réseau n'intervienne.

**Mesuré : cinq heures en ligne.** Une session en ligne de cinq heures de l'application Zelda a exécuté 1,101,357 images avec un délai de 1 et une prédiction de 45. Elle a compté 854 rollbacks, 5,443 images resimulées (6.37 en moyenne, 45 au plus), des sauvegardes et chargements de 0.16 ms en moyenne, 18,354 sommes de contrôle comparées et 0 désynchronisation.

L'adaptateur qui relie les machines GBA au moteur de rollback, ainsi que le sélecteur de délai, sont reproduits à la section 12.

*Section 08 · Quand ça tourne mal*

## Traquer les désynchronisations

Une désynchronisation signifie que deux appareils ne s'accordent pas sur une empreinte. La plupart des désynchronisations ne sont pas des bugs du code réseau ; **comparez donc d'abord les entrées de la session** : image disque, cœur, sauvegarde, état de départ et réglages.

**Empreintes.** Un hash de la RAM toutes les 60 trames. PS2 et PSP utilisent une empreinte FNV-1a paginée sur des pages de 64 KB, et la PS2 masque les pages que le jeu relit depuis le GPU (reproduit à la section 12). Les empreintes de match PSP sont des listes de plages indexées par tick de combat.

**Provoquez l'échec volontairement.** `--np-desync-at N[:ADDR]` inverse un octet de la console sur un seul appareil. Un contrôle ou un chemin de resynchronisation qui n'a jamais vu de désynchronisation forcée ne prouve rien.

**Resynchronisation.** L'état de l'hôte est envoyé sous forme de delta : 46.0 MB transmis en 2.15 MB, en 316 ms. Une resynchronisation complète a pris 612 ms sur un LAN et environ 3 s à travers Internet. Ultimate Ninja 5 a resynchronisé une désynchronisation forcée à la trame 9000 en 361 ms, puis 23 lignes d'empreinte sur 23 ont concordé.

**Circonscrire le problème.** Des outils comparent les flux d'octets ad hoc de deux consoles, trouvent les plages mémoire qui concordent des deux côtés, trouvent les plages qui concordent au début puis divergent, et comparent les entrées par image et les compteurs de nombres aléatoires.

| Cas | Ce que disaient les empreintes | Cause et correctif |
|---|---|---|
| [GC] Sagas en coopération | Décalage à la trame 60, avec les deux mêmes hashes à chaque exécution | Une image disque compressée d'un côté, un dump complet de l'autre ; le jeu garde la table des fichiers en RAM. Empreinte du disque ajoutée à l'identité. |
| [PSP] Shin Budokai | Une exécution antérieure aux lignes d'identité : nulle | Sur le bon build, seules 5 plages sur 2,144 ont jamais différé ; les écarter a donné 376 empreintes égales sur 376 jusqu'à la trame 19,500 |
| [PSP] Another Road | 344–349 plages différaient à chaque clé | Les tas de l'hôte et de l'invité sont disposés différemment ; un ensemble d'empreintes qui ignore 364 plages a donné 135 égales sur 135 |
| [PSP] Tag Team | Une « désynchronisation » à l'image 3390, x86 contre arm64 | Un faux positif de l'ensemble d'empreintes ; rejouer cinq sessions réelles (environ 21,000 images de combat) sur x86 a donné des empreintes identiques à l'octet près |

*Section 09 · Exemple concret*

## Exemple concret : une journée en ligne

Yu Yu Hakusho Forever (PS2) est passé d'un dossier Quick Match à un résultat multiplateforme vérifié par le lobby en une journée, le 28 novembre.

| Quand | Ce qui s'est passé |
|---|---|
| **Matin** | Dossier Quick Match créé : état de départ à l'image 7000 issu d'un script de manette qui ne pilote que le port 1 ; la première version choisissait un combattant par erreur et a été corrigée |
| **Règle de victoire** | Trouvée par des comparaisons de RAM entre des combats lancés depuis l'état Quick Match : un mot passe de 0 à 1 quand le combat se termine ; le perdant est le côté dont la santé vaut 0.0 (reproduit à la section 12) |
| **12:17** | Premier match en ligne via le lanceur, le portable comme hôte sur un LAN, le RP5 rejoignant par code, mené jusqu'au résultat |
| **Trame 11,280** | Une désynchronisation d'un build pilote entre x86-64 et arm64 ; resynchronisée depuis l'hôte en 1.2 s, aucune ensuite ; l'état de l'invité est désormais sauvegardé avant le chargement de celui de l'hôte, pour pouvoir étudier la prochaine |
| **15:34** | Premier Quick Match via le lobby, d'une console portable à l'autre : sélection des personnages atteinte avec 0 désynchronisation, mais la liaison montante de l'une des consoles portables a perdu la plupart des paquets |
| **19:20** | Combat multiplateforme complet, Windows contre le RP5 : 12,010 trames, 0 désynchronisation, délai d'entrée adapté entre 6 et 12 trames, ping d'environ 35 ms |
| **23:05** | Résultat vérifié par le lobby sur Windows : "State DONE / YOU LOST" |

Le lockstep avance au rythme de l'appareil le plus lent : une console portable limitée par son GPU a ramené une session à 31–33% de vitesse. Les performances sur chaque appareil font partie du jeu en ligne.

*Section 10 · Manuel de survie*

## Pièges qui ont coûté de vraies heures

- **1. Le code réseau accusé à la place d'une image disque** *(GC · Sagas)* Les hôtes de cinq jeux ont été ramenés à une version antérieure pour rien avant qu'on trouve l'image compressée. Comparez d'abord les entrées de la session.

- **2. Un contrôle qui testait l'ancien binaire** *(GC · avant 1.0)* Un décalage de la disposition de l'état faisait différer les réexécutions sur 870 images sur 6,912, et le contrôle passait. Épinglez le binaire testé et vérifiez la disposition.

- **3. Une identité qui refusait tous les clients plus anciens** *(PSP · 2.0)* Intégrer tout un manifeste de publication à l'identité a conduit un hôte 2.0 à refuser un invité 1.9. Une constante fixe de ligne netplay l'a remplacé.

- **4. Un fichier propre à la plateforme dans l'identité** *(PSP · Another Road, Gundam)* Le fichier d'un composant son diffère selon l'OS ; le PC refusait donc le téléphone. Hachez ce que voit le jeu, et seulement pour les jeux qui l'utilisent.

- **5. Des hôtes compilés avant le correctif** *(PSP · correctif urgent de Gundam)* Un correctif urgent a réutilisé d'anciens hôtes de bureau ; l'identité ne correspondait donc plus à Android et Quick Match était annulé 3 s après la création de la partie. Vérifiez l'heure de build de chaque plateforme.

- **6. Les deux côtés chargeaient l'état de départ** *(GBA · 1.4)* Les deux appareils se sont interbloqués, l'hôte à la trame 3403 et l'invité à la 5. L'état de l'hôte fait autorité.

- **7. Un état pris en pleine poignée de main** *(PSP · Another Road)* Pris à la sélection des personnages, il cassait la connexion à moitié ouverte. Il est maintenant pris dans le lobby, avant toute connexion.

- **8. Des états créés avant un correctif du son** *(PS2 · Super DBZ)* Un état capture l'état des voix. Refaites chaque état après une modification de l'audio.

- **9. Quick Match arrivait au menu principal** *(PSP · Gundam)* Les états avaient été créés par un hôte plus ancien. Refaites-les avec l'hôte de la version publiée.

- **10. Zéro ligne de désynchronisation, rien de comparé** *(PSP · Bleach)* Un jeu sans profil d'empreinte n'affiche aucune désynchronisation parce qu'il ne vérifie rien. Assurez-vous qu'une empreinte est réellement comparée.

- **11. Quitter n'avait jamais été testé** *(PS2 · Yu Yu Hakusho)* Quitter pendant une attente déclenchait le délai d'expiration de 30 s, et quitter après l'au revoir de l'autre côté figeait une console portable. Testez le départ aussi soigneusement que l'arrivée.

- **12. Des preuves sans affichage, du vrai jeu cassé** *(PSP · Tag Team)* Des exécutions cadencées sans affichage réussissaient alors qu'aucun vrai combat en ligne en temps réel n'atteignait l'écran de résultat. Seul compte le jeu rendu, lancé depuis le lanceur.

*Section 11 · Apportez votre propre jeu*

## Ce que vous pouvez copier tout de suite

**Un jeu de test déterministe.** `np_mock.c` : un « jeu » minuscule et complet sur l'API publique de lockstep, avec identité, hachage toutes les N trames, désynchronisation forcée, resynchronisation et départ. Mettez votre code réseau au point dessus avant de faire intervenir un vrai jeu.

**Les drapeaux de déterminisme.** Une ligne de drapeaux de compilation qui garde x86-64 et arm64 identiques au bit près pour du code qui fait son propre arrondi des flottants.

**Une empreinte paginée.** FNV-1a sur des pages de 64 KB, avec les pages que le jeu relit depuis le GPU masquées, pour que l'échelle de rendu ne ressemble jamais à une désynchronisation.

**Un adaptateur de rollback.** Quatre callbacks (save, load, advance, export) sont tout ce dont un moteur de rollback a besoin de la part d'un cœur déterministe, plus un délai choisi d'après l'aller-retour. L'adaptateur GBA et son sélecteur de délai sont reproduits à la section 12.

**Un état de départ issu d'un script de manette.** Le créateur d'état de Yu Yu Hakusho et son script de manette : démarrer, parcourir les menus avec un seul script, sauvegarder à une image fixe. Reconstruisez-le chaque fois que l'hôte ou le cœur change.

*Section 12 · Code complet et réutilisable de la boîte à outils Nimbus*

## Code de référence réutilisable (ligne par ligne)

Chaque listing est un fichier Nimbus complet, tel que l'utilisent les portages publiés, sauf les extraits marqués de leurs numéros de ligne : la règle de victoire PS2 et, tirés de l'hôte GBA autonome, l'adaptateur de rollback et le sélecteur de délai. Les commentaires qui nommaient des filières, des postes ou des journaux internes ont été raccourcis ; aucune ligne de code n'a été modifiée. Aucun de ces fichiers ne contient d'adresse, de clé ni le moindre détail de serveur. Les chemins sont relatifs au dossier des outils ou à l'arborescence des sources.

**Listing — 1. runtime/nimbus-cpu-ps2/determinism.flags — Drapeaux de compilation pour des cœurs identiques au bit près** (Text · 1 lignes)

```text
-ffp-contract=off -fno-fast-math -fexcess-precision=standard -fno-math-errno -fwrapv -fno-strict-aliasing -fsigned-char
```

**Listing — 2. host-n6/nimbushost_ps2_digest.h — Empreinte paginée de la RAM** (C · 38 lignes)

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

**Listing — 3. host-n6/tests/np4/np_mock.c — Un petit jeu déterministe pour tester le code réseau** (C · 160 lignes)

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

**Listing — 4. games/SLPS25499/quick-versus/make-start.sh — État de départ depuis le démarrage** (Bash · 20 lignes)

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

**Listing — 5. games/SLPS25499/quick-versus/charselect.input — Le script de manette qu'il exécute** (Text · 35 lignes)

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

**Listing — 6. tools/ttt/qm_pair.py — Réunir les états de chaque place dans un seul fichier de départ** (Python 3 · 50 lignes)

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

**Listing — 7. host-n6/nimbushost_ps2_np.c lines 338–355 — La règle de victoire d'un jeu** (C · 18 lignes)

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

**Listing — 8. host-n6/nimbushost-agb-native.c (TriBA) lines 699–790 — L'adaptateur de rollback GBA** (C · 92 lignes)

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

**Listing — 9. host-n6/nimbushost-agb-native.c (TriBA) lines 834–840 — Délai d'entrée d'après l'aller-retour** (C · 7 lignes)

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

<!-- Chapitre 9: Publier sans casser les jeux plus anciens -->

*Chapitre 9 · Publication*

# Publier sans casser les jeux plus anciens

Ajouter le dix-septième jeu est facile à rater. Une règle écrite pour le nouveau jeu peut fermer en silence quatre anciens jeux, une table peut oublier le nouveau venu, ou un correctif urgent peut embarquer un binaire construit avant la correction. Ce chapitre montre comment nous ajoutons un jeu sans modifier aucun jeu publié. Cela veut dire enregistrer le jeu en un seul commit, garder son comportement derrière son propre id, et prouver que les anciens jeux n'ont pas changé en y jouant. Viennent ensuite une chaîne de publication qui refuse tout ce qu'elle ne peut pas rattacher à la source gelée, et des mises à jour qui conservent les sauvegardes de chaque joueur.

Enregistrement · Isolement · Contrôles · Mises à jour qui conservent les sauvegardes · Mesuré à partir du code · Code de référence réutilisable inclus

*Section 01 · Principes d'ingénierie fondamentaux*

## La règle : un nouveau jeu ne modifie aucun ancien

La référence n'est ni un enregistrement ni une suite de tests. C'est la dernière version publiée elle-même. Après toute modification du code qu'exécutent les jeux publiés, ces jeux sont lancés par le vrai lanceur, avec leurs packs HD liés, et ils doivent se comporter exactement comme dans le build publié. Tout ce chapitre existe pour rendre cette vérification petite et pour qu'elle réussisse.

*Figure 1 — Les six étapes qui mènent un cœur qui combat jusqu'à une publication sans casser les jeux déjà publiés.*

> Libellés du schéma: D'UN CŒUR QUI COMBAT À UNE PUBLICATION QUI NE CASSE RIEN · 01 · ENREGISTRER · Chaque table, un · commit, vérificateur · 02 · ISOLER · Le nouveau, rien que · derrière l'id du jeu · 03 · ANCIENS JEUX · Jeux publiés via le · vrai lanceur · 04 · UN SEUL GEL · Arborescence gelée, · chaque entrée fixée · 05 · CONTRÔLES · Source, relevé et · chaque paquet · 06 · MISE À JOUR · Sur l'ancienne app, · sauvegardes gardées · Seul le propriétaire définit un contrôle ou accorde une exception. Une filière n'assouplit jamais un contrôle pour le franchir.

*Section 02 · Chaque table, une seule fois*

## L'enregistrement en un seul commit

Un jeu ne s'ajoute pas dans une seule liste. Son id apparaît dans le lanceur, les hôtes, le moteur de rendu, le bootstrap et l'empaqueteur de chaque plateforme, les tables de publication et de nombreux tests. La façon de trouver chaque emplacement est toujours la même : **faites un `git grep` sur le jeu précédent de la même console** et ajoutez le nouveau jeu à chaque fichier qui le nomme, en un seul commit, puis lancez le vérificateur.

### Mesuré : où Yu Yu Hakusho Forever est nommé dans l'arborescence

| Domaine | Fichiers | Ce qu'on y trouve |
|---|---|---|
| **renderer** | 38 | Ensembles de démarrage et lignes rapides, la liste des jeux à préchargement seul, le registre de précompilation, la table des entrées, les relevés de première ouverture et de démarrage, les tables du contrôle des saccades |
| **platform** | 30 | Android : stockage du runtime, scène du lanceur, liste d'acceptation, options de build, empaqueteur. Windows : bootstrap, table des jeux, compatibilité, empaqueteur. Linux : bootstrap, stockage du runtime, registre de compatibilité. Commun : identité des disques, tickets de publication, liste des sauvegardes autorisées |
| **launcher** | 19 | Table des jeux, emplacements et places, ids Quick Match, illustrations des cartes, coffre des sauvegardes, plus neuf tests du lanceur |
| **games** | 7 | Le dossier propre au jeu (environnement, configuration de l'hôte, notes d'import, cinématiques, Quick Match) et la liste des sauvegardes fournies |
| **host** | 5 | Hôte PS2, liaison graphique, règles netplay, import du disque, un test de manette |
| **runtime** | 3 | La couche système PS2, les E/S et les lignes d'unité vectorielle pour ce jeu |
| **package** | 1 | L'empaqueteur Linux |

104 fichiers en tout, comptés avec `git grep -l SLPS25499`. Le jeu PS2 précédent, Ultimate Ninja 5, a presque les mêmes chiffres dans les mêmes domaines, et c'est bien le but : la liste des emplacements est celle du jeu précédent.

> **Exemple détaillé : le commit d'enregistrement**
>
> « Enregistrer Yu Yu Hakusho Forever dans les lanceurs et les paquets Nimbus » a touché 59 fichiers (+366 / −136) : lanceur 13 et ses tests 11, Android 14, Windows 8, composants 3, Linux 2, commun 1, hôte 2, moteur de rendu 3, empaqueteur 1, jeux 1. Une ligne Windows a commencé à "unqualified" jusqu'à sa propre preuve. Des commits suivants ont ajouté l'enregistrement de première ouverture et les ensembles de démarrage, les hashes de cœurs approuvés, la ligne de compatibilité Linux et la ligne de la table des saccades. Le commit de Bleach (44 fichiers) indiquait dans son message ce qu'il avait exécuté (« les hashes des dix cartes plus anciennes inchangés ») et ce qui n'existait pas encore.

*Section 03 · Demandez à un outil*

## Les vérificateurs d'enregistrement

Chaque console a un vérificateur qui parcourt chaque emplacement d'enregistrement et imprime une ligne par emplacement : **DONE** (trouvé, ou une commande a réussi), **WAIT** (attend un module construit ou une autre étape), **OPEN** ou **SKIP**. Une seule ligne OPEN le fait échouer.

**PS2 : check_ps2_game.sh ID.** Des lignes pour le lanceur, les sauvegardes, les hôtes, les alias de tickets, l'empaquetage, Android, Linux et Windows, le contrôle du HUD, les hashes des cœurs, le moteur de rendu et le lifter. Avec `--functional`, il exécute sept vraies vérifications : la sonde du lanceur sous les sanitizers d'adresses et de comportement indéfini, le test d'identité de l'hôte, l'alias de ticket en trois langues, les tests d'audit, les lignes de paquet Windows, et une vérification de jumeau de disque sur un vrai préfixe de disque. Le vérificateur a son propre test. Imprimé en section 12.

**PSP : check_psp_game.sh ID.** Commence par les dix emplacements codés en dur les plus risqués, puis le chemin de lancement. Une ligne reste OPEN tant qu'une ancienne chaîne de refus est encore présente, et les listes d'acceptation sont vérifiées en positif. Des lignes de cohérence vérifient qu'un jeu que l'interface peut afficher a aussi un chemin de lancement. Notez que la liste d'ids du vérificateur lui-même est elle aussi un emplacement d'enregistrement.

*Section 04 · Confinement*

## Garder le nouveau comportement derrière l'id du nouveau jeu

Un nouveau jeu a toujours besoin de quelque chose dont les anciens n'avaient pas besoin : un appel système, un comportement du moteur de rendu, un modèle de timing. La règle est que les anciens jeux n'y passent jamais. Chacun des motifs ci-dessous figure dans le code final :

| Motif | Dans le code |
|---|---|
| **Une table liée à un seul jeu** | La machine PSP ne lie la table d'appels système de Bleach que lorsque l'id du jeu est Bleach ; « tout autre jeu PSP se lie exactement comme en 2.2.1/2.2.2 » (imprimé en section 12) |
| **Des lignes du moteur de rendu par jeu** | La règle de stencil PS2 et les drapeaux de comportement sont des tables indexées par id de jeu ; un jeu sans ligne ne reçoit aucun nouveau comportement (imprimé en section 12) |
| **Des tables d'hôte par jeu** | Lignes PS2 du collecteur, des E/S, du DMA et du mode flottant VU0 ; « un jeu sans ligne exécute exactement le collecteur 2.0 » |
| **Ses propres lignes rapides, sa propre empreinte** | Les lignes de Yu Yu Hakusho vivent dans leur propre en-tête, hashé sous sa propre clé, si bien que le relevé de démarrage de chaque autre jeu reste identique à l'octet près |
| **Une liste explicite** | La liste des jeux à préchargement seul : seuls les jeux qui y figurent prennent la voie du préchargement du pack entier ; un jeu n'y est ajouté qu'avec l'accord du propriétaire (imprimé en section 12) |
| **Un registre qu'aucun jeu publié ne définit** | La FIFO mémoire du DMA n'est active que lorsqu'un registre de mode contient une valeur qu'aucun jeu PS2 publié ne définit jamais |
| **Des lignes pour les places et les emplacements** | Le nombre de places et les emplacements de fichiers sont des lignes de table dans le lanceur, pas des branches dans le code |

Quand une modification doit vraiment être partagée, on la consigne avec le fichier, ce qui a changé et la raison pour laquelle les jeux publiés restent sur le même chemin, puis on joue aux jeux publiés pour le prouver.

*Section 05 · Preuves*

## Prouver que les jeux publiés n'ont pas changé

**La preuve : y jouer.** Les jeux publiés de la même console sont lancés par le vrai lanceur, avec leurs packs liés, sur le vrai écran et une vraie console portable, et comparés à la version publiée. Les lancements directs de l'hôte, les scripts et les journaux sont des vérifications rapides, jamais la preuve.

**La vérification rapide : les empreintes.** `anchors.sh` relance des ancres de régression pour quatre jeux PSP et deux jeux PS2 et compare les empreintes de la RAM, les séries d'empreintes, le nombre de traps et les hashes des états de départ avec des références enregistrées, en imprimant `equal` ou `different` pour chaque élément. C'est une vérification de développement, lancée après chaque modification partagée du lifter, du runtime ou de l'hôte, pas une preuve.

**Des empreintes qui ne peuvent pas bouger.** Quand Yu Yu Hakusho a reçu ses propres lignes, le commit a consigné que chaque clé existante restait identique à l'octet près et qu'une modification des lignes ne change que la clé de ce jeu. L'outil d'empreinte retire les raccords marqués pour que ce soit vrai.

**Le contrôle tient les exceptions à l'écart des nouveaux venus.** Les exceptions du propriétaire reconduites pour les anciens jeux ne couvrent jamais un nouveau jeu : le contrôle refuse les lignes qui concernent le nouveau jeu, même quand une exception existe.

*Section 06 · Une seule commande*

## La chaîne de publication

Une publication est une seule commande qui exécute une chaîne fixe et s'arrête sur une question au propriétaire plutôt que de deviner. Elle n'enregistre jamais elle-même une exception, refuse un contrôle de développement pour un build final, et une répétition ne peut jamais être reprise comme build final. Chaque étape de build supprime d'abord ses sorties, exige un code de sortie 0 et la présence de chaque sortie, et les supprime à tout échec.

| Étape | Ce qu'elle refuse |
|---|---|
| **Base et vérifications avant le gel** | Une publication construite sur autre chose que la dernière base publiée ; un fichier source modifié qui ne compile pas ; des entrées de brouillon plus récentes que le dernier gel |
| **Vérifications préalables** | Des machines, des outils ou de l'espace libre manquants ; un code de version ou une table qui ne convient pas |
| **Cœurs finaux** | PGO et BOLT sans les mots du propriétaire déclarant l'architecture gelée |
| **Gel** | Un script de gel autre que celui fixé par le commit du produit ; une entrée absente de la liste fixée ou dont le hash ne correspond pas |
| **Contrôle des sources** | Tout sauf PASS, ou PASS avec les exceptions du propriétaire |
| **Hôtes et moteurs de rendu** | Un hôte qui contient un chemin de la machine de build ; un moteur de rendu qui n'est pas le build final, qui affiche encore "staged dev build", ou qui a la mauvaise empreinte de démarrage |
| **Vérification de la préparation** | Toute entrée préparée qui n'est ni identique à l'octet près au dernier build final ni une sortie enregistrée de ce gel |
| **Empaquetage** | Un lanceur, un bootstrap ou un composant qui n'est pas le build enregistré ; toute entrée manquante (rien n'est empaqueté) |
| **Signature** | Un certificat qui n'est pas celui de publication ("would not install as an update"), ou un nom ou un code de paquet erroné |
| **Contrôles, preuves, contrôles finaux, dossiers** | Toute ligne rouge ; un fichier signé dont le hash a changé après la signature |

*Section 07 · Refus par défaut*

## Les contrôles et les exceptions du propriétaire

Le contrôle lit l'arborescence gelée, le relevé de build et chaque paquet, et se termine par exactement un verdict :

| Verdict | Quand |
|---|---|
| **PASS** | Chaque ligne a réussi |
| **PASS WITH OWNER EXCEPTIONS** | Seulement des lignes exemptées par le propriétaire, dans ses propres mots enregistrés |
| **WAIVED (owner)** | Une règle de parité a fait l'objet d'une dérogation ; jamais un PASS |
| **INCOMPLETE** | Une ligne encore OPEN ; une exécution de développement en ajoute toujours une, si bien qu'elle ne peut jamais réussir |
| **FAIL** | Une ligne en échec |

**Ce que vérifie le contrôle des sources.** L'arborescence gelée correspond à son manifeste. Les correctifs convenus sont présents, vérifiés par des repères dans le code. Les tables concordent entre le lanceur, Android, les empaqueteurs et l'hôte. Les textes des conditions d'utilisation et de confidentialité sont réels. Les shaders, les lignes et la première ouverture sont branchés. Il n'y a ni profilage ni interpréteur. Les packs viennent des masters originaux. Les sauvegardes fournies correspondent à leurs hashes. La soumission directe typée est utilisée, sans décodeur de FIFO. Les seize jeux apparaissent dans chaque table.

**Ce que vérifient les contrôles des paquets.** L'identité de mise à jour (même paquet, code plus élevé, certificat de publication). Chaque hôte est égal à l'hôte construit à partir de ce gel. Chaque fichier est une sortie enregistrée dont le hash de la source est égal à celui de l'arborescence gelée, par hash et jamais par date de fichier. Aucune chaîne privée. Les preuves de combat et les cœurs PGO+BOLT sont présents. Les états de départ ont été créés depuis le démarrage par ce build.

> **Les exceptions appartiennent au propriétaire**
>
> Seul le propriétaire définit un contrôle ou accorde une exception, et elle est saisie dans ses propres mots enregistrés, après le gel unique de la candidate. Le hash du fichier des décisions entre dans le relevé de build ; si le fichier ne correspond pas, le contrôle ne lit aucune exception. Les lignes qui concernent un nouveau jeu ne peuvent jamais être exemptées. Une filière qui veut assouplir une vérification s'arrête et demande.

*Section 08 · Les données du joueur*

## Des mises à jour qui conservent chaque sauvegarde

Sur Android, une désinstallation supprime les disques, les packs et les sauvegardes du joueur. Chaque publication doit donc **s'installer comme une mise à jour** : le même nom de paquet, un code de version strictement plus élevé et le même certificat de publication. Le contrôle des paquets vérifie les trois, et l'étape de signature refuse tout autre certificat. Un correctif urgent qui ne modifie que le lanceur ou le moteur de rendu passe par un constructeur de mises à jour audité qui refuse tout autre paquet, un code qui n'est pas plus élevé, ou toute modification au-delà de ce qui a été déclaré.

**Où vivent les sauvegardes.** - **Linux :** le dossier de données de l'utilisateur, par jeu
- **Windows :** le dossier local des données d'application de l'utilisateur
- **Android :** les fichiers propres à l'application, par jeu

Aucun d'eux ne se trouve dans l'installation, si bien que remplacer le programme n'y touche jamais.

**Les sauvegardes fournies n'écrasent jamais les vôtres.** Le mode solo débloqué reçoit sa propre copie de la sauvegarde fournie, créée une seule fois et seulement s'il n'en existe aucune ; ensuite, il garde sa propre progression. Le multijoueur reçoit à chaque fois une copie de session neuve, et la sauvegarde du joueur n'est jamais écrite en netplay. Les sauvegardes fournies sont des entrées hashées, et chaque paquet doit contenir exactement ces octets.

**Les réglages sont fusionnés, pas remplacés.** Une mise à jour ajoute les clés manquantes à un profil de réglages en ligne existant au lieu de le remplacer, si bien que les choix du joueur survivent.

**Des états issus de ce build.** Chaque état de départ empaqueté exige un relevé de création montrant qu'il a été créé depuis le démarrage par l'hôte et le cœur de cette publication. Un état repris d'un build plus ancien n'est admis qu'avec l'accord du propriétaire, et seulement quand le cœur n'a pas changé.

*Section 09 · Aucun binaire périmé*

## Les binaires portent leurs correctifs

Un correctif dans la source ne sert à rien si le binaire final a été construit avant lui. La chaîne rattache donc chaque binaire à la source gelée **par hash, jamais par date** : chaque hôte empaqueté doit être égal à l'hôte construit à partir de ce gel (après le strip exact de l'empaqueteur), chaque fichier doit être une sortie enregistrée dont le hash de la source correspond à l'arborescence gelée, et une courte liste d'entrées fixées doit correspondre exactement.

> **Pourquoi par hash**
>
> Une candidate reposait sur un hôte GameCube construit le 7 novembre, d'anciennes bibliothèques Windows et des cœurs pour consoles portables antérieurs à BOLT, repris de dossiers de candidates plus anciennes. Une publication a été construite sur la candidate de la publication précédente au lieu de ses correctifs urgents, avec des hôtes remplacés à la main à côté de jumeaux périmés. Un correctif urgent a réutilisé des hôtes de bureau construits avant la correction, ce qui a modifié l'identité netplay d'un jeu et cassé le jeu en ligne. Ces trois cas échouent désormais aux contrôles.

*Section 10 · Manuel de survie*

## Pièges qui ont coûté de vraies heures

- **1. Une règle partagée a fermé quatre jeux publiés** *(PSP · Gundam, 2.2)* Une barrière de préchargement du pack entier écrite pour le nouveau jeu fermait les quatre anciens jeux PSP dès leur première image quand leurs packs étaient liés, et personne ne les a lancés. La barrière ne s'applique plus qu'aux jeux à préchargement seul.

- **2. Une liste dans trois empaqueteurs** *(PSP · Gundam, 2.2)* Le nouveau jeu manquait dans la liste des composants audio des trois empaqueteurs et s'arrêtait au début d'une cinématique. Il n'a été corrigé que dans un correctif urgent. D'où l'enregistrement à partir de `git grep`, à chaque emplacement.

- **3. Un cœur qui combat mais ne pouvait pas démarrer** *(PSP · Bleach, 2.3)* Cinq minutes de combat sans affichage, et rien ne se lançait depuis le lanceur, parce que l'enregistrement n'avait jamais commencé. Enregistrez en un seul commit, tôt.

- **4. "Not registered in table X"** *(2.2)* Ce message a arrêté la chaîne finale encore et encore. D'où le vérificateur.

- **5. Un gel exécuté deux fois** *(2.2)* Un redémarrage a relancé le gel et effacé 116 exceptions appliquées, car un nouveau gel commence sans aucune. Un seul gel par candidate ; les exceptions viennent après.

- **6. Des hashes de packs pointant vers des fichiers marqueurs** *(PSP · Gundam, 2.2)* Les cinq hashes de textures de la table de publication pointaient tous vers des fichiers de remplacement. Les packs sont désormais scellés et vérifiés par hash.

- **7. Le contrôle a testé l'ancien fichier** *(1.9)* L'empaquetage a échoué et le contrôle a validé le paquet précédent. Les étapes de build suppriment désormais d'abord leurs sorties, et le contrôle lit les contenus dans le paquet lui-même.

- **8. Un build final contrôlé comme une exécution de développement** *(2.1)* Une exécution de développement laisse désormais toujours une ligne OPEN, et la chaîne refuse le mode développement pour un build final.

- **9. Un nom d'utilisateur dans un binaire d'hôte** *(répétition 2.2)* Un hôte GBA construit avec les informations de débogage contenait le nom d'utilisateur de la machine de build. Une vérification des chemins s'exécute désormais juste après la construction des hôtes (imprimée en section 12).

- **10. Un disque plein qui affichait toujours OK** *(2.1)* Une machine de build est tombée à 0.2 GB et des moteurs de rendu ont été tronqués pendant que la préparation affichait OK. Des seuils d'espace dans les vérifications préalables et à chaque étape.

- **11. Un en-tête manquant a fait échouer un build final** *(2.4)* Un en-tête absent de la liste de gel fixée a arrêté une candidate aux lanceurs Linux. Prouvez d'abord que la liste est complète sur une copie gelée de brouillon.

- **12. Un plantage a masqué toutes les lignes suivantes** *(2.2)* Un paquet auquel il manquait un membre a fait planter tout le contrôle, si bien qu'aucune ligne suivante ne s'est exécutée. Un membre manquant est désormais une ligne FAIL.

*Section 11 · Apportez votre propre publication*

## Ce que vous pouvez copier tout de suite

**Enregistrez à partir du jeu précédent.** `git grep -l PREVIOUS_ID`, ajoutez le nouvel id à chaque fichier, un seul commit, puis un vérificateur qui parcourt chaque emplacement.

**Le comportement derrière un id.** Des tables indexées par id de jeu, pour qu'un jeu sans ligne exécute exactement l'ancien chemin.

**Supprimez d'abord les sorties.** Chaque étape de build supprime ses sorties avant de s'exécuter et en cas d'échec, si bien que rien de périmé ne peut jamais passer pour neuf.

**Par hash, jamais par date.** Rattachez chaque binaire final à la source gelée par hash, et refusez tout ce que vous ne pouvez pas rattacher.

*Section 12 · Code complet et réutilisable de la boîte à outils Nimbus*

## Code de référence réutilisable (ligne par ligne)

Chaque listing est un fichier Nimbus complet, tel que l'utilisent les versions publiées, sauf les deux extraits marqués avec leurs numéros de ligne. Les commentaires qui nommaient des filières internes, des personnes, des documents ou un nom d'utilisateur ont été raccourcis ; aucune ligne de code n'a été modifiée. Aucun de ces fichiers ne contient de clé, de certificat ou d'adresse. Les chemins sont relatifs au dossier des outils ou à l'arborescence des sources.

**Listing — 1. tools/ttt/check_ps2_game.sh — Le vérificateur d'enregistrement PS2** (Bash · 167 lignes)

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

**Listing — 2. renderer/base/include/nimbus/pack_preload_only.hpp — Une liste explicite par jeu** (C++ · 33 lignes)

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

**Listing — 3. gscore/include/gscore/gs_precompile.hpp lines 97–123 — Des lignes du moteur de rendu par jeu** (C++ · 27 lignes)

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

**Listing — 4. host-n6/nimbushost_psp_machine.c lines 695–701 — Des tables liées à un seul jeu** (C · 7 lignes)

```c
  m->tables[n] = nimbus_psp_kernel_hle(); m->table_names[n++] = NIMBUS_PSP_KERNEL_TABLE_NAME;
  m->tables[n] = nimbus_psp_sys_hle(); m->table_names[n++] = "sys(L7a)";
  m->tables[n] = nimbus_psp_sys_ext17_hle(); m->table_names[n++] = "sys-ext(1.7)";   /* NIDs Tag Team does not import */
  m->tables[n] = nimbus_psp_sys_ext20_hle(); m->table_names[n++] = "sys-ext(2.0)";   /* 2.0: NIDs only Ridge Racer 2 imports */
  const int is_bleach = m->cfg.program->game_id && !strcmp(m->cfg.program->game_id, "NPHG00087");   /* 2.3 (owner 2026-11-21): the 2.3 tables bind for Bleach only; every other PSP game binds exactly as in 2.2.1/2.2.2 */
  if (is_bleach) { m->tables[n] = nimbus_psp_sys_ext23_hle(); m->table_names[n++] = "sys-ext(2.3)"; }   /* 2.3: NIDs only NPHG00087 imports */
  m->tables[n] = nimbus_psp_io_hle(); m->table_names[n++] = "io(L6)";
```

**Listing — 5. tools/releases/2.4/host_paths_check24.py — Aucun chemin de machine de build dans un hôte** (Python 3 · 53 lignes)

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

<!-- Chapitre 10: D'une application à trois -->

*Chapitre 10 · Produits*

# D'une application à trois : détacher des jeux en applications autonomes

Parfois, un jeu mérite sa propre application : son propre nom et sa propre icône, sa propre Library, son propre calendrier de publication. Ce chapitre montre comment détacher des jeux d'un lanceur multijeu sans forker le code. Une seule arborescence des sources construit chaque application. Chaque application est une ligne dans une table, et un générateur transforme cette ligne en tout ce qui distingue l'application. Un seul outillage les construit, les contrôle et les publie toutes. L'exemple traité : trois applications GBA autonomes construites avec le même runtime, le même moteur de rendu et le même lanceur que l'application à 16 jeux.

Une seule arborescence · Une ligne par application · Installations côte à côte · Un seul outillage · Mesuré à partir du code · Code de référence réutilisable inclus

*Section 01 · Principes d'ingénierie fondamentaux*

## Pas de fork : une arborescence, une ligne par application

La façon évidente de créer une deuxième application est de copier la première et de la modifier. En une semaine, les copies divergent, un correctif arrive dans l'une et pas dans les autres, et chaque bug doit être corrigé trois fois. Gardez plutôt une seule arborescence des sources, et faites de tout ce qui diffère d'une application à l'autre des **données** : une ligne par application dans une seule table. Un générateur lit la ligne choisie au moment du build et produit le nom de l'application, son id de paquet, ses dossiers, ses couleurs, son blason et sa liste de jeux. Le code du runtime, du moteur de rendu, de l'hôte et du lanceur est le même pour chaque application.

*Figure 1 — Tout ce qui distingue une application est une ligne ; tout ce qui la fait fonctionner est partagé.*

> Libellés du schéma: UNE ARBORESCENCE · UNE LIGNE PAR APPLI · UN GÉNÉRATEUR · TABLE DES APPLIS · saba · kirba · triba · nom, id de paquet, dossiers, · palette, blason, jeux · GÉNÉRATEUR · constantes Java, en-tête C, · sauvegardes permises ; refuse · une ligne invalide ou absente · CODE PARTAGÉ · cœurs liftés, runtime CPU, · périphériques, rendu, hôte, · netplay, lanceur · TROIS APPLIS · Chacune son installation, · Library, sauvegardes et · publication, côte à côte · Le build choisit une ligne (NIMBUS_GBA_APP) ; un build sans ligne, avec une ligne inconnue ou une ligne provisoire pour une publication est refusé.

*Section 02 · Le partage*

## Ce que toutes les applications partagent, ce que chacune possède

**Partagé, identique dans les trois applications.** Le runtime CPU et les périphériques GBA, le module de cœur natif, le runtime audio, le moteur de rendu partagé, les hôtes, le lobby, le lanceur, les trois couches de plateforme et l'empaqueteur. Un correctif apporté à l'un d'eux arrive une seule fois et parvient à chaque application lors de sa prochaine publication.

**Propre à chaque application, et entièrement fait de données.** Sa ligne de table, ses icônes pour chaque plateforme, ses relevés de publication, et les données propres à chaque jeu (la recette du cœur de chaque jeu, les réglages de l'hôte, les états Quick Match). La liste d'autorisation des sauvegardes est un seul fichier partagé, mais chaque application est construite avec ses seules lignes.

### Identité, par produit

|  | TNRP | SABA | KirBA | TriBA |
|---|---|---|---|---|
| **Id d'application Android** | `com.nimbus.crossplay` | `org.nimbusrecomp.saba` | `org.nimbusrecomp.kirba` | `org.nimbusrecomp.azle01` |
| **Titre de l'application** | Nimbus | SABA by TNRP | KirBA by TNRP | TriBA by TNRP |
| **Dossier de configuration Linux** | `nimbus` | `nimbus-saba` | `nimbus-kirba` | `nimbus-zelda` |
| **Id de bureau Linux** | nimbus | saba | kirba | triba |
| **Dossier Windows** | `Nimbus` | `NimbusSaba` | `NimbusKirba` | `NimbusZelda` |
| **Jeux** | 16 | 3 | 2 | 2 cartouches (l'une contient deux jeux) |

L'arborescence autonome est une sœur de l'arborescence à 16 jeux, et non une copie tenue à jour en parallèle : l'hôte GBA y a gagné le netplay en rollback, les états de départ enregistrés et jusqu'à quatre consoles reliées. Cela ne pose pas de problème, car les deux produits partagent une conception et un outillage, pas un binaire.

*Section 03 · Des données, pas des branches*

## La ligne d'application et son générateur

Chaque ligne contient le nom, le titre et la version de l'application, son code de version et son paquet Android, son espace de noms de configuration et son dossier de projet, son id Linux et son dossier Windows, ses icônes, son blason et sa palette de 23 couleurs, les dossiers qu'elle parcourt pour trouver les fichiers du joueur, une liste de mots de marque qu'elle ne doit jamais afficher, et ses jeux avec leurs places et leurs modes. Une ligne SABA est reproduite dans la section 12.

**Ce que le générateur écrit.** Une classe Java de constantes pour Android, un en-tête C de macros et une liste de jeux en X-macro pour le code natif, et la part de l'application dans la liste d'autorisation des sauvegardes. Les trois viennent de la même ligne au moment de la configuration : ils ne peuvent donc pas se contredire.

**Ce qu'il refuse.** Aucune application choisie, une application inconnue, plus de 15 jeux, un id de jeu qui n'est pas fait de six lettres majuscules ou chiffres, des places qui ne forment pas une plage continue de 2 à 4, un indicateur de préchargement en désaccord avec la liste de préchargement du moteur de rendu, et des hashes de ROM ou de carte manquants. Une ligne provisoire ne peut produire qu'un build DEV.

*Section 04 · Coexistence*

## Installer côte à côte

Un joueur peut avoir toutes les applications installées en même temps : deux applications ne peuvent donc jamais partager une installation, un dossier de réglages ou une sauvegarde. La règle est simple : **chaque endroit où une application écrit est nommé par sa ligne**.

**Android.** Le source Java garde un seul paquet pour toutes les applications. À l'empaquetage, le manifeste est renommé avec l'id d'application de la ligne, le libellé et l'icône sont remplacés, et l'empaqueteur refuse tout autre id. Chaque application est donc une installation distincte, avec ses propres données et son propre chemin de mise à jour.

**Linux et Windows.** Les ids de configuration, de projet, de cache et de bureau sous Linux, ainsi que le dossier d'installation et le mutex d'instance unique sous Windows, viennent tous de la ligne. Un contrôle lit le lanceur et le bootstrap construits, et échoue s'ils contiennent encore les noms de dossiers de l'application à 16 jeux, ou le chemin personnel d'une machine de build.

**Sauvegardes.** La sauvegarde de chaque jeu se trouve dans le dossier de données de sa propre application, avec des fichiers supplémentaires pour la deuxième à la quatrième console reliée. Les sauvegardes netplay, les sauvegardes Quick Match et les états ne sont jamais enregistrés dans la sauvegarde personnelle du joueur.

**Ne renommez jamais une application publiée.** Une application a gardé exprès les noms de dossiers et l'id Android de sa première publication. Les renommer aurait rendu orphelins les jeux importés, les packs et les sauvegardes du joueur, et cassé la mise à jour sur place. Une fois publiée, l'identité est définitive.

*Section 05 · Présentation*

## Noms, icônes et marques déposées

Une application autonome montre partout son propre nom au joueur : titre de fenêtre, menus, boîtes de dialogue de fichiers, cartes. Chaque ligne nomme ses jeux avec les titres propres à l'application (les cartes de l'application Sonic affichent « Speedster Advance 1–3 »), et porte un motif de mots de marque que le build ne doit jamais afficher. Un contrôle de marque compare les fichiers construits à ce motif. Il existe parce que la première version candidate d'une application a été rejetée pour un reste de texte de marque dans son titre de fenêtre, ses menus et sa boîte de dialogue de fichiers.

L'apparence est aussi faite de données : un blason (boussole, mouvement ou prisme), une palette de 23 couleurs dont la complétude est vérifiée, et un ordre des cartes et des emplacements du lanceur qui suivent l'ordre des jeux de la ligne.

*Section 06 · En ligne*

## Un netplay différent pour chaque produit

Les applications autonomes utilisent le rollback par défaut ; l'application à 16 jeux utilise le lockstep (chapitre 8). Le choix est négocié, jamais supposé :

**Négocié dans la poignée de main.** Un pair qui prend en charge le rollback annonce un indicateur de protocole. Une session à deux joueurs utilise le rollback quand les deux côtés l'activent ; un salon à trois ou quatre joueurs se replie sur le lockstep si un pair ne l'a pas. Le lockstep ne peut être imposé que par une option de ligne de commande, ou par un réglage réservé au développement qu'un build de publication ignore.

**Des états de départ enregistrés, sinon pas de session.** Un hôte refuse de démarrer sans un état de départ enregistré pour chaque place, et un invité charge l'état de l'hôte ou refuse. Chaque appareil commence le match à partir exactement des mêmes octets, ce dont le rollback dépend.

*Section 07 · Infrastructure en ligne*

## Garder toutes les applications en ligne sur une seule infrastructure

Une application détachée ne doit pas avoir besoin de ses propres serveurs. Chaque application parle au même lobby, à la même liste de relais et au même service de tickets de salon rollback que l'application à 16 jeux. Aucun de ces services ne sait quelle application l'appelle : le protocole du lobby n'a aucun champ d'application. Sur le réseau, un jeu est nommé par deux champs fixes, son id de disque ou de cartouche (8 octets) et le nom du dossier de son cœur (32 octets), reproduits dans la section 12. Tout le reste en découle.

### Partagé, et propre à chaque application

| Élément | Partagé par toutes les applications | Conservé par chaque application |
|---|---|---|
| **Lobby** | Un protocole, un format de paquet réseau, un service : salons publics, Quick Match, résultats, tournois | Rien ; l'application n'est jamais nommée |
| **Relais** | Un catalogue de serveurs généré, intégré à chaque application dans le même ordre | Rien |
| **Salons rollback** | Un service de tickets de salon avec son propre protocole | Rien |
| **Identité du joueur** | Le format : une clé de signature locale, pas de comptes, un pseudo attribué au premier arrivé et un code ami | La clé elle-même, dans le dossier de données de l'application |
| **Réglages et sauvegardes** | Les formats et les règles de la liste d'autorisation cloud | Les réglages, le coffre de sauvegardes par id de jeu et la part de la liste d'autorisation pour ses propres jeux |

**Qui joue contre qui.** Le lobby regroupe les joueurs par id de jeu, nom de cœur et version de protocole, plus les places et le mode pour les salons de plus de deux joueurs. Deux applications qui font tourner le même jeu avec le même cœur se retrouvent dans un même bassin ; toute autre différence sépare le bassin. La région ne sert qu'à choisir le relais le plus proche ; elle ne sépare jamais les joueurs.

**Deux vérifications de plus avant un match.** Les hôtes échangent directement leurs identités et refusent toute discordance, et le hello d'un salon exige le même id de jeu et la même empreinte de cœur de chaque côté. Le lobby ne fait que mettre les joueurs en relation ; il ne transporte jamais le trafic du jeu.

**Ajouter un jeu ou une application.** Aucune modification du serveur et aucun enregistrement : un nouvel id de jeu forme son propre bassin la première fois que quelqu'un se met en file avec lui. Le serveur ne garde des limites de places que pour quelques jeux ; tout autre jeu reçoit la valeur par défaut. Un groupe compte 8 membres quand le client de chaque membre le permet, sinon 4.

**Des amis d'un jeu à l'autre.** Les amis, la présence et les groupes couvrent tous les jeux. La présence porte l'id du jeu, si bien qu'un ami voit à quoi vous jouez. Une invitation de groupe pour un jeu absent de l'appareil le signale : "PARTY GAME … IS NOT ON THIS DEVICE".

### Faire évoluer le protocole sans casser personne

Chaque requête porte un octet de version, et cet octet est signé : une requête faite pour une version ne peut donc pas être rejouée comme une autre. Un client de version 1 ne voit jamais un salon de plus de deux places et n'est jamais regroupé avec des entrées de file de version 2 : les jeux à deux joueurs ont donc continué de fonctionner sans changement quand les salons jusqu'à quatre sont arrivés. Les nouveaux types de requête s'ajoutent sans rien casser : un lobby plus ancien y répond par "unknown request kind" et le client affiche "Friends need a newer lobby" au lieu d'échouer. Le catalogue des relais ne fait que s'allonger, car un caractère de chaque code de salon sert d'index dans ce catalogue : le réordonner enverrait les anciens codes vers le mauvais relais.

*Section 08 · Publier*

## Un seul outillage, de nombreuses applications

Chaque outil de publication boucle sur les applications à construire (`NIMBUS_GBA_APPS`). Les outils écrits pour les deux premières applications ont publié la troisième avec, pour seule différence, une autre liste.

| Étape | Ce qu'elle fait, ce qu'elle refuse |
|---|---|
| **Racine de travail** | Configure une nouvelle racine de build par application pour Linux, Windows et Android ; ne reconfigure jamais une racine existante ni celle d'un tirage gelé |
| **Vérification de la racine de build** | Refuse tout dossier de build configuré depuis une autre arborescence des sources, et une chaîne d'outils dont les bibliothèques d'exécution contiennent des chemins de dossier personnel |
| **Moteurs de rendu** | Reconstruits pour chaque plateforme après la vérification de la racine, puis le bootstrap Windows qui embarque le hash du moteur de rendu |
| **Tirage DEV** | Tous les bundles de toutes les applications choisies ; refuse une arborescence modifiée et n'écrase jamais un bundle |
| **Tirage de candidate** | Exige un feu vert explicite, des arborescences propres, chaque dossier de packs, des chaînes d'outils propres et des lignes non provisoires ; exécute les contrôles ; écrit un reçu qui nomme les révisions du produit et des outils |
| **Contrôles** | Espace de noms sur chaque plateforme, marque, membres, packs, performances locales |
| **Vérification des membres** | Relit chaque membre dans les paquets terminés et compare chacun à son hash recalculé |
| **Publication** | Téléverse vers une publication brouillon, vérifie le hash calculé par le site d'hébergement pour chaque fichier, puis publie ; refuse un tag déjà publié ; ajouter des packs plus tard ne remplace jamais un fichier différent |

*Section 09 · Exemple traité*

## Exemple traité : deux applications en une semaine

| Quand | Ce qui s'est passé |
|---|---|
| **29 nov.** | Les instantanés rollback rapides et le transport rollback arrivent dans l'arborescence autonome |
| **30 nov.** | Alpha 1.0 de la première application autonome : tour 1 rejeté pour du texte de marque, tour 2 publié avec ses builds, ses sommes de contrôle et ses notes de version ; packs HD ajoutés le même jour |
| **1 déc., matin** | La table des applications : les catalogues de l'interface et des paquets choisis à partir d'un seul profil d'application, deux nouvelles lignes provisoires, des packs associés par manifeste, la prise en charge du blason et de l'icône |
| **1 déc., 12:09** | Le premier jeu Sonic Advance se lance depuis sa nouvelle Library |
| **6 déc.** | Les deux nouvelles lignes passent en Alpha 1.0 non provisoire, code de version 100 |
| **7 déc.** | Quatre candidates en une journée ; la quatrième est mise en ligne le soir, les deux applications publiées avec le même outillage |
| **8 déc.** | La version suivante de la première application démarre sur sa propre branche, et sa ligne rejoint la table |

Les deuxième et troisième applications ont demandé une semaine entre la première ligne et la publication, parce qu'il n'a fallu écrire pour elles que des données.

*Section 10 · Manuel de survie*

## Pièges qui ont coûté de vraies heures

- **1. Un dossier de build venu d'une autre arborescence** *(Racines de build)* Un dossier configuré depuis une autre copie de travail construit discrètement cette copie. La vérification de la racine de build le refuse désormais.

- **2. Des chemins personnels dans les binaires Windows** *(Chaîne d'outils)* Une chaîne d'outils Windows précompilée inscrivait le chemin personnel de sa machine de build dans chaque lanceur et chaque bootstrap. La chaîne d'outils est désormais reconstruite proprement et vérifiée.

- **3. Du texte de marque dans une candidate** *(Première application, tour 1)* Des mots de marque oubliés dans le titre de fenêtre, les menus et la boîte de dialogue de fichiers ont fait rejeter une candidate. D'où le motif de marque par ligne et son contrôle.

- **4. Renommer rendrait les sauvegardes orphelines** *(Identité)* Changer les dossiers ou l'id Android d'une application publiée ferait perdre au joueur ses imports et ses sauvegardes, et casserait les mises à jour. L'identité publiée ne change jamais.

- **5. Changer de branche sous un build en cours** *(Worktrees)* Un moteur de rendu a été construit depuis la mauvaise branche, parce que quelqu'un a changé de branche dans un worktree qu'un build en arrière-plan était en train de lire.

- **6. Reconstruire dans un tirage gelé** *(Tirages)* Ne reconstruisez jamais dans les arborescences d'un tirage, et ne relancez jamais un tirage vers un dossier de sortie non vide.

- **7. Une table de sauvegardes indexée sur la mauvaise région** *(Sonic Advance)* Les lignes de sauvegarde utilisaient l'id européen au lieu de l'id américain choisi. Les ids de jeu viennent de l'étape d'admission, jamais des noms de fichiers.

- **8. Un match nul que personne ne détectait** *(Sonic Advance 3)* Un Quick Match à deux joueurs qui se terminait sur TIME OVER ne rapportait aucun résultat, jusqu'à deux candidates plus tard, quand la règle de résultat a appris à surveiller l'état de fin propre au niveau.

- **9. D'anciens cœurs avec un nouvel hôte** *(Version suivante, DEV 1)* Des cœurs inchangés, avec un hôte qui cadençait avant d'afficher, se fermaient dès la première image. Affichez tard, et protégez ce point.

- **10. Chaque application est un joueur différent** *(Identité)* La clé d'identité se trouve dans le dossier de données de chaque application : un joueur a donc un pseudo et une liste d'amis par application. Dites-le dans l'application ; le protocole pourrait porter une identité partagée, mais aucun lanceur ne l'utilise encore.

- **11. Un bassin séparé par un build** *(Mise en relation)* L'id de jeu, le nom du cœur et la version du protocole forment ensemble le bassin. Un build DEV avec un nom de cœur différent attend seul dans sa file, sans bruit, et ne rencontre jamais un build de publication.

- **12. Un correctif, toutes les applications** *(Services partagés)* Un défaut du lobby ou d'un relais touche toutes les applications à la fois. Testez une modification de service avec le plus ancien client publié de chaque application, pas seulement le plus récent.

*Section 11 · Apportez vos propres produits*

## Ce que vous pouvez copier tout de suite

**Une ligne par produit.** Nom, id de paquet, dossiers, palette et jeux dans une seule table ; tout le reste est partagé.

**Un générateur au moment de la configuration.** Produisez les constantes de chaque langage à partir de la même ligne, et refusez un build sans ligne ou avec une ligne invalide.

**Renommer à l'empaquetage, pas dans le source.** Gardez un seul paquet source et donnez à chaque application son propre id quand le paquet est lié.

**Aucun champ d'application sur le réseau.** Nommez les jeux, pas les applications, dans le protocole en ligne ; toute nouvelle application est en ligne dès le premier jour, sans modification du serveur.

**Des contrôles qui lisent les binaires.** Cherchez dans les fichiers construits les dossiers d'une autre application, les chemins personnels et les mots de marque, pas seulement dans le source.

*Section 12 · Code complet et réutilisable de la boîte à outils Nimbus*

## Code de référence réutilisable (ligne par ligne)

Tiré de l'arborescence autonome : le hook de build complet, plus quatre extraits marqués de leurs numéros de ligne. Aucune ligne de code n'a été modifiée. Les chemins sont relatifs à l'arborescence des sources.

**Listing — 1. platform/common/gba_app.cmake — Choisir l'application au moment de la configuration** (CMake · 24 lignes)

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

**Listing — 2. platform/common/gba_apps.json lines 1–36 — La ligne d'une application** (JSON · 36 lignes)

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

**Listing — 3. platform/common/gba_app.py lines 23–81 — Charger et vérifier une ligne** (Python 3 · 59 lignes)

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

**Listing — 4. lobby/lobby_proto.h lines 33–42 — Comment un jeu est nommé sur le réseau** (C · 10 lignes)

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

**Listing — 5. lobby/lobby_proto.h lines 106–119 — Des salons jusqu'à quatre à côté de la version 1** (C · 14 lignes)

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
