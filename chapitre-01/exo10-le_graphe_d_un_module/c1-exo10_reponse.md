# il est question pour nous dans cet exercice d'ouvrir NKCanvas.jenga , relever ses dependances directes et les dependances de ses dependances. ensuite, dessiner le graphe des deux niveaux. et repondre  a la question de savoir combien de dependances il faut construire avant lui.

dans le fichier "NKCanvas.jenga " au niveau de la ligne 41 j'ai pu relever les dependances directes suivantes:

_canvasDeps = ["NKWindow", "NKFont", "NKImage", "NKStream", "NKTime", "NKGlad", "NKThreading"]
 avec 

NKWindow =["NKCore", "NKMath", "NKInput","NKThreading"]
NKFont = [" NKImage","NKStream","NKCore"]
NKImage = ["NKStream","NKCore"]
NKSream = ["NKCore"]
NKTime = ["NKCore"]
# graphe 

voici le graphe 

 NKCanvas 
 ├──  NKWindow
 │    ├──  NKCore
 │    ├──  NKMath
 │    ├──  NKInput
 │    └──  NKThreading
 ├──  NKFont
 │    ├──  NKImage
 │    ├──  NKStream
 │    └──  NKCore
 ├──  NKImage
 │    ├──  NKStream
 │    └──  NKCore
 ├──  NKStream
 │    └──  NKCore
 ├──  NKTime
 │    └──  NKCore
 ├──  NKThreading
 │    └──  NKCore
 └──  NKUI (Optionnel)
      ├──  NKWindow
      └──  NKFont


#  pour contruire NKCanvas, je doit tout d'abord resoudre ou compiler toutes ses dependances transitives des deux niveaux