#include <stdio.h>
#include <string.h>
#include <ctype.h> 




//le, chat, noir, dort, le, chien, joue, et, le, chat, lit, un, radar, est, un, palindrome, roma, et, amor, sont, des, anagrammes, mange, une, pomme, et, programme yaakoub buokaay level enu chien niche

// definition des constatntes :
#define MAX_MOTS 500
#define MAX_CAR 50
#define MAX_POS 100

//-----structure mot et statistique:-----//
struct Mot
{
    char mot[MAX_CAR];
    int occurrence;
    int longueur;
    int position[MAX_POS];
    
};

struct Statistique
{
    int nb_total,nb_unique;
    float diversite,lenMoyenne;
    char pluslong[MAX_CAR],pluscourt[MAX_CAR],plusfrequent[MAX_CAR];

    /* data */
};

//---------------VARIABLE global----------//
struct Mot tabmot[MAX_MOTS];
int nbmot=0;

void affichermot(int i){
    printf(".--------------------------------------------------.\n");
    printf("|mot:%-8s| occ :%-5d| long :%-5d|pos :",tabmot[i].mot,tabmot[i].occurrence,tabmot[i].longueur);
        for (int j = 0; j < tabmot[i].occurrence; j++)
        {
           printf("%d ",tabmot[i].position[j]);
        }
        printf("\n:--------------------------------------------------:\n");
        printf("\n");

}


//-------------STATISTIQUE----------------//
// le nombre total des mots 
int nb_total(){
    int total=0;
    for (int  i = 0; i < nbmot; i++)
    {
        total+=tabmot[i].occurrence;
        /* code */
    }
    return total;
    
}
//calculer le nombre des mots unique/total des mots
float calculerdiversiter(){
    int total =nb_total();
    if (total==0)
    {
        return 0;
        /* code */
    }
    return (float)nbmot/total;
    
}
//calculer longueur moyenne = ((longueur * occurence) de chaque mot )/nb_total
float calculerlongueurmoyenne(){
    int somme=0;
    int total=nb_total();
    for (int i = 0; i < nbmot; i++)
    {
        somme += tabmot[i].longueur * tabmot[i].occurrence;
        /* code */
    }
    if (total==0)
    {
       return 0;
    }
    return (float)somme/total;
    
}
//detecter le plus long/court mot 
void longcourtmot(char longmot[],char courtmot[]){
    strcpy(longmot,tabmot[0].mot);
    strcpy(courtmot,tabmot[0].mot);
    for (int i = 1; i < nbmot; i++)
    {
        if (tabmot[i].longueur>strlen(longmot))
        {
            strcpy(longmot,tabmot[i].mot);

            /* code */
        }
        if (tabmot[i].longueur<strlen(courtmot))
        {
            strcpy(courtmot,tabmot[i].mot);

            /* code */
        }
       
        
        
    }
    
}
//le mot le plus repeter dans le texte 
void frequencemax(char freqmax[]){
    int max = tabmot[0].occurrence;
    strcpy(freqmax,tabmot[0].mot);
    for (int i = 1; i < nbmot; i++)
    {
        if (tabmot[i].occurrence>max)
        {
           max=tabmot[i].occurrence;
           strcpy(freqmax,tabmot[i].mot);
        }
        
    }
    
}
//appeler a tous les fonctions de calcule de statistique , et afficher 
void afficherstatistique(){
    struct Statistique s;
    s.nb_total=nb_total();
    s.nb_unique=nbmot;
    s.diversite=calculerdiversiter();
    s.lenMoyenne=calculerlongueurmoyenne();
    longcourtmot(s.pluslong,s.pluscourt);
    frequencemax(s.plusfrequent);

        printf(".------------------------------------------.\n");
        printf("|        Statistiques Globales :           |\n");
        printf(":------------------------------------------:\n");
        printf("| 1.Nombre de mots differents :     %-5d  |\n",s.nb_unique);
        printf("| 2.Nombre total de mots      :     %-5d  |\n",s.nb_total);
        printf("| 3.Mot le plus long.         :%-12s|\n",s.pluslong);
        printf("| 4.Mot le plus court         :    %s      |\n",s.pluscourt);
        printf("| 5.Mot le plus frequent      :    %s      |\n",s.plusfrequent);
        printf("| 6.Diversite lexicale        :    %.2f    |\n",s.diversite);
        printf("| 7.Longueur moyenne          :    %.2f    |\n",s.lenMoyenne);
        printf(".------------------------------------------.\n");


    }



