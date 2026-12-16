<p align="center">
  <img src="../../assets/cover.jpg" width="300" alt="TNRP's Declassified Recomp Survival Guide, couverture">
</p>

<h1 align="center">TNRP's Declassified Recomp Survival Guide</h1>

<p align="center">
  <b>Un manuel gratuit sur la recompilation statique, écrit à partir du code et des archives de The Nimbus Recompilation Project.</b><br>
  Première édition · décembre 2026 · 10 chapitres · 223 pages
</p>

<p align="center">
  <a href="https://nimbusrecomp.org/textbook/fr/"><b>Lire en ligne</b></a> ·
  <a href="TNRP-Declassified-Recomp-Survival-Guide-fr.pdf"><b>PDF</b></a> ·
  <a href="TNRP-Declassified-Recomp-Survival-Guide-fr.md"><b>Markdown</b></a> ·
  <a href="https://nimbusrecomp.org/">nimbusrecomp.org</a>
</p>

<p align="center">
  <a href="../../README.md">Édition en anglais</a>
</p>

---

## Ce qu'est ce livre

Ce livre rassemble ce que The Nimbus Recompilation Project (TNRP) a appris en transformant des jeux de console en programmes natifs. Les jeux viennent de quatre consoles (GameCube, Game Boy Advance, PSP et PlayStation 2), et ils tournent tous sur un seul moteur partagé : un seul moteur de rendu, un hôte par console et un seul lanceur, sous Linux, Windows et Android. Le code propre à chaque jeu est lifté à l'avance en code natif et envoie des commandes typées directement à ce moteur de rendu. Rien n'est émulé.

Chaque chapitre a été écrit à partir du code et des archives du projet. Quand un chapitre donne un nombre, ce nombre a été mesuré sur l'un des jeux du projet, et le chapitre dit ce qui a été mesuré et sur quoi. Quand il imprime du code, ce code est inchangé, et son fichier et ses numéros de ligne sont indiqués.

## Trois façons de le lire

| Édition | Idéal pour |
|---|---|
| **[Lecteur web](https://nimbusrecomp.org/textbook/fr/)** | Lire dans un navigateur : un livre dont on tourne les pages, en doubles pages sur ordinateur, une page à la fois avec balayage sur téléphone, une vue de lecture sur une seule page, des listings de code repliables, un sommaire et une recherche plein texte |
| **[PDF](TNRP-Declassified-Recomp-Survival-Guide-fr.pdf)** | Lire hors ligne et imprimer : 223 pages avec la couverture, le sommaire, les numéros de page et des signets pour chaque partie et chaque chapitre |
| **[Markdown](TNRP-Declassified-Recomp-Survival-Guide-fr.md)** | Assistants IA, recherche et outils de texte : le livre entier dans un seul fichier, avec les titres, les tableaux et chaque listing de code sous forme de bloc délimité |

## Sommaire

### Partie I · Fondements
Pourquoi recompiler, et la règle unique qui décide si un portage est rapide : rien d'émulé.

1. **Pourquoi la recompilation statique : ce que peut devenir un jeu natif.** Ce que gagne un jeu natif sur un moteur partagé : 24 jeux sur trois plateformes, le jeu multiplateforme en ligne, des modes multijoueurs que les jeux n'ont jamais eus, des mods, des packs de textures construits à partir du jeu lui-même, et une vitesse qui dépasse celle de l'émulateur derrière lequel il a commencé.
2. **Laisser la boîte derrière soi : pourquoi un émulateur recompilé est lent.** Lifter le CPU est nécessaire, mais loin d'être suffisant. Où passe le temps d'image quand le matériel de la console vient avec, et comment la voie directe, native, le récupère.

### Partie II · Mettre un jeu en route
D'un disque ou d'une ROM à un cœur natif qui joue un combat, puis à un cœur rapide sans saccade due aux shaders.

3. **Du disque au premier combat jouable.** Le parcours du Nimbus Lifter sur les quatre consoles : la prise en charge du jeu, l'exécutable, les imports et les lacunes, le lifting et le build, puis le premier vrai combat.
4. **Accélérer un cœur lifté.** Mesurez d'abord, corrigez l'architecture, ajoutez des chemins rapides, écrivez des natifs à la main là où le profil l'indique, et terminez par PGO et BOLT, sans perdre un seul bit d'exactitude.
5. **Zéro saccade due aux shaders.** Chaque pipeline GPU dont un jeu peut avoir besoin est construit avant l'image 1 : des ensembles de démarrage indépendants du contenu, des lignes de shader rapides, une passe de première ouverture et une récolte sur quatre appareils.

### Partie III · Image et son
Des packs de textures HD construits à partir du jeu lui-même, et le son et les cinématiques qui l'accompagnent.

6. **Créer des packs de textures HD.** Énumérez chaque texture de façon statique, capturez l'alpha avant l'agrandissement, construisez des masters 4x, puis cinq packs dans des formats GPU.
7. **Son et cinématiques.** Un son identique sur un PC et sur un téléphone : l'audio de chaque console reproduit exactement en arithmétique entière sur un temps virtuel, l'audio comme partie du déterminisme et de chaque état sauvegardé, le bon décodeur choisi par un outil, et des images HD substituées dans les cinématiques du jeu lui-même.

### Partie IV · Publier
Le jeu en ligne entre plateformes, des publications qui ne cassent jamais les jeux plus anciens, et un seul moteur publié sous forme de plusieurs applications.

8. **Mettre un jeu recompilé en ligne.** Un code natif déterministe est tout ce dont le jeu en ligne a besoin : le lockstep des entrées pour les jeux de console, un rollback de type GGPO pour les applications GBA autonomes, x86-64 et arm64 identiques au bit près, des états de départ Quick Match, les câbles link et le sans-fil ad hoc transportés en ligne, et la traque des désynchronisations qui passent entre les mailles.
9. **Publier sans casser les jeux plus anciens.** Ajouter un jeu sans toucher à aucun jeu publié : l'enregistrer en un seul commit, garder son comportement derrière son propre identifiant, prouver en y jouant que les anciens jeux n'ont pas changé, et faire tourner une chaîne de publication qui refuse tout ce qu'elle ne peut pas rattacher à la source gelée.
10. **D'une application à trois.** Des applications autonomes issues d'une seule arborescence des sources : une ligne par application, un générateur, des installations côte à côte, et chaque application en ligne sur la même infrastructure.

## Comment chaque chapitre est construit

Chaque chapitre a le même squelette, pour que vous trouviez le même type de contenu au même endroit :

- un plan du chapitre et un diagramme ;
- les sections qui enseignent la méthode ;
- **Pièges qui ont coûté de vraies heures** : les erreurs qui ont fait perdre du temps au projet, avec l'endroit où chacune s'est produite ;
- **Ce que vous pouvez copier tout de suite** : les idées à reprendre dans votre propre projet ;
- du code de référence, imprimé ligne par ligne avec son chemin de fichier et ses numéros de ligne.

## Avertissement

TNRP's Declassified Recomp Survival Guide. Première édition, décembre 2026. © 2026 The Nimbus Recompilation Project.

Les titres de jeux cités dans ce livre sont des marques de leurs propriétaires respectifs. Ce livre et le projet ne sont ni affiliés à ces propriétaires ni approuvés par eux. Aucune donnée de jeu n'est incluse ni distribuée.

## Licence

Voir [LICENSE](../../LICENSE).
