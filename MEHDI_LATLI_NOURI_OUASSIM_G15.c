
  /**--------------------------------------------------------**/
  /**       C o n v e r s i o n   Z vers C (Standard)        **/
  /**             Réalisée par Pr D.E ZEGOUR                 **/
  /**             E S I - Alger                              **/
  /**             Copywrite 2014                             **/
  /**--------------------------------------------------------**/

   
  /* VARIABLES DECLARATION */
  #include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <time.h>
  #include <stdbool.h>
  typedef char * string255 ;
  typedef char * string2 ;
  #define True 1
  #define False 0

  /** Implémentation **\: FICHIER 
  /* Traitement des fichiers ouverts */

  /* Traitement des fichiers ouverts */

  struct _Noeud
    {
      FILE * Var_fich ;
      char * Nom_fich ;
      int Sauv_pos;
      struct _Noeud *Suiv ;
    } ;

  typedef struct _Noeud * _Ptr_Noeud;

  _Ptr_Noeud  _Pile_ouverts  = NULL;

  /* Teste si un fichier est ouvert */
  _Ptr_Noeud _Ouvert ( char * Fp)
    {
      _Ptr_Noeud P;
      bool Trouv ;
      P = _Pile_ouverts; Trouv = False ;
      while ((P != NULL) && ! Trouv )
        if ( strcmp(P->Nom_fich, Fp) == 0)
        Trouv = True;
        else P = P->Suiv;
      return P;
    }

  
  void _Empiler_ouvert ( char *Fp, FILE *Fl)
    {
      _Ptr_Noeud  P ;
      P = (_Ptr_Noeud) malloc( sizeof( struct _Noeud)) ;
      P->Nom_fich = Fp;
      P->Var_fich = Fl;
      P->Suiv = _Pile_ouverts;
      _Pile_ouverts = P;
    }

  
  char * _Depiler_ouvert ( FILE *Fl)
    {
      char * Fp = malloc (100);
      _Ptr_Noeud P,  Prec  ;
      P= _Pile_ouverts;
      Prec = NULL;
      while (P->Var_fich != Fl )
        { Prec = P ; P = P->Suiv ;}
      strcpy(Fp, P->Nom_fich);
      if (Prec != NULL)
        Prec->Suiv = P->Suiv;
      else _Pile_ouverts = P->Suiv;
      free (P);
      return Fp ;
    }


  

  typedef char _Tx[255];
  typedef string255 Typestruct1_s;
  typedef _Tx Typestruct1_s_Buf;


  

 void Ouvrir_s(FILE **s, char *Fp, char *Mode)
{
    _Ptr_Noeud P = _Ouvert(Fp);
    if (P != NULL)
    {
        P->Sauv_pos = ftell(P->Var_fich);
        fclose(P->Var_fich);
    }

    if (strcmp(Mode, "A") == 0)
        *s = fopen(Fp, "r+b");  
    else if (strcmp(Mode, "R") == 0)
        *s = fopen(Fp, "rb");   
    else
        *s = fopen(Fp, "w+b"); 

    _Empiler_ouvert(Fp, *s);
}


  void Fermer_s ( FILE * s )
    {
      char * Fp = malloc(100);
      _Ptr_Noeud P;
      strcpy(Fp, _Depiler_ouvert(s));
      fclose(s) ;
      /* Ya-til un fichier ouvert avec le m?me nom ?  */
      /* Si Oui, le R?ouvrir ? la position sauvegard?e */
      P =  _Ouvert (Fp);
      if ( P != NULL)
      {
        s = fopen(P->Nom_fich, "r+b");
        fseek(s, P->Sauv_pos, 0);
      }
    }

  void Ecrireseq_s ( FILE * s, Typestruct1_s Buf  )
    {
      Typestruct1_s_Buf Buffer ;
      int I, J;
     for(J=0; J<= strlen(Buf); ++J)
         Buffer[J] = Buf [J];
      fwrite(&Buffer, sizeof( Typestruct1_s_Buf), 1, s)  ;
    }

  void Ecriredir_s ( FILE * s, Typestruct1_s Buf, int N )
    {
      Typestruct1_s_Buf Buffer ;
      int I, J;
     for(J=0; J<= strlen(Buf); ++J)
         Buffer[J] = Buf [J];
      fseek(s, (long) (N-1)* sizeof(  Typestruct1_s_Buf), 0);
      fwrite(&Buffer, sizeof( Typestruct1_s_Buf), 1, s)  ;
    }

  void Lireseq_s ( FILE * s, Typestruct1_s Buf )
    {
      Typestruct1_s_Buf Buffer ;
      int I, J;
      if (fread(&Buffer, sizeof( Typestruct1_s_Buf), 1, s) != 0) {
      for(J=0; J<= strlen(Buffer); ++J)
        Buf [J] = Buffer[J]  ;
      }
    }

  void Liredir_s ( FILE * s, Typestruct1_s Buf, int N)
    {
      Typestruct1_s_Buf Buffer ;
      int I, J;
      fseek(s, (long) (N-1)* sizeof( Typestruct1_s_Buf), 0 );
      fread(&Buffer, sizeof( Typestruct1_s_Buf), 1, s);
      for(J=0; J<= strlen(Buffer); ++J)
        Buf [J] = Buffer[J]  ;
    }

  void Rajouter_s ( FILE * s, Typestruct1_s Buf )
    {
      Typestruct1_s_Buf Buffer ;
      int I, J;
     for(J=0; J<= strlen(Buf); ++J)
         Buffer[J] = Buf [J];
      fseek(s, 0, 2); /* Fin du fichier */
      fwrite(&Buffer, sizeof( Typestruct1_s_Buf), 1, s)  ;
    }

  bool Finfich_s (FILE * s)
    {
      long K = ftell(s);
      fseek(s, 0, 2); /* Fin du fichier */
      long K2 = ftell(s);   /* position ? partir du debut */
      if  (K==K2)
        { fseek(s, K, 0); return 1;}
      else
        { fseek(s, K, 0); return 0;}
    }

  int Alloc_bloc_s (FILE * s)
    {
      long K;
      fseek(s, 0, 2); /* Fin du fichier */
      K = ftell(s);   /* position ? partir du debut */
      K = K / sizeof (Typestruct1_s_Buf);
      K ++;
      return(K);
    }


  /** Implémentation **\: ARBRE BINAIRE DE CHAINES DE CARACTERES**/

  /** Arbres de recherche binaire **/

  typedef string255 Typeelem_As   ;
  typedef struct Noeud_As * Pointeur_As ;

  struct Noeud_As
    {
      Typeelem_As  Val ;
      Pointeur_As Fg ;
      Pointeur_As Fd ;
      Pointeur_As Pere ;
     } ;

  Typeelem_As Info_As( Pointeur_As P )
    { return P->Val;   }

  Pointeur_As Fg_As( Pointeur_As P)
    { return P->Fg ; }

  Pointeur_As Fd_As( Pointeur_As P)
    { return P->Fd ; }

  Pointeur_As Pere_As( Pointeur_As P)
    { return P->Pere ; }

  void Aff_info_As ( Pointeur_As P, Typeelem_As Val)
    {
       strcpy( P->Val , Val );
    }

  void Aff_fg_As( Pointeur_As P, Pointeur_As Q)
    { P->Fg =  Q;  }

  void Aff_fd_As( Pointeur_As P, Pointeur_As Q)
    { P->Fd =  Q ; }

  void Aff_pere_As( Pointeur_As P, Pointeur_As Q)
    { P->Pere =  Q ; }

  void Creernoeud_As( Pointeur_As *P)
    {
      *P = (struct Noeud_As *) malloc( sizeof( struct Noeud_As))   ;
      (*P)->Val = malloc(255 * sizeof(string255));
      (*P)->Fg = NULL;
      (*P)->Fd = NULL;
      (*P)->Pere = NULL;
    }

  void Liberernoeud_As( Pointeur_As P)
    { free( P ) ; }

  /** Variables du programme principal **/
  FILE *F;
  Typestruct1_s S ;
  Pointeur_As Bst0=NULL;
  Pointeur_As Bst1=NULL;
  Pointeur_As Bst2=NULL;
  Pointeur_As Bst3=NULL;
  int I;
  string2 X;
  string2 Y;
  string2 Z;
  int D;
  int Level;
  int Res;
  bool Here;
  int Choice;

  /** Fonctions standards **/

  int Aleanombre( int N )
    { return ( rand() % N ); }

  char  *Aleachaine ( int N )
    {
      int k;
      char  * Chaine = malloc(N+1);

      char Chr1[26] = "abcdefghijklmnopqrstuvwxyz";
      char Chr2[26] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

      for (k=0;k<N; k++)
        switch ( rand() % 2 ){
        case 0 :  *(Chaine+k) = Chr1[rand() % 26] ; break ;
        case 1 :  *(Chaine+k) = Chr2[rand() % 26] ; break ;
        }
      Chaine[k] =  '\0' ;

      return (Chaine);
    }

  char *Caract ( string255 Ch , int I )
    {
      char *s = malloc(2);
      s[0] = Ch[I-1];
      s[1] = '\0';
      return  s;
    }

  int Max (int a, int b)
    {
      if (a > b) return(a);
      else return(b);
    }


  /** Prototypes des fonctions **/

  void Generate_and_readfile (FILE **F);
  void Insertion_bst0(Pointeur_As *Bst, char *Word);
  void Create_bst0 (FILE *F , Pointeur_As *Bst1);
  void Inorder (Pointeur_As *R);
  void Rotation_gauche (Pointeur_As *A , Pointeur_As *N);
  void Rotation_droite (Pointeur_As *A , Pointeur_As *N);
  void Rotation_to_root (Pointeur_As *A , Pointeur_As *N);
  void Insertion_bst1 (Pointeur_As *Bst1 , string255 *Word);
  void Create_bst1 (FILE *F , Pointeur_As *Bst1);
  void Build_bst1_from_bst0 (Pointeur_As *P , Pointeur_As *Bst1 , string2 *X , string2 *Y , string2 *Z);
  int  Calc_depth (Pointeur_As *Bst2) ;
  void Rotation_to_middle(Pointeur_As *Bst2, Pointeur_As *N, int *Depth_rot);
  void Insertion_bst2 (Pointeur_As *Bst2 , string255 *Word , int *Length);
  void Create_bst2(FILE *F, Pointeur_As *Bst2);
  void Insertion_bst3 (Pointeur_As *Bst3 , string255 *Word);
  void Create_bst3 (FILE *F , Pointeur_As *Bst3);
  int  Countwords (Pointeur_As *R) ;
  void Node_level (Pointeur_As *R , int *Level , int *Res);
 void Search_for_word(char *Word, Pointeur_As *Bst1, Pointeur_As *Bst2, Pointeur_As *Bst3, char *X, char *Y, char *Z);
  bool  Search_in_bst2 (Pointeur_As *R , string255 *Word) ;
  bool Search_in_bst1(Pointeur_As *R, string255 Word, string2 *X, string2 *Y, string2 *Z) ;
  bool  Search_in_bst3 (Pointeur_As *R , string255 *Word , string2 *X , string2 *Y , string2 *Z) ;
  void Search_in_range (Pointeur_As *Bst1 , Pointeur_As *Bst2 , Pointeur_As *Bst3 , string2 *X , string2 *Y , string2 *Z , string255 *Word1 , string255 *Word2);
  Pointeur_As Find_start_by_word (Pointeur_As *Bst , string255 *S_word) ;
  Pointeur_As Next_inorder (Pointeur_As *P) ;
  int Search_with_path_count(Pointeur_As *R, string255 Word);
  int Search_in_triple_with_path_count(Pointeur_As *Bst1, Pointeur_As *Bst2, Pointeur_As *Bst3, string255 Word, string2 X, string2 Y, string2 Z);
  void Menu_option1();
  void Menu_option2();
  void Create_all_trees();
  void Perform_Range_simulations();
  int Count_nodes_in_range(Pointeur_As *R, string255 word1, string255 word2);
  int Count_nodes_in_triple_range(Pointeur_As *Bst1, Pointeur_As *Bst2, Pointeur_As *Bst3, 
                               string255 word1, string255 word2, string2 X, string2 Y, string2 Z);
  void Menu_option3();
  void Check_tree_structure (Pointeur_As *Bst);
  void Menu_option4();
  void Single_word_search();
  void Range_search();
  void Display_welcome();
  void Display_main_menu();

  /*----------------------------------------------------------*/