//saisir le texte depuis le clavier , et remplacer '\n' par ' '
void saisireText(char texte[])
{
    printf("|saisir votre texte  (jusqu'a 500 mots ) :");
    fgets(texte,2000,stdin);
    int len =strlen(texte);

      if(len > 0 && texte[len-1] == '\n') {
        texte[len-1] = '\0';

     }

    



}

//
void nettoyerMot(char mot[])
{
    int i,j=0;
    char tempmot[MAX_CAR];
    for ( i = 0;mot[i]!='\0'; i++)
    {
        if (isalpha(mot[i]))
        {
            tempmot[j++]= tolower(mot[i]);
        }
        
    }
    tempmot[j]='\0';
    strcpy(mot,tempmot);

    
}


void analyserText( char texte[])
{
    char copitext[2000];
    strcpy(copitext,texte);
    char *mot=strtok(copitext, " \n,.!?;:-");
    int positionactuell=1;

    while (mot !=NULL)
    {
        nettoyerMot(mot);

        if (strlen(mot)>0)
        {
           int trouve=0;
           for (int i = 0; i < nbmot; i++)
           {
            if (strcmp(tabmot[i].mot,mot)==0)
            {
                
                tabmot[i].position[tabmot[i].occurrence++]=positionactuell;
                trouve =1;
                break;

                /* code */
            }
            
           }
           if (!trouve &&nbmot<MAX_MOTS)
           {
            strcpy(tabmot[nbmot].mot,mot);
            tabmot[nbmot].longueur=strlen(mot);
            tabmot[nbmot].occurrence=1;
            tabmot[nbmot].position[0]=positionactuell;
            
            nbmot++;
           }
           positionactuell++;
           
        }
        mot=strtok(NULL," \n,.!?;:-");
        
    }
    
    
}




void afficherDictionnaire(){
   
    printf(".--------------------------------------------------.\n");
    printf("|                 DICTIONNAIRE :                   |\n");
    printf(":--------------------------------------------------:\n");
    printf("|   Mot   | occurences |   longueur   |  position  |\n");
    printf(":--------------------------------------------------:\n");
    for (int i = 0; i < nbmot; i++)
    {
    printf("| %-15s%-15d%-10d",tabmot[i].mot,tabmot[i].occurrence,tabmot[i].longueur);
        for (int j = 0; j < tabmot[i].occurrence; j++)
        {
           printf("%d ",tabmot[i].position[j]);
        }
        printf("\n");
    }
    
}

// rechercher le mot exactement avec fonctions strcmp return 0 si 100% cpy
void recherchermotExact(){
    char motRechercher[MAX_CAR];

    printf("|Mot exact a chercher : ");

    fgets(motRechercher, sizeof(motRechercher), stdin);

    motRechercher[strcspn(motRechercher, "\n")] = '\0';
    
    nettoyerMot(motRechercher);
    int trouve =0;
    for (int i = 0; i < nbmot; i++)
    {
        if (strcmp(tabmot[i].mot,motRechercher)==0)
        {   printf("|-_-_-_-_-_-_-_-_-_-_Mot trouve :-_-_-_-_-_-_-_-_-_|\n");

           affichermot(i);
        trouve =1;
        break ;
        }
        
       
    }
    
if (!trouve)
{
   printf("|-_-_-_-_-_-_-_-_Mot non trouve :-_-_-_-_-_-_-_-_|\n");
}


}

