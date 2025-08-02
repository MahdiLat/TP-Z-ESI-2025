SOIT

/* VARIABLES DECLARATION */
F UN FICHIER DE CHAINES BUFFER S;
BST0, BST1, BST2, BST3 DES ARB DE CHAINES;
I : ENTIER;
X, Y, Z DES CAR;
D UN ENTIER;
LEVEL UN ENTIER;
RES UN ENTIER;
here UN BOOLEEN;
Choice UN ENTIER;

/* Actions and Fucntions declarations */
/* ================================== */
generate_and_readfile une ACTION;

/* Rotations */
rotation_gauche une ACTION;
rotation_droite une ACTION;
rotation_to_root une ACTION;
rotation_to_middle une ACTION;

/* Insertions from teh file */
insertion_BST0 une ACTION;
insertion_BST1 UNE ACTION;
insertion_BST2 UNE ACTION;
insertion_BST3 UNE ACTION;

/* creating ALL THE BSTS */
create_BST0 une ACTION;
create_BST1 UNE ACTION;
create_BST2 UNE ACTION;
create_BST3 UNE ACTION;
build_BST1_From_BST0 UNE ACTION;


/* Search functions and actions */
search_in_BST1 UNE FONCTION (BOOLEEN);
search_in_BST2 UNE FONCTION (BOOLEEN);
search_in_BST3 UNE FONCTION (BOOLEEN);
search_for_word UNE ACTION;
search_in_range UNE ACTION;

/* Helping functions and actions */
calc_depth UNE FONCTION (ENTIER);
inorder une ACTION;
countwords UNE FONCTION (ENTIER);
node_level UNE ACTION;
next_inorder UNE FONCTION (ARB DE CHAINE);
find_start_by_word UNE FONCTION (ARB DE CHAINE);


/* Menu actions and functions */
menu_option1 UNE ACTION;
menu_option2 UNE ACTION;
menu_option3 UNE ACTION;
menu_option4 UNE ACTION;
create_all_trees UNE ACTION;
check_tree_structure UNE ACTION;
single_word_search UNE ACTION;
range_search UNE ACTION;
display_welcome UNE ACTION;
display_main_menu UNE ACTION;


/*----------------------------------------------------------*/
DEBUT
    /* Initialize variables */
    X := 'Y';
    Y := 'Z';
    Z := 'a';
    BST0 := NIL;
    BST1 := NIL;
    BST2 := NIL;
    BST3 := NIL;
    here := VRAI;

    /* DISPLAYING THE MAIN MENU */
    APPEL display_welcome;


    TANTQUE here
        APPEL display_main_menu;
        LIRE(Choice);

        SI Choice = 1
            APPEL menu_option1;
        SINON SI Choice = 2
            APPEL menu_option2;
        SINON SI Choice = 3
            APPEL menu_option3;
        SINON SI Choice = 4
            APPEL menu_option4;
        SINON SI Choice = 5
            ECRIRE('THANK YOU !');
            here := FAUX;
        SINON
            ECRIRE('INVALID CHOICE');
        FSI;
        FSI;
        FSI;
        FSI;
        FSI;

    FINTANTQUE;
FIN
/*----------------------------------------------------------*/


ACTION  generate_and_readfile(F)
soit
   F UN FICHIER DE CHAINES BUFFER S ;
    I,J  DES ENTIERS ;
  debut
    OUVRIR ( F , 'F.z' , 'N' ) ;

    POUR I := 1 , 100
    J := AleaNombre(7);

    si J = 0
       S := 'Y' + ALEACHAINE(AleaNombre(5) + 3) ;
       fsi;

    si J = 1
       S := 'Z' + ALEACHAINE(AleaNombre(5) + 3) ;
       fsi;

    si J = 2
       S := 'a' + ALEACHAINE(AleaNombre(5) + 3)  ;
    sinon

       S := ALEACHAINE(AleaNombre(5) + 3)   ;
       fsi;

    ECRIRESEQ ( F , S )
    FPOUR ;

    FERMER ( F ) ;
    OUVRIR ( F , 'F.z' , 'A' ) ;

    I := 0 ;
    TQ NON FINFICH ( F )
       LIRESEQ ( F , S ) ;
       ECRIRE ( S ) ;
       I := I + 1
       FTQ ;

    FERMER ( F ) ;

fin


/*----------------------------------------------------------*/
 ACTION insertion_BST0(BST, Word)
