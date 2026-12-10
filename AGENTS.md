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
- Avant d'ajouter ou de modifier un réglage envoyé à Roblox (`FFlag…`,
  `FInt…`, `DFFlag…`, `DFInt…`), le vérifier sur le binaire avec
  `scripts/audit_roblox_fast_flags.py` : un réglage envoyé sous le mauvais
  préfixe est ignoré sans message, et il ne faut jamais réduire un budget en
  dessous de la valeur d'origine de Roblox.

## CI

Le workflow « CI » doit être entièrement vert : « Repository contracts » et
« Native build » sur x86_64 et aarch64. Un échec est une régression à
corriger, pas un échec connu à ignorer. Les trois échecs hérités du dépôt
d'origine ont été corrigés (scripts de test importables par `unittest`,
pilote Vulkan logiciel `mesa-vulkan-drivers` sur les machines de CI).