// rechrche si sous chaine exisite dans une autre chaine strstr()
void recherchePartiellement()
{
    char motRechercher[MAX_CAR];
    printf("Mot partiel a chercher: ");
    fgets(motRechercher, sizeof(motRechercher), stdin);
    motRechercher[strcspn(motRechercher, "\n")] = '\0';

    nettoyerMot(motRechercher);
    int trouve =0;
    for (int i = 0; i < nbmot; i++)
    {
        if (strstr(tabmot[i].mot,motRechercher)!=0)
        {   printf("|-_-_-_-_-_-_-_-_-_-_Mot trouve :-_-_-_-_-_-_-_-_-_|\n");

           affichermot(i);
         }
        trouve =1;
       
       
        
       
    }
    
if (!trouve)
{
    printf("|-_-_-_-_-_-_-_-_Mot non trouve :-_-_-_-_-_-_-_-_|\n");


}

}

void menuRechrche(){
    int choix ;
    
    do
    {   printf(".------------------------------------------.\n");
        printf("|_-_-_-_-_-_MENU RCHERCHE-_-_-_-_-_-_-_-_-_|\n");
        printf(":------------------------------------------:\n");
        printf("|1.recherche un mot exact .                |\n");
        printf("|2.recherche un mot partiel .              |\n");
        printf("|0.retour .                                |\n");
        printf("|-_-_-_-_-_-Entrer votre choix :-_-_-_-_-_-|\n");
        printf(".------------------------------------------.\n");
        scanf("%d",&choix);
        getchar();
        switch (choix)
        {
        case 1 :
        recherchermotExact();

           
            break;
        case 2 :
        recherchePartiellement();

        break;


        case 0 :
        printf(".------------------------------------------.\n");
        printf("|_-_-_-_-_-_-_-RETOUR !!!-_-_-_-_-_-_-_-_-_|\n");
        printf(":------------------------------------------:\n");

        break;
         
        
        default:
        printf("Choix invalide!\n");
            break;
        }

        /* code */
    } while (choix!=0);
    


}

void trierAlphabetique() {
     printf("|-_-Liste avant :\n");
     for (int i = 0; i < nbmot; i++)
     {
        printf("| %-15s ", tabmot[i].mot);
        if ((i+1) % 4 == 0) printf("|\n");
     }
     printf("\n");


     for (int i = 0; i < nbmot-1; i++)
     {
        for (int j = 0; j < nbmot-i-1; j++)
        {
            if (strcmp(tabmot[j].mot,tabmot[j+1].mot)>0)
            {
                struct Mot temp=tabmot[j];
                tabmot[j]=tabmot[j+1];
                tabmot[j+1]=temp;

                /* code */
            }
            
            /* code */
        }
        
     }
     printf("\n|-_-Liste apres :\n");
     for (int i = 0; i < nbmot; i++)
     {
        printf("| %-15s ", tabmot[i].mot);
        if ((i+1) % 4 == 0) printf("|\n");
     }
     
     
     
    
}
void trierfrequence(){
    
    printf("\n|_-_-_Liste avant :-_-_-|\n");

    for (int i = 0; i < nbmot; i++)
     {
        printf("|mot :%-10s|occ(%-2d)|\n",tabmot[i].mot,tabmot[i].occurrence);
     }
     printf("\n");

       for (int i = 0; i < nbmot-1; i++)
     {
        for (int j = 0; j < nbmot-i-1; j++)
        {
            //
            if (tabmot[j].occurrence < tabmot[j+1].occurrence)
            {
                struct Mot temp=tabmot[j];
                tabmot[j]=tabmot[j+1];
                tabmot[j+1]=temp;

                /* code */
            }
            
            /* code */
        }
        
     }
      printf("\n|_-_-_Liste apres :-_-_-|\n");
     
     for (int i = 0; i < nbmot; i++)
     {
       printf("|mot :%-10s|occ(%-2d)|\n",tabmot[i].mot,tabmot[i].occurrence);
     }
    

}
void trierlongueur(){
    
    printf("\n|_-_-_Liste avant : -_-_-|\n");
    for (int i = 0; i < nbmot; i++)
     {
         printf("|mot :%-10s|long(%-2d)|\n",tabmot[i].mot,tabmot[i].longueur);
     }
     printf("|\n");

       for (int i = 0; i < nbmot-1; i++)
     {
        for (int j = 0; j < nbmot-i-1; j++)
        {
            //
            if (tabmot[j].longueur > tabmot[j+1].longueur)
            {
                struct Mot temp=tabmot[j];
                tabmot[j]=tabmot[j+1];
                tabmot[j+1]=temp;

                /* code */
            }
            
            /* code */
        }
        
     }
     printf("\n|_-_-_Liste apres : -_-_-|\n");
     for (int i = 0; i < nbmot; i++)
     {
         printf("|mot :%-10s|long(%-2d)|\n",tabmot[i].mot,tabmot[i].longueur);
     }
    

}