SOIT
  BST, P, Q, PRT DES ARB DE CHAINES;
  Word UNE CHAINE;
  FirstChar UNE CAR;
  empty_bst UN BOOLEEN;
debut


  empty_bst := FAUX;
  FirstChar := caract(Word, 1);
  CREERNOEUD(P);
  AFF_INFO(P,Word);
  AFF_FG(P, NIL);
  AFF_FD(P, NIL);
  AFF_PERE(P, NIL);


  /* If tree is empty */
  SI BST = NIL
    BST := P;
    empty_bst := VRAI;
  FSI;

  SI NON empty_bst
    Q := BST;
    PRT := NIL;
    TANTQUE Q <> NIL
      PRT := Q;
      SI Word < INFO(Q)
        Q := FG(Q);
      SINON
        Q := FD(Q);
      FSI;
    FINTANTQUE;

    /* Connect node to its parent */
    AFF_PERE(P, PRT);
    SI Word < INFO(PRT)
      AFF_FG(PRT, P);
    SINON
      AFF_FD(PRT, P);
    FSI;
  FSI;
fin


/*----------------------------------------------------------*/
 ACTION create_BST0(F, BST1)
SOIT
  F UN FICHIER DE CHAINES BUFFER S;
  BST1 DES ARB DE CHAINE;

debut
  OUVRIR(F, 'F.z', 'A');


  TQ NON FINFICH(F)
    LIRESEQ(F, S);
    APPEL insertion_BST0(BST1, S);
  FTQ;

  FERMER(F);
fin


/*----------------------------------------------------------*/
 ACTION inorder(R)
SOIT
  R DES ARB DE CHAINES;
debut
  SI R <> NIL


    APPEL inorder(FG(R));
    ECRIRE(INFO(R));
    APPEL inorder(FD(R));

  FSI;
fin


/*----------------------------------------------------------*/
ACTION rotation_gauche(A, N)
SOIT
  A, N, P, B DES ARB DE CHAINES;
debut
  P := PERE(N);
  B := FD(N);


  /* Update parent pointers */
  SI P = NIL /* N is root */
    A := B;
    AFF_PERE(B, NIL);

  SINON
    SI N = FG(P)
      AFF_FG(P, B);

    SINON
      AFF_FD(P, B);
    FSI;

    AFF_PERE(B, P);
  FSI;

  /* Perform rotation */
  AFF_FD(N, FG(B));
  SI FG(B) <> NIL
    AFF_PERE(FG(B), N);
  FSI;

  AFF_FG(B, N);
  AFF_PERE(N, B);
fin


/*----------------------------------------------------------*/
ACTION rotation_droite(A, N)
SOIT
  A, N, P, B DES ARB DE CHAINES;
debut
  P := PERE(N);
  B := FG(N);


  /* Update parent pointers */
  SI P = NIL /* N is root */
    A := B;
    AFF_PERE(B, NIL);

  SINON
    SI N = FG(P)
      AFF_FG(P, B);

    SINON
      AFF_FD(P, B);
    FSI;

    AFF_PERE(B, P);
  FSI;

  /* Perform rotation */
  AFF_FG(N, FD(B));
  SI FD(B) <> NIL
    AFF_PERE(FD(B), N);

  FSI;
  AFF_FD(B, N);
  AFF_PERE(N, B);
fin


/*----------------------------------------------------------*/
ACTION rotation_to_root(A, N)
SOIT
  A, N, P DES ARB DE CHAINES;
debut


  TANTQUE PERE(N) <> NIL
    P := PERE(N);
    SI N = FG(P)
      APPEL rotation_droite(A, P);
    SINON
      APPEL rotation_gauche(A, P);
    FSI;
  FINTANTQUE;

  A := N; /* Ensure A points to the new root */
fin


/*----------------------------------------------------------*/
ACTION insertion_BST1(A, Word, X, Y, Z)
SOIT
  A, P, Q, PRT DES ARB DE CHAINES;
  Word UNE CHAINE;
  X, Y, Z, FirstChar DES CAR;
  empty_bst UN BOOLEEN;
