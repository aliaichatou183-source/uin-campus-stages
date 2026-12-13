# Données

- `demo/` : jeu de démonstration **fictif** (9 fichiers CSV + `integrite.hmac`, UTF-8 avec BOM, séparateur `;`).
  Chargeable depuis le menu « Données » de `uin-stages` ou en indiquant ce dossier ; vérifié par
  `test_stages_persistance`.
- `local/` : vos sauvegardes de travail (ignoré par Git, voir `.gitignore`).

Ne placez jamais ici de données personnelles réelles.

## Ne modifiez pas ces fichiers à la main
Chaque fichier est signé (`integrite.hmac`) et en lecture seule. Une modification manuelle (même d'une
virgule) est détectée et le chargement est refusé. Pour changer des données, utilisez l'application
puis « Sauvegarder ». Vous pouvez ouvrir les CSV dans un tableur **pour les consulter**.