void menutri()
{
    int choix ;
    do
    {
        printf("\n.------------------------------------------.\n");
        printf("|_-_-_-_-_-_-_-_-MENU TRI-_-_-_-_-_-_-_-_-_|\n");
        printf(":------------------------------------------:\n");
        printf("|1.trier par ordre alphabetique.           |\n");
        printf("|2.trier par frequence (decroissante).     |\n");
        printf("|3.trier par longueur (croissante).        |\n");
        printf("|0.retour                                  |\n");
        printf("|-_-_-_-_-_Entrer votre choix :-_-_-_-_-_-_|\n");
        printf(".------------------------------------------.\n");
        scanf("%d",&choix);
        getchar();
        switch (choix)
        {
        case 1 :
        trierAlphabetique();     
        break;
        case 2 :
        trierfrequence();
        break;
        case 3 :
        trierlongueur();
        break;
        case 0 :
        printf(".------------------------------------------.\n");
        printf("|_-_-_-_-_-_-_-RETOUR !!!-_-_-_-_-_-_-_-_-_|\n");
        printf(":------------------------------------------:\n");
        break;
        default:
        printf("Choix invalide!\n");
            break;
        }
        /* code */
    } while (choix!=0);
    
}
/*Palindrome : mot qui se lit de la même façon à l'endroit et à l'envers
Exemple : "radar", "kayak"*/
int palindromes(char mot[]){
    int n =strlen(mot);
    for (int i = 0; i < n/2; i++)
    {
       if (mot[i] !=mot[n-i-1])
       {
        return 0;
       } 
    }
    return 1;
    
}
void afficherpalindromes(){
    printf("\n");
    int trouve =0;
    for (int i = 0; i < nbmot; i++)
    {
        if (palindromes(tabmot[i].mot))
        {
            printf("|-_-_-_-_-_-_-_ palindrome trouve : _-_-_-_-_-_-_-|\n");
            
            affichermot(i);


             trouve=1;
            /* code */
        }
        
       
        /* code */
    }
    if (!trouve)
    {
        printf(".------------------------------------------.\n");
        printf("|_-_-_-_AUCUNE PALINDROME TROUVE_-_-_-_-_-_|\n");
        printf(":------------------------------------------:\n");

        /* code */
    }
    
}


void trialpha(char mot[])
{
    int n =strlen(mot);
    for (int i = 0; i < n-1; i++)
    {
        for (int j = i+ 1; j < n; j++)
        {
            if (mot[i]>mot[j])
            {
                 char temp = mot[i];
                 mot[i]=mot[j];
                 mot[j]=temp;
            }
        }
    }
}
/* Anagramme : deux mots avec les mêmes lettres mais dans un ordre différent
 Exemple : "chien" et "niche"*/
int anagrammes(char mot1[],char mot2[]){
    if (strlen(mot1)!=strlen(mot2)) return 0;
    char m1[MAX_CAR],m2[MAX_CAR];
    strcpy(m1,mot1);
    strcpy(m2,mot2);
    trialpha(m1);
    trialpha(m2);
    return strcmp(m1,m2)==0;
   
}
void afficheranagramme(){

int trouve =0;
for (int i = 0; i < nbmot; i++)
{
    for (int j = i+1; j < nbmot; j++)
    {
        if (anagrammes(tabmot[i].mot,tabmot[j].mot))
        {
            printf("|-_-_-_-_-_-_-_- anagramme trouve : -_-_-_-_-_-_-_-|\n");
               affichermot(i);
               affichermot(j);
            
            trouve =1;
            /* code */
        }
        
        /* code */
    }
    
    /* code */
}
if (!trouve)
{
        printf(".------------------------------------------.\n");
        printf("|_-_-_-_AUCUNE ANAGRAMME TROUVE-_-_-_-_-_-_|\n");
        printf(":------------------------------------------:\n");
    /* code */
}

}