debut


  empty_bst := FAUX;
  FirstChar := caract(Word, 1);
  CREERNOEUD(P);
  AFF_INFO(P, Word);
  AFF_FG(P, NIL);
  AFF_FD(P, NIL);
  AFF_PERE(P, NIL);


  SI A = NIL
    A := P;
    empty_bst := VRAI;
  FSI;

  SI NON empty_bst
    Q := A;
    PRT := NIL;
    TANTQUE Q <> NIL
      PRT := Q;
      SI Word < INFO(Q)
        Q := FG(Q);
      SINON
        Q := FD(Q);
      FSI;
    FINTANTQUE;


    AFF_PERE(P, PRT);
    SI Word < INFO(PRT)
      AFF_FG(PRT, P);
    SINON
      AFF_FD(PRT, P);
    FSI;


    SI (FirstChar = X) OU (FirstChar = Y) OU (FirstChar = Z)
      APPEL rotation_to_root(A, P);
    FSI;
  FSI;
fin


/*----------------------------------------------------------*/
ACTION create_BST1(BST0, BST1, X, Y, Z)
SOIT
  BST0, BST1 DES ARB DE CHAINES;
  X, Y, Z DES CAR;
  Word UNE CHAINE;
debut



  BST1 := NIL;


  APPEL build_BST1_From_BST0(BST0, BST1, X, Y, Z);
fin
/*----------------------------------------------------------*/
ACTION build_BST1_From_BST0(P, BST1, X, Y, Z)
SOIT
  P, BST1 DES ARB DE CHAINES;
  X, Y, Z DES CAR;
  Word UNE CHAINE;
debut


  SI P <> NIL

    Word := INFO(P);
    APPEL insertion_BST1(BST1, Word, X, Y, Z);
    APPEL build_BST1_From_BST0(FG(P), BST1, X, Y, Z);
    APPEL build_BST1_From_BST0(FD(P), BST1, X, Y, Z);

  FSI;
fin


/*----------------------------------------------------------*/
FONCTION calc_depth(BST2): ENTIER
SOIT
  BST2 DES ARB DE CHAINES;
  depth DES ENTIER;
debut


  SI BST2 = NIL
    calc_depth := -1;
  sinon

  depth := 1 + MAX(calc_depth(FG(BST2)), calc_depth(FD(BST2)));
  calc_depth := depth;

  fsi;

fin


/*----------------------------------------------------------*/
ACTION rotation_to_middle(BST2, N, depth_Rot)
SOIT
  BST2, N, P DES ARB DE CHAINES;
  depth_Rot, DEPTH2 DES ENTIER;
debut
   DEPTH2 := 0;
   P := N;
   tantque PERE(P) <> NIL
       P := PERE(P);
       DEPTH2 := DEPTH2 + 1;
   FINTANTQUE;


   BST2 := P;


   tantque (DEPTH2 > depth_Rot) et (PERE(N) <> NIL)
       P := PERE(N);
       Si N = FG(P)
          appel rotation_droite(BST2, P);
       sinon
          appel rotation_gauche(BST2, P);
       fsi;


       DEPTH2 := 0;
       P := N;
       tantque PERE(P) <> NIL
           P := PERE(P);
           DEPTH2 := DEPTH2 + 1;
       FINTANTQUE;
   FINTANTQUE;


   P := N;
   tantque PERE(P) <> NIL
       P := PERE(P);
   FINTANTQUE;
   BST2 := P;
fin


/*----------------------------------------------------------*/
ACTION insertion_BST2(BST2, Word, Length)
SOIT
  BST2, P, Q, PRT DES ARB DE CHAINES;
  Word UNE CHAINE;
  FirstChar UNE CAR;
  empty_bst UN BOOLEEN;
  Length, middle_depth, tree_depth DES ENTIER;

debut


  empty_bst := FAUX;
  FirstChar := caract(Word, 1);
  CREERNOEUD(P);
  AFF_INFO(P, Word);
  AFF_FG(P, NIL);
  AFF_FD(P, NIL);
  AFF_PERE(P, NIL);


  SI BST2 = NIL
    BST2 := P;
    empty_bst := VRAI;
  FSI;


  SI NON empty_bst
    Q := BST2;
    PRT := NIL;
    TANTQUE Q <> NIL
      PRT := Q;
      SI Word < INFO(Q)
        Q := FG(Q);
      SINON
        Q := FD(Q);
      FSI;
    FINTANTQUE;


    AFF_PERE(P, PRT);
    SI Word < INFO(PRT)
      AFF_FG(PRT, P);
    SINON
      AFF_FD(PRT, P);
    FSI;
  FSI;


  SI (FirstChar = 'Y') OU (FirstChar = 'Z') OU (FirstChar = 'a')


    tree_depth := calc_depth(BST2);


    middle_depth := tree_depth / 2;


    SI middle_depth < 1
      middle_depth := 1;
    FSI;


    APPEL rotation_to_middle(BST2, P, middle_depth);

  FSI;