void Generate_and_readfile(FILE **F)
{
    char *S = malloc(256 * sizeof(char));
    char * _Sx = malloc(256 * sizeof(char));
    int I, J;

    if (S == NULL || _Sx == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    Ouvrir_s(F, "F2.z", "N");

    for (I = 1; I <= 10000; ++I)
    {
        J = Aleanombre(33);
        if (J == 0)
        {
            strcpy(_Sx, "Y");
            strcpy(S, _Sx);
            strcat(S, Aleachaine(Aleanombre(5) + 3));
        }
        else if (J == 1)
        {
            strcpy(_Sx, "Z");
            strcpy(S, _Sx);
            strcat(S, Aleachaine(Aleanombre(5) + 3));
        }
        else if (J == 2)
        {
            strcpy(_Sx, "a");
            strcpy(S, _Sx);
            strcat(S, Aleachaine(Aleanombre(5) + 3));
        }
        else
        {
            strcpy(S, Aleachaine(Aleanombre(5) + 3));
        }

        Ecrireseq_s(*F, S);
    }

    Fermer_s(*F);

   

    free(S);
    free(_Sx);
}

  /*----------------------------------------------------------*/
  

void Insertion_bst0(Pointeur_As *Bst, char *Word)
{
    Pointeur_As P = NULL;
    Pointeur_As Q = NULL;
    Pointeur_As Prt = NULL;
    char *Firstchar = malloc(2 * sizeof(char));
    bool Empty_bst = false;

    if (Firstchar == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    strcpy(Firstchar, Caract(Word, 1));

    Creernoeud_As(&P);
    Aff_info_As(P, Word);
    Aff_fg_As(P, NULL);
    Aff_fd_As(P, NULL);
    Aff_pere_As(P, NULL);

    if (*Bst == NULL)
    {
        *Bst = P;
        Empty_bst = true;
    }

    if (!Empty_bst)
    {
        Q = *Bst;
        Prt = NULL;

        while (Q != NULL)
        {
            Prt = Q;
            if (strcmp(Word, Info_As(Q)) < 0)
            {
                Q = Fg_As(Q);
            }
            else
            {
                Q = Fd_As(Q);
            }
        }

        Aff_pere_As(P, Prt);

        if (strcmp(Word, Info_As(Prt)) < 0)
        {
            Aff_fg_As(Prt, P);
        }
        else
        {
            Aff_fd_As(Prt, P);
        }
    }

    free(Firstchar);
}

  /*----------------------------------------------------------*/
  void Create_bst0(FILE *F , Pointeur_As *Bst1)
{
  
  Typestruct1_s S ;

  
  S = malloc(255 * sizeof(char));
  Ouvrir_s(&F , "F2.z" , "A" );
  while(!Finfich_s(F)) {
    Lireseq_s(F , S);
    Insertion_bst0(Bst1 , S);
  }
  Fermer_s(F);
}

  /*----------------------------------------------------------*/
  void Inorder(Pointeur_As *R)
{
    if (*R != NULL)
    {
        Pointeur_As left = Fg_As(*R);
        Inorder(&left);

        printf("%s\n", Info_As(*R));

        Pointeur_As right = Fd_As(*R);
        Inorder(&right);
    }
}

  /*----------------------------------------------------------*/
 void Rotation_gauche(Pointeur_As *A, Pointeur_As *N)
{
    Pointeur_As P = Pere_As(*N);
    Pointeur_As B = Fd_As(*N);

    if (P == NULL) // *N is root
    {
        *A = B;
        Aff_pere_As(B, NULL);
    }
    else
    {
        if (*N == Fg_As(P))
            Aff_fg_As(P, B);
        else
            Aff_fd_As(P, B);

        Aff_pere_As(B, P);
    }

    Aff_fd_As(*N, Fg_As(B));
    if (Fg_As(B) != NULL)
        Aff_pere_As(Fg_As(B), *N);

    Aff_fg_As(B, *N);
    Aff_pere_As(*N, B);
}

  /*----------------------------------------------------------*/
 void Rotation_droite(Pointeur_As *A, Pointeur_As *N)
{
    Pointeur_As P = Pere_As(*N);
    Pointeur_As B = Fg_As(*N);

    if (P == NULL) // *N is root
    {
        *A = B;
        Aff_pere_As(B, NULL);
    }
    else
    {
        if (*N == Fg_As(P))
            Aff_fg_As(P, B);
        else
            Aff_fd_As(P, B);

        Aff_pere_As(B, P);
    }

    Aff_fg_As(*N, Fd_As(B));
    if (Fd_As(B) != NULL)
        Aff_pere_As(Fd_As(B), *N);

    Aff_fd_As(B, *N);
    Aff_pere_As(*N, B);
}

  /*----------------------------------------------------------*/
  void Rotation_to_root(Pointeur_As *A, Pointeur_As *N)
{
    Pointeur_As P = NULL;

    while (Pere_As(*N) != NULL) {
        P = Pere_As(*N);
        if (*N == Fg_As(P)) {
            Rotation_droite(A, &P);
        } else {
            Rotation_gauche(A, &P);
        }
    }

    *A = *N;  
}

  /*----------------------------------------------------------*/
void Insertion_bst1(Pointeur_As *Bst1, string255 *Word)
{
    /** Variables locales **/
    Pointeur_As P = NULL;
    Pointeur_As Q = NULL;
    Pointeur_As Prt = NULL;
    string2 Firstchar;
    bool Empty_bst;

    /** Corps du module **/
    Firstchar = malloc(2 * sizeof(char));
    if (Firstchar == NULL) {
        fprintf(stderr, "Memory allocation failed for Firstchar\n");
        return;
    }

    strcpy(Firstchar, Caract(*Word, 1));

    Creernoeud_As(&P);
    if (P == NULL) {
        fprintf(stderr, "Memory allocation failed for new node\n");
        free(Firstchar);
        return;
    }

    P->Val = malloc(255 * sizeof(char));
    if (P->Val == NULL) {
        fprintf(stderr, "Memory allocation failed for node value\n");
        free(P);
        free(Firstchar);
        return;
    }

    strcpy(P->Val, *Word);
    P->Fg = NULL;
    P->Fd = NULL;
    P->Pere = NULL;

    
    if (*Bst1 == NULL) {
        *Bst1 = P;
        Empty_bst = True;
    } else {
        Empty_bst = False;
    }

    if (!Empty_bst) {
        Q = *Bst1;
        Prt = NULL;
        while (Q != NULL) {
            Prt = Q;
            if (strcmp(*Word, Info_As(Q)) < 0) {
                Q = Fg_As(Q);
            }
            else {
                Q = Fd_As(Q);
            }
        }

        
        Aff_pere_As(P, Prt);
        if (strcmp(*Word, Info_As(Prt)) < 0) {
            Aff_fg_As(Prt, P);
        }
        else {
            Aff_fd_As(Prt, P);
        }

        
        if ((strcmp(Firstchar, "Y") == 0) || (strcmp(Firstchar, "Z") == 0) || (strcmp(Firstchar, "a") == 0)) {
            Rotation_to_root(Bst1, &P);
        }
    }

    free(Firstchar);
}

/*----------------------------------------------------------*/
 void Create_bst1(FILE *F, Pointeur_As *Bst1)
{
    
    Typestruct1_s S;

    
    S = malloc(255 * sizeof(char));
    Ouvrir_s(&F, "F2.z", "A");
    
    while (!Finfich_s(F)) {
        Lireseq_s(F, S);
        Insertion_bst1(&*Bst1, &S);
    }
    
    Fermer_s(F);
    free(S);  // Free allocated memory to avoid leaks
}

int Calc_depth(Pointeur_As *Bst2) 
{
   
    int Calc_depth2;
    int Depth;
    Pointeur_As _Px1 = NULL;
    Pointeur_As _Px2 = NULL;

    
    if (*Bst2 == NULL) {
        Calc_depth2 = -1;
    }
    else {
        _Px1 = Fg_As(*Bst2);
        _Px2 = Fd_As(*Bst2);
        Depth = 1 + Max(Calc_depth(&_Px1), Calc_depth(&_Px2));
        Calc_depth2 = Depth;
    }
    
    return Calc_depth2;
}

/*----------------------------------------------------------*/
void Rotation_to_middle(Pointeur_As *Bst2, Pointeur_As *N, int *Depth_rot)
{
    /** Variables locales **/
    Pointeur_As P = NULL;
    int Depth2;
    int max_depth;

    /** Corps du module **/
    
    Depth2 = 0;
    P = *N;
    while (Pere_As(P) != NULL) {
        P = Pere_As(P);
        Depth2 = Depth2 + 1;
    }
    
   
    *Bst2 = P;
    
    
    max_depth = Calc_depth(Bst2);
    
    
    if (*Depth_rot >= max_depth) {
        *Depth_rot = max_depth - 1;
        if (*Depth_rot < 1) {
            *Depth_rot = 1;
        }
    }
    
    
    while ((Depth2 > *Depth_rot) && (Pere_As(*N) != NULL) && (*Depth_rot > 0)) {
        
        Pointeur_As parent = Pere_As(*N);
        if (Pere_As(parent) == NULL) {
           
            break;
        }
        
        P = Pere_As(*N);
        if (*N == Fg_As(P)) {
            Rotation_droite(&*Bst2, &P);
        } else {
            Rotation_gauche(&*Bst2, &P);
        }
        
        
        Depth2 = 0;
        P = *N;
        while (Pere_As(P) != NULL) {
            P = Pere_As(P);
            Depth2 = Depth2 + 1;
        }
        
        
        if (Depth2 == 0) {
            break;
        }
    }
    
    
    P = *N;
    while (Pere_As(P) != NULL) {
        P = Pere_As(P);
    }
    *Bst2 = P;
}

/*----------------------------------------------------------*/
void Insertion_bst2(Pointeur_As *Bst2, string255 *Word, int *Length)
{
    /** Variables locales **/
    Pointeur_As P = NULL;
    Pointeur_As Q = NULL;
    Pointeur_As Prt = NULL;
    string2 Firstchar;
    bool Empty_bst;
    int Middle_depth;
    int Tree_depth;
    int current_node_depth;

    /** Corps du module **/
    Firstchar = malloc(2 * sizeof(char));
    Empty_bst = False;
    strcpy(Firstchar, Caract(*Word, 1));
    
    Creernoeud_As(&P);
    Aff_info_As(P, *Word);
    Aff_fg_As(P, NULL);
    Aff_fd_As(P, NULL);
    Aff_pere_As(P, NULL);
    
    if (*Bst2 == NULL) {
        *Bst2 = P;
        Empty_bst = True;
    }
    
    
    if (!Empty_bst) {
        Q = *Bst2;
        Prt = NULL;
        while (Q != NULL) {
            Prt = Q;
            if (strcmp(*Word, Info_As(Q)) < 0) {
                Q = Fg_As(Q);
            } else {
                Q = Fd_As(Q);
            }
        }
        
        Aff_pere_As(P, Prt);
        if (strcmp(*Word, Info_As(Prt)) < 0) {
            Aff_fg_As(Prt, P);
        } else {
            Aff_fd_As(Prt, P);
        }
        
        
        if ((strcmp(Firstchar, "Y") == 0) || (strcmp(Firstchar, "Z") == 0) || (strcmp(Firstchar, "a") == 0)) {
            
            Tree_depth = Calc_depth(&*Bst2);
            
           
            Middle_depth = Tree_depth / 2;
            
            
            
            if (Middle_depth < 1) {
                Middle_depth = 1;
            }
            if (Middle_depth >= Tree_depth) {
                Middle_depth = Tree_depth - 1;
                if (Middle_depth < 1) {
                    Middle_depth = 1;
                }
            }
            
            
            Rotation_to_middle(&*Bst2, &P, &Middle_depth);
        }
    }
    
    free(Firstchar);
}

/*----------------------------------------------------------*/
void Create_bst2(FILE *F, Pointeur_As *Bst2)
{
    /** Variables locales **/
    Typestruct1_s S;
    int Length;

    /** Corps du module **/
    S = malloc(255 * sizeof(char));
    if (S == NULL) {
        fprintf(stderr, "Memory allocation failed for S\n");
        return;
    }
    
    Ouvrir_s(&F, "F2.z", "A");
    Length = 0;
    
    while (!Finfich_s(F)) {
        Lireseq_s(F, S);
        Insertion_bst2(&*Bst2, &S, &Length);
        Length = Length + 1;
    }
    
    Fermer_s(F);
    free(S);
}
  /*----------------------------------------------------------*/
 void Insertion_bst3(Pointeur_As *Bst3, string255 *Word)
{
    /** Variables locales **/
    Pointeur_As P = NULL;
    Pointeur_As Q = NULL;
    Pointeur_As Prt = NULL;
    string2 Firstchar;
    bool Empty_bst;

    /** Corps du module **/
    Firstchar = malloc(2 * sizeof(char));
    Empty_bst = False;

    strcpy(Firstchar, Caract(*Word, 1));

    Creernoeud_As(&P);
    Aff_info_As(P, *Word);
    Aff_fg_As(P, NULL);
    Aff_fd_As(P, NULL);
    Aff_pere_As(P, NULL);

    /* If tree is empty */
    if (*Bst3 == NULL) {
        *Bst3 = P;
        Empty_bst = True;
    }

    if (!Empty_bst) {
        Q = *Bst3;
        Prt = NULL;
        while (Q != NULL) {
            Prt = Q;
            if (strcmp(*Word, Info_As(Q)) < 0) {
                Q = Fg_As(Q);
            }
            else {
                Q = Fd_As(Q);
            }
        }

        
        Aff_pere_As(P, Prt);
        if (strcmp(*Word, Info_As(Prt)) < 0) {
            Aff_fg_As(Prt, P);
        }
        else {
            Aff_fd_As(Prt, P);
        }

        
        if ((strcmp(Firstchar, "Y") != 0) && (strcmp(Firstchar, "Z") != 0) && (strcmp(Firstchar, "a") != 0)) {
            Rotation_to_root(&*Bst3, &P);
        }
    }
}

  /*----------------------------------------------------------*/
  void Create_bst3(FILE *F, Pointeur_As *Bst3)
{
    /** Variables locales **/
    Typestruct1_s S;

    /** Corps du module **/
    S = malloc(255 * sizeof(char));
    Ouvrir_s(&F, "F2.z", "A");
    
    while (!Finfich_s(F)) {
        Lireseq_s(F, S);
        Insertion_bst3(&*Bst3, &S);
    }
    
    Fermer_s(F);
    free(S);  
}

  /*============================================================================*/
  /*============================================================================*/
 int Countwords(Pointeur_As *R) 
{
    /** Variables locales **/
    int Countwords2;
    int Count;
    int L_count;
    int R_count;
    string255 Word;
    string2 Firstchar;
    Pointeur_As _Px1 = NULL;
    Pointeur_As _Px2 = NULL;

    /** Corps du module **/
    Word = malloc(255 * sizeof(char));
    Firstchar = malloc(2 * sizeof(char));

    Count = 0;

    if (*R != NULL) {
        strcpy(Word, Info_As(*R));
        strcpy(Firstchar, Caract(Word, 1));

        
        if ((strcmp(Firstchar, "Z") == 0) || (strcmp(Firstchar, "Y") == 0) || (strcmp(Firstchar, "a") == 0)) {
            Count = 1;
        } else {
            Count = 0;
        }

        _Px1 = Fg_As(*R);
        L_count = Countwords(&_Px1);

        _Px2 = Fd_As(*R);
        R_count = Countwords(&_Px2);

        Count = Count + L_count + R_count;
    }

    Countwords2 = Count;

   
    free(Word);
    free(Firstchar);

    return Countwords2;
}

  /*============================================================================*/
  void Node_level(Pointeur_As *R, int *Level, int *Res)
{
    /** Variables locales **/
    string255 X;
    string2 Firstchar;
    Pointeur_As _Px1 = NULL;
    int _Px2;
    Pointeur_As _Px3 = NULL;
    int _Px4;

    /** Corps du module **/
    X = malloc(255 * sizeof(char));
    Firstchar = malloc(2 * sizeof(char));

    if (*R == NULL) {
        *Res = *Res;  
        free(X);
        free(Firstchar);
        return;
    }

    if (*Level == 0) {
        strcpy(X, Info_As(*R));
        strcpy(Firstchar, Caract(X, 1));
        if ((strcmp(Firstchar, "Y") == 0) || (strcmp(Firstchar, "Z") == 0) || (strcmp(Firstchar, "a") == 0)) {
            *Res = *Res + 1;
        }
    } else {
        if (Fg_As(*R) != NULL) {
            _Px1 = Fg_As(*R);
            _Px2 = *Level - 1;
            Node_level(&_Px1, &_Px2, Res);
        }
        if (Fd_As(*R) != NULL) {
            _Px3 = Fd_As(*R);
            _Px4 = *Level - 1;
            Node_level(&_Px3, &_Px4, Res);
        }
    }

    free(X);
    free(Firstchar);
}

  /*============================================================================*/
  
 void Search_for_word(char *Word, Pointeur_As *Bst1, Pointeur_As *Bst2, Pointeur_As *Bst3, char *X, char *Y, char *Z)
{
    char *First = malloc(2 * sizeof(char));
    if (First == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    strcpy(First, Caract(Word, 1));

    bool Result;

    if ((strcmp(First, X) == 0) || (strcmp(First, Y) == 0) || (strcmp(First, Z) == 0))
    {
        Result = Search_in_bst1(Bst1, Word, &X, &Y, &Z);
        printf("Searching in BST1: ");
    }
    else if ((strcmp(First, X) > 0) && (strcmp(First, Y) > 0) && (strcmp(First, Z) > 0))
    {
        Result = Search_in_bst2(Bst2, &Word);
        printf("Searching in BST2: ");
    }
    else
    {
        Result = Search_in_bst3(Bst3, &Word, &X, &Y, &Z);
        printf("Searching in BST3: ");
    }

    if (Result)
        printf("Word found\n");
    else
        printf("Word not found\n");

    free(First);
}

  /*============================================================================*/
  bool Search_in_bst2(Pointeur_As *R, string255 *Word)
{
    Pointeur_As current = *R;  
    bool Trouv = False;

    while ((current != NULL) && (!Trouv))
    {
        int cmp = strcmp(Info_As(current), *Word);
        if (cmp == 0)
        {
            Trouv = True;
        }
        else if (cmp < 0)
        {
            current = Fd_As(current);
        }
        else
        {
            current = Fg_As(current);
        }
    }

    return Trouv;
}


  /*============================================================================*/
bool Search_in_bst1(Pointeur_As *R, string255 Word, string2 *X, string2 *Y, string2 *Z)
{
    Pointeur_As current = *R; 
    bool Trouv = false;
    bool Continuesearch = true;
    string2 Firstchar = malloc(2 * sizeof(char));

    while ((current != NULL) && (!Trouv) && (Continuesearch))
    {
        strcpy(Firstchar, Caract(Info_As(current), 1));

        if ((strcmp(Firstchar, *X) != 0) && (strcmp(Firstchar, *Y) != 0) && (strcmp(Firstchar, *Z) != 0))
        {
            Continuesearch = false;
        }
        else
        {
            int cmp = strcmp(Info_As(current), Word);

            if (cmp == 0)
            {
                Trouv = true;
            }
            else if (cmp < 0)
            {
                current = Fd_As(current);
            }
            else
            {
                current = Fg_As(current);
            }
        }
    }

    free(Firstchar);
    return Trouv;
}


  /*============================================================================*/
 bool Search_in_bst3(Pointeur_As *R, string255 *Word, string2 *X, string2 *Y, string2 *Z)
{
    Pointeur_As node = *R; 
    bool Trouv = false;
    bool Continuesearch = true;
    string2 Firstchar = malloc(2 * sizeof(char));

    while ((node != NULL) && (!Trouv) && (Continuesearch))
    {
        strcpy(Firstchar, Caract(Info_As(node), 1));

        
        if ((strcmp(Firstchar, *X) == 0) || (strcmp(Firstchar, *Y) == 0) || (strcmp(Firstchar, *Z) == 0))
        {
            Continuesearch = false;
        }
        else
        {
            int cmp = strcmp(Info_As(node), *Word);

            if (cmp == 0)
            {
                Trouv = true;
            }
            else if (cmp < 0)
            {
                node = Fd_As(node);
            }
            else
            {
                node = Fg_As(node);
            }
        }
    }

    free(Firstchar);
    return Trouv;
}

  /*============================================================================*/
  void Search_in_range(Pointeur_As *Bst1, Pointeur_As *Bst2, Pointeur_As *Bst3,
                     string2 *X, string2 *Y, string2 *Z,
                     string255 *Word1, string255 *Word2)
{
    /** Variables locales **/
    Pointeur_As P = NULL;
    Pointeur_As Selectedbst = NULL;
    string2 Firstchar1 = malloc(2 * sizeof(char));

    strcpy(Firstchar1, Caract(*Word1, 1));

    printf("Searching range: [%s - %s]\n", *Word1, *Word2);

    if ((strcmp(Firstchar1, *X) == 0) || (strcmp(Firstchar1, *Y) == 0) || (strcmp(Firstchar1, *Z) == 0))
    {
        Selectedbst = *Bst1;
        printf("Selected BST1\n");
    }
    else if ((strcmp(Firstchar1, *X) > 0) && (strcmp(Firstchar1, *Y) > 0) && (strcmp(Firstchar1, *Z) > 0))
    {
        Selectedbst = *Bst2;
        printf("Selected BST2\n");
    }
    else
    {
        Selectedbst = *Bst3;
        printf("Selected BST3\n");
    }

    if (Selectedbst == NULL)
    {
        printf("ERROR: Selected BST is empty!\n");
        free(Firstchar1);
        return;
    }

    P = Find_start_by_word(&Selectedbst, Word1);
    //;;;
    if (P == NULL)
    {
        printf("No words found >= %s in selected BST\n", *Word1);
    }
    else
    {
        printf("Starting from: %s\n", Info_As(P));
        printf("Words in range:\n");
        while ((P != NULL) && (strcmp(Info_As(P), *Word2) <= 0))
        {
            printf("  %s\n", Info_As(P));
            P = Next_inorder(&P);
        }
    }

    free(Firstchar1);
}

  /*============================================================================*/
  Pointeur_As Find_start_by_word(Pointeur_As *Bst, string255 *S_word)
{
   
    Pointeur_As Q = *Bst;
    Pointeur_As Result = NULL;

   
    if (Q == NULL) {
        return NULL; 
    }

    while (Q != NULL) {
        if (strcmp(Info_As(Q), *S_word) >= 0) {
            
            Result = Q;
            Q = Fg_As(Q); 
        } else {
           
            Q = Fd_As(Q);
        }
    }

    return Result; 
}

  /*============================================================================*/
 Pointeur_As Next_inorder(Pointeur_As *P)
{
    
    Pointeur_As Q = *P;
    Pointeur_As Parent = NULL;
    bool Continue;

    
   
    if (Fd_As(Q) != NULL) {
        Q = Fd_As(Q);
        while (Fg_As(Q) != NULL) {
            Q = Fg_As(Q);
        }
        return Q;
    }
    
    else {
        Continue = true;
        Parent = Pere_As(Q);
        while (Parent != NULL && Continue) {
            if (Q == Fg_As(Parent)) {
                Continue = false;
            } else {
                Q = Parent;
                Parent = Pere_As(Parent);
            }
        }
        return Parent;
    }
}

  /*----------------------------------------------------------*/
  void Menu_option2()
{
    int Choice2;

    printf("===== CREATION OF THE TREES =====\n");
    printf("1. CREATE BST0\n");
    printf("2. CREATE BST1\n");
    printf("3. CREATE BST2\n");
    printf("4. CREATE BST3\n");
    printf("5. CREATE ALL THE TREES\n");
    printf("ENTER YOUR CHOICE: ");
    scanf("%d", &Choice2);

    switch (Choice2)
    {
        case 1:
            Create_bst0(F, &Bst0);
            break;
        case 2:
            Create_bst1(F, &Bst1);
            break;
        case 3:
            Create_bst2(F,&Bst2);
            break;
        case 4:
            Create_bst3(F, &Bst3);
            break;
        case 5:
            Create_all_trees();
            break;
        default:
            printf("INVALID CHOICE\n");
            break;
    }
}

  /*----------------------------------------------------------*/
  void Create_all_trees()
    {

      /** Corps du module **/
     Create_bst0 (  F , & Bst0 ) ;
     Create_bst1 ( F, & Bst1 ) ;
     Create_bst2 (F, & Bst2 ) ;
     Create_bst3 (  F , & Bst3 ) ;
    //;;
    }

/*----------------------------------------------------------*/
    void Menu_option1()
{
    /** Corps du module **/
    printf("===== the file is generated succesffuly =====\n");
    Generate_and_readfile(&F);
}

  /*----------------------------------------------------------*/
  void Menu_option3()
{
    int Choice2;

    printf("CHOOSE THE TREE YOU WANT TO MAKE SURE IT'S WELL STRUCTURED:\n");
    printf("1. BST1\n");
    printf("2. BST2\n");
    printf("3. BST3\n");
    printf("ENTER YOUR CHOICE: ");
    scanf("%d", &Choice2);

    switch (Choice2)
    {
        case 1:
            Check_tree_structure(&Bst1);
            break;
        case 2:
            Check_tree_structure(&Bst2);
            break;
        case 3:
            Check_tree_structure(&Bst3);
            break;
        default:
            printf("INVALID CHOICE!\n");
            break;
    }
}

  /*----------------------------------------------------------*/
 void Check_tree_structure(Pointeur_As *Bst)
{
    int Level;
    int Res1;
    int D;
    int Res;

    printf("THE INORDER TRAVERSAL OF THE TREE:\n");
    Inorder(Bst);

    printf("COUNTING THE NUMBER OF WORDS STARTING WITH X,Y,Z:\n");
    Res1 = Countwords(Bst);
    printf("%d\n", Res1);

    printf("COUNTING THE DEPTH OF THE TREE:\n");
    D = Calc_depth(Bst);
    printf("%d\n", D);

    printf("COUNTING THE NUMBER OF WORDS STARTING WITH X,Y,Z ON EACH LEVEL:\n");
    for (Level = 0; Level <= D; ++Level)
    {
        Res = 0;
        Node_level(Bst, &Level, &Res);
        printf("LEVEL %d: %d NODES STARTING WITH X,Y,Z\n", Level, Res);
    }
}

  /*----------------------------------------------------------*/
 void Menu_option4()
{
    int Choice2;

    printf("===== THE SEARCH PART =====\n");
    printf("1. SINGLE WORD SEARCH\n");
    printf("2. RANGE SEARCH\n");
    printf("ENTER YOUR CHOICE: ");
    scanf("%d", &Choice2);

    switch (Choice2)
    {
        case 1:
            Single_word_search();
            break;
        case 2:
            Range_search();
            break;
        default:
            printf("INVALID CHOICE!\n");
            break;
    }
}

  /*----------------------------------------------------------*/
  void Single_word_search()
{
    char *Klma;

    Klma = malloc(255 * sizeof(char));
    if (Klma == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("ENTER THE WORD YOU WANT TO SEARCH: ");
    scanf(" %[^\n]", Klma);

    Search_for_word(Klma, &Bst1, &Bst2, &Bst3, X, Y, Z);

    free(Klma);
}

  /*----------------------------------------------------------*/
  void Range_search()
    {
      /** Variables locales **/
      string255 Klma1;
      string255 Klma2;
      bool Greater;

      /** Corps du module **/
     Klma1 = malloc(255 * sizeof(char));
     Klma2 = malloc(255 * sizeof(char));
     Greater  =  False ;
     while( Greater == False) {
       printf ( " %s", "ENTER THE FIRST WORD : " ) ;
       scanf ( " %[^\n]", Klma1 ) ;
       printf ( " %s", "ENTER THE SECOND WORD : " ) ;
       scanf ( " %[^\n]", Klma2 ) ;
       if( (strcmp( Klma2, Klma1) > 0  )) {
         Greater  =  True ;
         }
       else
         {
         printf ( " %s", "THE SECOND WORD MUST BE GREATER THAN THE FIRST ONE" ) ;
        
       } ;
      
 } ;
     Search_in_range ( & Bst1 , & Bst2 , & Bst3 , & X , & Y , & Z , & Klma1 , & Klma2 ) ;
    
    }
    void clearscr(){
        system("cls");

    }
    //====================================================================================
    void Generate_random_words_file(FILE **F2, int R)
{
    char *S = malloc(256 * sizeof(char));
    char * _Sx = malloc(256 * sizeof(char));
    int I, J;

    if (S == NULL || _Sx == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    Ouvrir_s(F2, "F2.z", "N");  

    for (I = 1; I <= R; ++I)
    {
        J = Aleanombre(10); 
        if (J == 0)
        {
            strcpy(_Sx, "Y");
            strcpy(S, _Sx);
            strcat(S, Aleachaine(Aleanombre(5) + 3));  
        }
        else if (J == 1)
        {
            strcpy(_Sx, "Z");
            strcpy(S, _Sx);
            strcat(S, Aleachaine(Aleanombre(5) + 3));
        }
        else if (J == 2)
        {
            strcpy(_Sx, "a");
            strcpy(S, _Sx);
            strcat(S, Aleachaine(Aleanombre(5) + 3));
        }
        else
        {
            strcpy(S, Aleachaine(Aleanombre(5) + 3));  
        }

        Ecrireseq_s(*F2, S);  
    }

    Fermer_s(*F2);  

    
   
    free(S);
    free(_Sx);
}
//===========================================================================
/*----------------------------------------------------------*/
int Search_with_path_count(Pointeur_As *R, string255 Word) {
    Pointeur_As node = *R;
    int path_length = 0;
    
    while (node != NULL) {
        path_length++;
        int cmp = strcmp(Info_As(node), Word);
        if (cmp == 0) {
            return path_length;
        } else if (cmp < 0) {
            node = Fd_As(node);
        } else {
            node = Fg_As(node);
        }
    }
    
    return path_length;
}
/*----------------------------------------------------------*/
int Search_in_triple_with_path_count(Pointeur_As *Bst1, Pointeur_As *Bst2, Pointeur_As *Bst3, 
                                     string255 Word, string2 X, string2 Y, string2 Z) {
    char *First = Caract(Word, 1);
    int path_length = 0;
    Pointeur_As node = NULL;

    if ((strcmp(First, X) == 0) || (strcmp(First, Y) == 0) || (strcmp(First, Z) == 0)) {
        node = *Bst1;
        while (node != NULL) {
            char *nodeChar = Caract(Info_As(node), 1);
            if ((strcmp(nodeChar, X) != 0) &&
                (strcmp(nodeChar, Y) != 0) &&
                (strcmp(nodeChar, Z) != 0)) {
                free(nodeChar);
                break;
            }
            free(nodeChar);

            path_length++;
            int cmp = strcmp(Info_As(node), Word);
            if (cmp == 0) break;
            else if (cmp < 0) node = Fd_As(node);
            else node = Fg_As(node);
        }
    }
    else if ((strcmp(First, X) > 0) && (strcmp(First, Y) > 0) && (strcmp(First, Z) > 0)) {
        node = *Bst2;
        while (node != NULL) {
            path_length++;
            int cmp = strcmp(Info_As(node), Word);
            if (cmp == 0) break;
            else if (cmp < 0) node = Fd_As(node);
            else node = Fg_As(node);
        }
    }
    else {
        node = *Bst3;
        while (node != NULL) {
            char *nodeChar = Caract(Info_As(node), 1);
            if ((strcmp(nodeChar, X) == 0) ||
                (strcmp(nodeChar, Y) == 0) ||
                (strcmp(nodeChar, Z) == 0)) {
                free(nodeChar);
                break;
            }
            free(nodeChar);

            path_length++;
            int cmp = strcmp(Info_As(node), Word);
            if (cmp == 0) break;
            else if (cmp < 0) node = Fd_As(node);
            else node = Fg_As(node);
        }
    }

    free(First);
    return path_length;
}
/*----------------------------------------------------------*/
void Perform_simulations() {
    FILE *F2 = NULL;
    int M = 10;
    int N = 10000;
    int k, l;
    
    int sim_total_bst0_e = 0;
    int sim_total_bst0_ie = 0;
    int sim_total_bst123_e = 0;
    int sim_total_bst123_ie = 0;
    
    printf("\n===== PERFORMING SIMULATIONS =====\n");
    
    for (k = 1; k <= M; k++) {
        printf("\n=== Simulation %d ===\n", k);
        
        int total_path_bst0_e = 0;
        int total_path_bst0_ie = 0;
        int total_path_bst123_e = 0;
        int total_path_bst123_ie = 0;
        Typestruct1_s word;
        
        Generate_and_readfile(&F);
        
        Create_all_trees();
        
        Generate_random_words_file(&F2, N);
        
        Ouvrir_s(&F, "F.z", "A");
        while (!Finfich_s(F)) {
            Lireseq_s(F, word);
            
            int path_bst0 = Search_with_path_count(&Bst0, word);
            total_path_bst0_e += path_bst0;
            
            int path_bst123 = Search_in_triple_with_path_count(&Bst1, &Bst2, &Bst3, word, X, Y, Z);
            total_path_bst123_e += path_bst123;
        }
        Fermer_s(F);
        
        Ouvrir_s(&F2, "F2.z", "A");
        while (!Finfich_s(F2)) {
            Lireseq_s(F2, word);
            
            int path_bst0 = Search_with_path_count(&Bst0, word);
            total_path_bst0_ie += path_bst0;
            
            int path_bst123 = Search_in_triple_with_path_count(&Bst1, &Bst2, &Bst3, word, X, Y, Z);
            total_path_bst123_ie += path_bst123;
        }
        Fermer_s(F2);
        
        sim_total_bst0_e += total_path_bst0_e;
        sim_total_bst0_ie += total_path_bst0_ie;
        sim_total_bst123_e += total_path_bst123_e;
        sim_total_bst123_ie += total_path_bst123_ie;
        
        printf("BST0 - Existing words total path length: %d\n", total_path_bst0_e);
        printf("BST0 - Non-existing words total path length: %d\n", total_path_bst0_ie);
        printf("BST0 - All words total path length: %d\n", total_path_bst0_e + total_path_bst0_ie);
        
        printf("BST1/BST2/BST3 - Existing words total path length: %d\n", total_path_bst123_e);
        printf("BST1/BST2/BST3 - Non-existing words total path length: %d\n", total_path_bst123_ie);
        printf("BST1/BST2/BST3 - All words total path length: %d\n", total_path_bst123_e + total_path_bst123_ie);
        
    }
    
    printf("\n===== AVERAGE RESULTS ACROSS %d SIMULATIONS =====\n", M);
    printf("BST0 - Average path length for existing words: %.2f\n", (float)sim_total_bst0_e / M);
    printf("BST0 - Average path length for non-existing words: %.2f\n", (float)sim_total_bst0_ie / M);
    printf("BST0 - Average path length for all words: %.2f\n", (float)(sim_total_bst0_e + sim_total_bst0_ie) / M);
    
    printf("BST1/BST2/BST3 - Average path length for existing words: %.2f\n", (float)sim_total_bst123_e / M);
    printf("BST1/BST2/BST3 - Average path length for non-existing words: %.2f\n", (float)sim_total_bst123_ie / M);
    printf("BST1/BST2/BST3 - Average path length for all words: %.2f\n", (float)(sim_total_bst123_e + sim_total_bst123_ie) / M);
}

/*----------------------------------------------------------*/
int Count_nodes_in_range(Pointeur_As *R, string255 word1, string255 word2) {
    int count = 0;
    Pointeur_As current = Find_start_by_word(R, &word1);
    
    while (current != NULL && strcmp(Info_As(current), word2) <= 0) {
        count++;
        current = Next_inorder(&current);
    }
    
    return count;
}

/*----------------------------------------------------------*/
int Count_nodes_in_triple_range(Pointeur_As *Bst1, Pointeur_As *Bst2, Pointeur_As *Bst3, 
                               string255 word1, string255 word2, string2 X, string2 Y, string2 Z) {
    char *First = Caract(word1, 1);
    int count = 0;
    Pointeur_As Selectedbst = NULL;

    if ((strcmp(First, X) == 0) || (strcmp(First, Y) == 0) || (strcmp(First, Z) == 0)) {
        Selectedbst = *Bst1;
    } else if ((strcmp(First, X) > 0) && (strcmp(First, Y) > 0) && (strcmp(First, Z) > 0)) {
        Selectedbst = *Bst2;
    } else {
        Selectedbst = *Bst3;
    }

    Pointeur_As node = Find_start_by_word(&Selectedbst, &word1);

    while (node != NULL && strcmp(Info_As(node), word2) <= 0) {
        char *firstChar = Caract(Info_As(node), 1);

        if (Selectedbst == *Bst1 &&(strcmp(firstChar, X) != 0 && strcmp(firstChar, Y) != 0 && strcmp(firstChar, Z) != 0)) {
            free(firstChar);
            break;
        }

        if ((Selectedbst == *Bst3) && (strcmp(firstChar, X) == 0 || strcmp(firstChar, Y) == 0 || strcmp(firstChar, Z) == 0)) {
            free(firstChar);
            break;
        }

        count++;
        free(firstChar);
        node = Next_inorder(&node);
    }

    free(First);
    return count;
}
//====================================================================================================
void Perform_Range_simulations() {
    FILE *F = NULL;
    FILE *F2 = NULL;
    int M = 10;
    int N = 10000;
    int k, i;

    int sim_total_bst0 = 0;
    int sim_total_bst123 = 0;
    int sim_results_bst0[10];
    int sim_results_bst123[10];

    printf("\n===== PERFORMING RANGE SEARCH SIMULATIONS =====\n");

    for (k = 1; k <= M; k++) {
        printf("\n=== Please wait... Running Range Search Simulation %d ===\n", k);

        int total_nodes_bst0 = 0;
        int total_nodes_bst123 = 0;
        Typestruct1_s word1 = malloc(255 * sizeof(char));
        Typestruct1_s word2 = malloc(255 * sizeof(char));
        Typestruct1_s temp = malloc(255 * sizeof(char));

        

        // Initialize X, Y, Z
        X = malloc(2);
        Y = malloc(2);
        Z = malloc(2);
        strcpy(X, "Y");
        strcpy(Y, "Z");
        strcpy(Z, "a");

        Generate_and_readfile(&F); 
        Create_bst0(F, &Bst0);

        Generate_random_words_file(&F2, N); 

        Create_bst1(F, &Bst1);
        Create_bst2(F, &Bst2);
        Create_bst3(F, &Bst3);

        Ouvrir_s(&F2, "F2.z", "A");
        for (i = 1; i <= N / 2; i++) {
            Lireseq_s(F2, word1);
            Lireseq_s(F2, word2);

            if (strcmp(word1, word2) > 0) {
                strcpy(temp, word1);
                strcpy(word1, word2);
                strcpy(word2, temp);
            }

            total_nodes_bst0 += Count_nodes_in_range(&Bst0, word1, word2);
            total_nodes_bst123 += Count_nodes_in_triple_range(&Bst1, &Bst2, &Bst3, word1, word2, X, Y, Z);
        }
        Fermer_s(F2);

        sim_total_bst0 += total_nodes_bst0;
        sim_total_bst123 += total_nodes_bst123;

        sim_results_bst0[k - 1] = total_nodes_bst0;
        sim_results_bst123[k - 1] = total_nodes_bst123;

        printf("BST0 - Total nodes visited: %d\n", total_nodes_bst0);
        printf("BST1/BST2/BST3 - Total nodes visited: %d\n", total_nodes_bst123);
        free(word1);
        free(word2);
        free(temp);
        free(X);
        free(Y);
        free(Z);

        Bst0 = NULL;
        Bst1 = NULL;
        Bst2 = NULL;
        Bst3 = NULL;
    }

    printf("\n===== RANGE SEARCH RESULTS =====\n");
    printf("| Simulation | BST0 | (BST1, BST2, BST3) |\n");
    printf("|------------|------|--------------------|\n");
    for (k = 0; k < M; k++) {
        printf("| S%d         | %d   | %d                 |\n", k + 1,
               sim_results_bst0[k], sim_results_bst123[k]);
    }

    printf("\n===== AVERAGE RESULTS =====\n");
    printf("BST0 - Average nodes visited per simulation: %.2f\n", (float)sim_total_bst0 / M);
    printf("BST1/BST2/BST3 - Average nodes visited per simulation: %.2f\n", (float)sim_total_bst123 / M);
}
  /*----------------------------------------------------------*/
  void Display_welcome() {
    clearscr();

    printf("\n+-----------------------------------------------------------+");
    printf("\n|                                                           |");
    printf("\n|                      WELCOME TO TPZ                      |");
    printf("\n|                                                           |");
    printf("\n+-----------------------------------------------------------+");

    printf("\n|                                                           |");
    printf("\n|                         *** TPZ ***                      |");
    printf("\n|                                                           |");
    printf("\n+-----------------------------------------------------------+");

    printf("\n|                                                           |");
    printf("\n|  NOURI OUASSIM  1CP G15      ***     MEHDI LATLI 1CP G15  |");
    printf("\n|                                                           |");
    printf("\n+-----------------------------------------------------------+\n\n");
}

  /*----------------------------------------------------------*/
  void Display_main_menu() {
    printf("\n+===========================================================+");
    printf("\n|                      === MAIN MENU ===                    |");
    printf("\n+-----------------------------------------------------------+");
    printf("\n|  1. Generate a file containing 10000 random words           |");
    printf("\n|  2. Create BSTs from the file                             |");
    printf("\n|  3. Check if the trees are well constructed               |");
    printf("\n|  4. Single and range search in the trees                  |");
    printf("\n|  5. START SIMULATION FOR SINGLE SEARCH                    |");
    printf("\n|  6. START SIMULATION FOR RANGE SEARCH                     |");
    printf("\n|  7. Exit                                                  |");
    printf("\n+-----------------------------------------------------------+");
    printf("\n|  Enter your choice:                                       |");
    printf("\n+===========================================================+\n> ");
}
//=============================================================================================
int main(int argc, char *argv[]) {
    srand(time(NULL));

    S = malloc(255 * sizeof(char));
    X = malloc(2 * sizeof(char));
    Y = malloc(2 * sizeof(char));
    Z = malloc(2 * sizeof(char));

    strcpy(X, "Y");
    strcpy(Y, "Z");
    strcpy(Z, "a");

    Bst0 = NULL;
    Bst1 = NULL;
    Bst2 = NULL;
    Bst3 = NULL;

    Here = True;

    Display_welcome();

    while (Here) {
        Display_main_menu();
        scanf("%d", &Choice);

        switch (Choice) {
            case 1:
                Menu_option1();
                break;
            case 2:
                Menu_option2();
                break;
            case 3:
                Menu_option3();
                break;
            case 4:
                Menu_option4();
                break;
            
            case 5:
               Perform_simulations();
               break; 
               case 6:
                Perform_Range_simulations();
                break;
            case 7:
            
                printf("\nExiting the program...\n");
                Here = False;
                break;
            default:
                printf("\nInvalid choice. Please try again.\n");
                break;
        }
    }
    system("PAUSE");
    return 0;
}