void afficherNuage(){
        printf(".------------------------------------------.\n");
        printf("|_-_-_-_-_-_-NUAGE DES MOTS-_-_-_-_-_-_-_-_|\n");
        printf(":------------------------------------------:\n");
    for (int i = 0; i < nbmot; i++)
    {
        printf("|%-10s : ",tabmot[i].mot);
        for (int j = 0; j < tabmot[i].occurrence; j++)
        {
            printf(" * ");
            /* code */
        }
        printf("\n");
        
        /* code */
    }
    

}

void menuanalyses(){
    int choix ;
    do
    {
      printf("\n.------------------------------------------.\n");
        printf("|_-_-_-_-_-_-_-_-MENU ANALYSES-_-_-_-_-_-_-|\n");
        printf(":------------------------------------------:\n");
        printf("|1.palindromes.                            |\n");
        printf("|2.anagrammes.                             |\n");
        printf("|3.nuage de mots.                          |\n");
        printf("|0.retour                                  |\n");
        printf("|-_-_-_-_-_Entrer votre choix :-_-_-_-_-_-_|\n");
        printf(".------------------------------------------.\n");
        scanf("%d",&choix);
        getchar();
        switch (choix)
        {
        case 1 :
        afficherpalindromes();    
        break;
        case 2 :
        afficheranagramme();
        break;
        case 3 :
        afficherNuage();
        break;
        case 0 :
        printf(".------------------------------------------.\n");
        printf("|_-_-_-_-_-_-_-RETOUR !!!-_-_-_-_-_-_-_-_-_|\n");
        printf(":------------------------------------------:\n");
        break;
        default:
        printf(".------------------------------------------.\n");
        printf("|_-_-_-_-_-_CHOIX INVALIDE !!!_-_-_-_-_-_-_|\n");
        printf(":------------------------------------------:\n");
            break;

        }
    } while (choix!=0);
    

}

void menuprincipal(){
    char texte[2000];
    int choix ;
    do
    {   printf(".------------------------------------------.\n");
        printf("|             Menu principal :             |\n");
        printf(":------------------------------------------:\n");
        printf("| 1.Saisir un texte et analyser.           |\n");
        printf("| 2.Afficher tous les mots (dictionnaire). |\n");
        printf("| 3.Rechercher un mot.                     |\n");
        printf("| 4.Trier les mots.                        |\n");
        printf("| 5.Statistiques globales.                 |\n");
        printf("| 6.Analyses.                              |\n");
        printf("| 0.Quitter le programme .                 |\n");
        printf(".------------------------------------------.\n");

        printf("|-_-_-_-_-_-_-_-Votre choix:");
        scanf("%d",&choix);
        getchar();
        switch (choix)
        {
        case 1:
        saisireText(texte);
        analyserText(texte);
        
        
        break;

        case 2 :
        afficherDictionnaire();

        break;

        case 3:
        menuRechrche();

        break;

        case 4:
        menutri();

        break;

        case 5:
        afficherstatistique();

        break;

        case 6 :
        menuanalyses();

        break;

        case 0:
        printf(".------------------------------------------.\n");
        printf("|_-_-_-_-_-_AU REVOIR @YOUCODE_-_-_-_-_-_-_|\n");
        printf(":------------------------------------------:\n");
      

        break;


        
        default:
        printf(".------------------------------------------.\n");
        printf("|_-_-_-_-_-_CHOIX INVALIDE !!!_-_-_-_-_-_-_|\n");
        printf(":------------------------------------------:\n");
            break;
        }

        /* code */
    } while (choix!=0);
    

}

int main(){
    menuprincipal();
   

    return 0;
}