fin


/*----------------------------------------------------------*/
ACTION create_BST2(F, BST2)
SOIT
  F UN FICHIER DE CHAINES BUFFER S;
  BST2 DES ARB DE CHAINES;
  Length UN ENTIER;
debut


  OUVRIR(F, 'F.z', 'A');
  Length := 0;

  TQ NON FINFICH(F)
    LIRESEQ(F, S);
    APPEL insertion_BST2(BST2, S, Length);
    Length := Length + 1;
  FTQ;

  FERMER(F);
fin


/*----------------------------------------------------------*/
 ACTION insertion_BST3(BST3, Word)
SOIT
  BST3, P, Q, PRT DES ARB DE CHAINES;
  Word UNE CHAINE;
  FirstChar UNE CAR;
  empty_bst UN BOOLEEN;

debut
  empty_bst := FAUX;
  FirstChar := caract(Word, 1);
  CREERNOEUD(P);
  AFF_INFO(P,Word);
  AFF_FG(P, NIL);
  AFF_FD(P, NIL);
  AFF_PERE(P, NIL);

  /* If tree is empty */
  SI BST3 = NIL
    BST3 := P;
    empty_bst := VRAI;
  FSI;


  SI NON empty_bst
    Q := BST3;
    PRT := NIL;
    TANTQUE Q <> NIL
      PRT := Q;
      SI Word < INFO(Q)
        Q := FG(Q);
      SINON
        Q := FD(Q);
      FSI;
    FINTANTQUE;

    /* Connect node to its parent */
    AFF_PERE(P, PRT);
    SI Word < INFO(PRT)
      AFF_FG(PRT, P);
    SINON
      AFF_FD(PRT, P);
    FSI;




    SI (FirstChar <> 'Y') ET (FirstChar <> 'Z') ET (FirstChar <> 'a')
      APPEL rotation_to_root(BST3, P);

    FSI;
   FSI;

fin
/*----------------------------------------------------------*/
 ACTION create_BST3(F, BST3)
SOIT
  F UN FICHIER DE CHAINES BUFFER S;
  BST3 DES ARB DE CHAINE;

debut
  OUVRIR(F, 'F.z', 'A');
  TQ NON FINFICH(F)
    LIRESEQ(F, S);
    APPEL insertion_BST3(BST3, S);
  FTQ;
  FERMER(F);
fin


/*============================================================================*/

 /*============================================================================*/
 FONCTION countwords(R): ENTIER
SOIT
 R UN ARB DE CHAINES;
 Count, L_Count, R_Count DES ENTIERS;
 Word UNE CHAINE;
 FirstChar UNE CAR;
DEBUT


  Count := 0;
  SI R <> NIL
    Word := INFO(R);
    FirstChar := caract(Word, 1);
    SI (FirstChar = 'Z') OU (FirstChar = 'Y') OU (FirstChar = 'a')
      Count := 1;
    SINON
      Count := 0;
    FSI;


    L_Count := countwords(FG(R));
    R_Count := countwords(FD(R));
    Count := Count + L_Count + R_Count;
  FSI;
  countwords := Count;
FIN


/*============================================================================*/
ACTION node_level(R, level,res)
SOIENT
    R UN ARB DE CHAINES;
    level , res UN ENTIER;
    X, Y DES CHAINES;
    FirstChar UN CAR;
DEBUT

    SI R = NIL
       res := 0;
    FSI;

    SI level = 0
        X:= INFO(R);
        FirstChar := caract (X,1);


       SI (FirstChar = 'Y') OU (FirstChar = 'Z') OU (FirstChar = 'a')
          res := res + 1;

        fsi;

    FSI;



    SI FG(R) <> NIL
       Appel node_level(FG(R), level-1,res);
    FSI;

    SI FD(R) <> NIL
       Appel node_level(FD(R), level-1,res);
    FSI;


FIN


 /*============================================================================*/
/* This is for the single word search part */
ACTION search_for_word(Word, BST1, BST2, BST3, X, Y, Z)
SOIT
  Word UNE CHAINE;
  BST1, BST2, BST3 DES ARB DE CHAINES;
  X, Y, Z, first DES CAR;
  result UN BOOLEEN;
