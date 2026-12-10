# Règles du dépôt pour les agents

Ce dépôt est le fork personnel de LightZirconite de
[komaruworld/mocktail](https://github.com/komaruworld/mocktail). Ces règles
passent avant les habitudes par défaut d'un agent.

## Branches et publication

- Travailler directement sur `main`. Pas de pull request dans ce dépôt.
- Si une branche est inévitable (session cloud, travail en parallèle), la
  fusionner dans `main` sans PR dès que le travail est vérifié, pousser `main`,
  puis supprimer la branche en local et sur GitHub.
- Pousser sur `main` fait partie du travail normal ici : chaque push reconstruit
  les paquets et met à jour la release `continuous`. Après un push, vérifier que
  les workflows « Native packages » puis « Flatpak » réussissent.
- Seule exception : une branche qui porte une PR ouverte vers le dépôt
  d'origine reste en place jusqu'à ce que cette PR soit fusionnée ou fermée.

## Commits

- Conventional Commits en anglais, un commit par changement vérifié.
- Auteur : `LightZirconite <123307773+LightZirconite@users.noreply.github.com>`.
- Jamais de `Co-authored-by` ni de mention d'une IA dans les commits.

## Pull requests vers le dépôt d'origine

- Seulement quand le propriétaire le demande.
- Le modèle de PR d'origine interdit le texte généré par IA : préparer la
  branche et les faits, le propriétaire écrit la description lui-même.
- N'y mettre que ce qui sert le projet d'origine : pas le README du fork, pas
  les réglages de workflows propres au fork, pas ce fichier.

## Priorités techniques

- Matériel cible : AMD et Steam Deck (Mesa RADV). NVIDIA n'est pas prioritaire.
- Objectif principal : fluidité en jeu (images par seconde, saccades, temps de
  chargement des textures).
- `config/mocktail.example.yaml` et `src/runtime/runtime_config_bootstrap.cc`
  documentent la même configuration et doivent rester identiques : un test le
  vérifie. Quand ce modèle change (y compris en reprenant le dépôt d'origine),
  ajouter son empreinte à `kShippedRuntimeConfigFingerprints` : le test
  `MatchesShippedExampleAndDocumentsEveryDefault` affiche la valeur. Sans elle,
  les configurations jamais modifiées ne suivraient plus les nouveaux réglages.

## Échecs de CI déjà connus

Ces échecs existaient avant le fork et ne bloquent pas la release :

- `WindowPointerCaptureSdlTest.X11` dans « Native build ».
- Deux tests de scripts Python et la vérification du profil
  `2.727.1199 (2628)` sans source de bootstrap figée, dans
  « Repository contracts ».
