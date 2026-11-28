# apres avoir lancer "jenga build" j'ai obtenu :

mesure 1 = 32 millisecondes
mesure 2 = 3  milliseconde 

# explication de l'ecart 

La première construction est longue parce que le système de build doit compiler l'intégralité des fichiers source à partir de zéro et générer les fichiers objets puis l'exécutable. tandis que lors de la deuxieme construction Le système de build compare la date de dernière modification des fichiers sources avec celle des fichiers déjà compilés et Comme aucun fichier source n'a été modifié, Jenga détecte que tout est déjà à jour il n'a donc rien besoin de re-compiler et saute directement l'étape de compilation.