DEBUT
  first := caract(Word, 1);

  SI (first = X) OU (first = Y) OU (first = Z)
    /* Search in BST1 */
    result := search_in_BST1(BST1, Word, X, Y, Z);
    ECRIRE('Searching in BST1: ');
    SI result = VRAI
      ECRIRE('Word found');
    SINON
      ECRIRE('Word not found');
    FSI;
  SINON
    SI (first       > X) OU (first > Y) OU (first > Z)
      /* Search in BST2 */
      result := search_in_BST2(BST2, Word);
      ECRIRE('Searching in BST2: ');
      SI result = VRAI
        ECRIRE('Word found');
      SINON
        ECRIRE('Word not found');
      FSI;
    SINON
      /* Search in BST3 */
      result := search_in_BST3(BST3, Word, X, Y, Z);
      ECRIRE('Searching in BST3: ');
      SI result = VRAI
        ECRIRE('Word found');
      SINON
        ECRIRE('Word not found');
      FSI;
    FSI;
  FSI;
FIN
/*============================================================================*/
FONCTION search_in_BST2(R, WORD): BOOLEEN
SOIT
  R UN ARB DE CHAINES;
  WORD UNE CHAINE;
  TROUV UN BOOLEEN;
DEBUT
  TROUV := FAUX;
  TANTQUE (R <> NIL) ET (NON TROUV)
    SI (INFO(R) = WORD)
      TROUV := VRAI;
    SINON
      SI (INFO(R) < WORD)
        R := FD(R);
      SINON
        R := FG(R);
      FSI;
    FSI;
  FINTANTQUE;

  search_in_BST2 := TROUV;
FIN
/*============================================================================*/
FONCTION search_in_BST1(R, WORD, X, Y, Z): BOOLEEN
SOIT
  R UN ARB DE CHAINES;
  WORD UNE CHAINE;
  X, Y, Z, firstChar DES CAR;
  TROUV, continueSearch UN BOOLEEN;
DEBUT
  TROUV := FAUX;
  continueSearch := VRAI;

  TANTQUE (R <> NIL) ET (NON TROUV) ET (continueSearch = VRAI)
    firstChar := caract(INFO(R), 1);
SI (firstChar <> X) ET (firstChar <> Y) ET (firstChar <> Z)
continueSearch := FAUX;
    SINON
      SI (INFO(R) = WORD)
        TROUV := VRAI;
      SINON
        SI (INFO(R) < WORD)
          R := FD(R);
        SINON
          R := FG(R);
        FSI;
      FSI;
    FSI;
  FINTANTQUE;

  search_in_BST1 := TROUV;
FIN
/*============================================================================*/
FONCTION search_in_BST3(R, WORD, X, Y, Z): BOOLEEN
SOIT
  R UN ARB DE CHAINES;
  WORD UNE CHAINE;
  X, Y, Z, firstChar DES CAR;
  TROUV, continueSearch UN BOOLEEN;
DEBUT
  TROUV := FAUX;
  continueSearch := VRAI;

  TANTQUE (R <> NIL) ET (NON TROUV) ET (continueSearch = VRAI)
    firstChar := caract(INFO(R), 1);
SI (firstChar = X) OU (firstChar = Y) OU (firstChar = Z)
continueSearch := FAUX;
    SINON
      SI (INFO(R) = WORD)
        TROUV := VRAI;
      SINON
        SI (INFO(R) < WORD)
          R := FD(R);
        SINON
          R := FG(R);
        FSI;
      FSI;
    FSI;
  FINTANTQUE;

  search_in_BST3 := TROUV;
FIN

/*============================================================================*/
Action search_in_range(BST1, BST2, BST3, X, Y, Z, WORD1, WORD2)
soit
  BST1, BST2, BST3, p, selectedBST UN ARB DE CHAINE;
  X, Y, Z, firstChar1 DES CAR;
  WORD1, WORD2 DES CHAINE;
debut
   firstChar1 := caract(WORD1, 1);
   ECRIRE('Searching range: [', WORD1, ' - ', WORD2, ']');


   SI (firstChar1 = X) ou (firstChar1 = Y) ou (firstChar1 = Z)
      selectedBST := BST1;
      ECRIRE('Selected BST1');
   SINON
      SI (firstChar1 > X) ET (firstChar1 > Y) ET (firstChar1 > Z)
         selectedBST := BST2;
         ECRIRE('Selected BST2');
      SINON
         selectedBST := BST3;
         ECRIRE('Selected BST3');
      FSI;
   FSI;


   SI (selectedBST = nil)
      ECRIRE('ERROR: Selected BST is empty!');

   FSI;


   p := find_start_by_word(selectedBST, WORD1);

   SI (p = nil)
      ECRIRE('No words found >= ', WORD1, ' in selected BST');
   SINON
      ECRIRE('Starting from: ', INFO(p));
      ECRIRE('Words in range:');


      TANTQUE (p <> nil) ET (INFO(p) <= WORD2)
         ECRIRE('  ', INFO(p));
         p := next_inorder(p);
      FINTANTQUE;
   FSI;
fin

/*============================================================================*/
FONCTION find_start_by_word(bst, s_word): ARB DE CHAINE
soit
   bst,Q, result des arb de chaine;
   s_word une chaine;
debut
   Q := bst;
   result := nil;


   SI (Q = nil)
      find_start_by_word := nil;

   FSI;


   TANTQUE (Q <> nil)
      SI (INFO(Q) >= s_word)
         result := Q;
         Q := FG(Q);
      SINON
         Q := FD(Q);
      FSI;
   FINTANTQUE;

   find_start_by_word := result;
fin

/*============================================================================*/
FONCTION next_inorder(p): ARB DE CHAINE
soit
   p, q, parent des arb de chaine;
   continue un booleen;
debut
   q := p;


   SI (FD(q) <> nil)
      q := FD(q);
      TANTQUE (FG(q) <> nil)
         q := FG(q);
      FINTANTQUE;
      next_inorder := q;
   SINON

      continue := vrai;
      parent := PERE(q);
      TANTQUE (parent <> nil) ET (continue = vrai)
         SI q = FG(parent)
            continue := faux;
         SINON
            q := parent;
            parent := PERE(parent);
         FSI;
      FINTANTQUE;
      next_inorder := parent;
   FSI;
fin


ACTION menu_option1
DEBUT
    ECRIRE('===== generating..... =====');
    APPEL generate_and_readfile(F);
FIN

/*----------------------------------------------------------*/
ACTION menu_option2
SOIT
    choice2 UN ENTIER;
DEBUT
    ECRIRE('===== CREATION OF THE TREES  =====');
    ECRIRE('1. CREATE BST0');
    ECRIRE('2. CREATE BST1');
    ECRIRE('3. CREATE BST2');
    ECRIRE('4. CREATE BST3 ');
    ECRIRE('5. CREATE ALL THE TREES ');
    ECRIRE('ENTER YOUR CHOICE  : ');
    LIRE(choice2);

    SI choice2 = 1
        APPEL create_BST0(F,BST0);
    SINON SI choice2 = 2
        APPEL create_BST1(BST0, BST1, X, Y, Z);
    SINON SI choice2 = 3
        APPEL create_BST2(F,BST2);
    SINON SI choice2 = 4
        APPEL create_BST3(F,BST3);
    SINON SI choice2 = 5
        APPEL create_all_trees;
    SINON
        ECRIRE('INVALID CHOICE');
    FSI;
    FSI ;
    FSI;
    FSI  ;
    FSI ;
FIN

/*----------------------------------------------------------*/
ACTION create_all_trees
DEBUT
    APPEL create_BST0(F,BST0);
    APPEL create_BST1(BST0, BST1, X, Y, Z);
    APPEL create_BST2(F,BST2);
    APPEL create_BST3(F,BST3);
FIN

/*----------------------------------------------------------*/
ACTION menu_option3
SOIT
    Choice2 UN ENTIER;
DEBUT
    ECRIRE('CHOOSE THE TREE YOU WANT TO MAKE SURE ITS WELL STRUCTURED :');
    ECRIRE('1. BST1');
    ECRIRE('2. BST2');
    ECRIRE('3. BST3');
    LIRE(Choice2);

    SI Choice2 = 1
        APPEL check_tree_structure(BST1);
    SINON SI Choice2 = 2
        APPEL check_tree_structure(BST2);
    SINON SI Choice2 = 3
        APPEL check_tree_structure(BST3);
    SINON
        ECRIRE('INVALID CHOICE !');
    FSI;
    FSI ;
    FSI ;

FIN

/*----------------------------------------------------------*/
ACTION check_tree_structure(BST)
SOIT
    BST UN ARB DE CHAINES;
    Level,res1, D, RES DES ENTIERS;
DEBUT
    ECRIRE('THE INORDER TRAVERSAL OF THE TREE ');
    APPEL inorder(BST);

    ECRIRE('COUNTING THE NUMBER OF WORDS STARTING WITH X,Y,Z :');
    res1 :=  countwords(BST);
    ECRIRE(res1) ;
    ECRIRE('COUNTING THE DEPTH OF THE TREE  :');
    D := calc_depth(BST);
    ECRIRE(D);

    ECRIRE('COUNTING THE NUMBER OF WORDS STARTING WITH X,Y,Z ON EACH LEVEL  :');
    POUR Level := 0, D
        RES := 0;
        APPEL node_level(BST, Level, RES);
        ECRIRE('LEVEL ');
        ECRIRE(Level);
        ECRIRE(': ');
        ECRIRE(RES);
        ECRIRE(' NODES STARTING WITH X,Y,Z ');
    FPOUR;
FIN

/*----------------------------------------------------------*/
ACTION menu_option4
SOIT
    Choice2 UN ENTIER;
DEBUT
    ECRIRE('===== THE SEARCH PART =====');
    ECRIRE('1. SINGLE WORD SEARCH');
    ECRIRE('2. RANGE SEARCH ');
    ECRIRE('3. ENTER YOUR CHOICE : ');
    LIRE(Choice2);

    SI Choice2 = 1
        APPEL single_word_search;
    SINON SI Choice2 = 2
        APPEL range_search;
    SINON
        ECRIRE('INVALID CHOICE  !');
    FSI;
    FSI;
FIN

/*----------------------------------------------------------*/
ACTION single_word_search
SOIT
    KLMA UNE CHAINE;
DEBUT
    ECRIRE('ENTER THE WORD YOU WANT TO SEARCH ');
    LIRE(KLMA);
    APPEL search_for_word(KLMA, BST1, BST2, BST3, X, Y, Z);
FIN

/*----------------------------------------------------------*/
ACTION range_search
SOIT
    KLMA1, KLMA2 DES CHAINES;
    greater UN BOOLEEN;
DEBUT
    greater := FAUX;
    TANTQUE greater = FAUX
        ECRIRE('ENTER THE FIRST WORD : ');
        LIRE(KLMA1);
        ECRIRE('ENTER THE SECOND WORD : ');
        LIRE(KLMA2);
        SI (KLMA2 > KLMA1)
            greater := VRAI;
        SINON
            ECRIRE('THE SECOND WORD MUST BE GREATER THAN THE FIRST ONE');
        FSI;
    FINTANTQUE;

    APPEL search_in_range(BST1, BST2, BST3, X, Y, Z, KLMA1, KLMA2);
FIN

/*----------------------------------------------------------*/
ACTION display_welcome
DEBUT
    ECRIRE('+---------------------------------------------+');
    ECRIRE('|                                                             |');
    ECRIRE('|                     WELCOME !                     |');
    ECRIRE('|                                                             |');
    ECRIRE('+---------------------------------------------+');
    ECRIRE('                                                               ');
    ECRIRE('                                                               ');
    ECRIRE('+--------------------------------------------------------------+');
    ECRIRE('|                                                                                 |');
    ECRIRE('|                                      ***TPZ***                                  |');
    ECRIRE('|                                                                                 |');
    ECRIRE('+------------------------------------------------------------------------+');
    ECRIRE('                                                                          ');
    ECRIRE('                                                                          ');
    ECRIRE('+------------------------------------------------------------------------+');
    ECRIRE('|                                                                                       |');
    ECRIRE('|      NOURI OUASSIM 1CP G15       ***      MEHDI LATLI 1CP G15          |');
    ECRIRE('|                                                                                       |');
    ECRIRE(' +------------------------------------------------------------------+');
FIN

/*----------------------------------------------------------*/
ACTION display_main_menu
DEBUT
    ECRIRE('===== MAIN MENUE  =====');
    ECRIRE('1. GENERATE A FILE CONTAINING 100 RANDOM WORDS');
    ECRIRE('2. CREATE BSTs FROM THE FILE ');
    ECRIRE('3. CHECKING IF THE TREES ARE WELL CONSTRUCTED');
    ECRIRE('4. SINGLE AND RANGE SEARCH IN THE TREES  ');
    ECRIRE('5. EXIT ');
    ECRIRE('ENTER YOUR CHOICE : ');
FIN



