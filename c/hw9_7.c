# include "stdio.h"
# include "string.h"
# include "math.h"
# define MAX 50002

typedef struct{
    char name[21];
	int atk;
    int hp;
    int spk;
    int a;
}Pokemon;

void normalStk(const int atkNum, Pokemon *opn){
    opn->hp = opn->hp - atkNum;
}

int goSpk(Pokemon *atk, Pokemon *opn, int *const spkDur){
    if(*spkDur > 0){
        switch (atk->spk) {
            case 1:  // 血量減半
                opn->hp = (int)ceil(opn->hp / 2.0);
                return opn->atk;
                break;
            case 2:  // 禁止攻擊
                return 0;
                break;
            case 3:  // 攻擊力減半
                return (int)ceil(opn->atk / 2.0);
                break;
            case 4:  // 禁止攻擊並且血量減半
                opn->hp = (int)ceil(opn->hp / 2.0);
                return 0;
                break;
            case 5: // 死亡
                opn->hp = 0;
                return 0;
                break;
        }
    }
    return 0;
}

int checkHP(Pokemon *pok){
    if(pok->hp<=0){
        pok->hp = 0;
        return 0;
    }
    return 1;
}

int main(){
    
    int n, k;
	scanf("%d %d", &n, &k);

	Pokemon alice[MAX];
	Pokemon bob[MAX];

    for ( int i = 0; i < n; i++ ){
		scanf("%s %d %d %d %d", alice[i].name, &alice[i].atk, &alice[i].hp, &alice[i].spk, &alice[i].a);
	}

    for ( int i = 0; i < n; i++ ){
		scanf("%s %d %d %d %d", bob[i].name, &bob[i].atk, &bob[i].hp, &bob[i].spk, &bob[i].a);
	}

    // 改成 0 : A 的特殊攻擊回合 1: Ａ的特殊攻擊的種類
    //      2 : B的特殊攻擊回合 3 : B的特殊攻擊的種類
    int spkDur[2][2] = {0,0,alice[0].spk,bob[0].spk};


    int aIndex = 0;
    int bIndex = 0;

    int field[2] = {aIndex, bIndex};

    int kIndex[2] = {0,0};

    // 現在輪到誰的回合
    int turn = 0 ;

    int print = 0;

    int final[2] = {0};

    while(aIndex != -1  || bIndex != -1){

        //

        int aAtk = alice[field[0]].atk;
        int bAtk = bob[field[1]].atk;

        int aState = 0;
        int bState = 0;


        // 進行特殊攻擊
        if(spkDur[0][1] > 0 ){
                                //printf("-\nhere\n-\n");
                                //printf("spkDur[1][1]: %d\n", spkDur[1][1]);
            switch(spkDur[1][1]){
                case 1:
                    goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);
                    break;
                case 2:
                    aState = -1;
                    break;
                case 3:
                    aAtk = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);
                    //aState =1;
                    break;
                case 4:
                    goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);
                    aState = -1;
                    //printf("-\nhere\n-\n");
                    break;
                case 5:
                    goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);
                    field[0] = -1;
                    aState = -2;
                    break;
                default:
                    break;
            }
            spkDur[0][1]--;
        }



        if(spkDur[0][0] > 0 && aState == 0){
            switch(spkDur[1][0]){
                case 1:
                    goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);
                    break;
                case 2:
                    bState = -1;
                    break;
                case 3:
                    bAtk = goSpk(&alice[field[0]],  &bob[field[1]], &spkDur[0][0]);
                    //bState = 1;
                    break;
                case 4:
                    goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);
                    bState = -1;
                    break;
                case 5:
                    goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);
                    field[1] = -1;
                    bState = -2;
                    break;
                default:
                    break;
            }
            spkDur[0][0]--;
        }



        
        if(turn == 0){
            //if(bState == -2){
            if(checkHP(&alice[field[0]]) == 0){
                aIndex ++;

                if(aIndex >= n){
                    aIndex = -1;
                    final[1] = bAtk;
                    break;
                }
                
                spkDur[0][1] = 0;
                spkDur[0][0] = 0;
                field[0] = aIndex;
                kIndex[0] = 0;
                spkDur[1][0] = alice[field[0]].spk;

            }else if (aState == 0 && checkHP(&bob[field[1]]) == 1){
                //printf("here %d\n!", aAtk);
                normalStk(aAtk, &bob[field[1]]);
                if(aAtk>0){
                    kIndex[0]++;
                }   

                if(kIndex[0]== k && aAtk != 0){
                    if(spkDur[1][0] == alice[field[0]].spk){
                        spkDur[0][0] = spkDur[0][0] + alice[field[0]].a;
                    }else{
                        spkDur[0][0] = alice[field[0]].a;
                    }
                    kIndex[0] = 0;
                }

            }
            turn = 1;

        }else if (turn == 1){
            //if(aState == -2){
            if(checkHP(&bob[field[1]]) == 0){
                bIndex++;

                if(bIndex >= n){
                    bIndex = -1;
                    final[0] = aAtk;
                    break;
                }

                spkDur[0][1] = 0;
                spkDur[0][0] = 0;
                field[1] = bIndex;
                kIndex[1] = 0;
                spkDur[1][1] = bob[field[1]].spk;
                
            }else if (bState == 0 && checkHP(&alice[field[0]]) == 1){
                normalStk(bAtk, &alice[field[0]]);
                if(bAtk>0){
                    kIndex[1]++;
                }
                if(kIndex[1]== k && bAtk != 0){
                    if(spkDur[1][1] == bob[field[1]].spk){
                        spkDur[0][1] = spkDur[0][1] + bob[field[1]].a;
                    }else{
                        spkDur[0][1] = bob[field[1]].a;
                    }
                    kIndex[1] = 0;
                }

            }

            turn = 0;
        }

        if(checkHP(&alice[field[0]]) == 0){
            
            //spkDur[0][1] = 0;
            spkDur[0][0] = 0;
            kIndex[0] = 0;

            if(aIndex+1  >= n){
                aIndex = -1;
                final[1] = bAtk;
                break;
            }

        }

        if(checkHP(&bob[field[1]]) == 0){

            spkDur[0][1] = 0;
            //spkDur[0][0] = 0;
            kIndex[1] = 0;

            if(bIndex+1 >= n){
                bIndex = -1;
                final[0] = aAtk;
                break;
            }
        }

        printf("------\n");
        printf("Round: %d\n", print);
        print++;
        printf("------\n");
        if(turn==0){
            printf("TURN : 1\n");
        }else{
            printf("TURN : 0\n");
        }
        printf("SPKDUR: %d, %d\n", spkDur[0][0], spkDur[0][1]);
        printf("KINDEX: %d, %d\n", kIndex[0], kIndex[1]);
        printf("A: %s HP: %d\n", alice[field[0]].name, alice[field[0]].hp);
        printf("B: %s HP: %d\n", bob[field[1]].name, bob[field[1]].hp);



    }

    if(aIndex == -1){
		printf("Bob\n");
        printf("%s %d %d\n", bob[bIndex].name, final[1], bob[bIndex].hp);
        bIndex++;
		while(bIndex < n){
            if(bob[bIndex].hp > 0){
			    printf("%s %d %d\n", bob[bIndex].name, bob[bIndex].atk, bob[bIndex].hp);
            }
            bIndex++;
		}
	}else{
		printf("Alice\n");
        printf("%s %d %d\n", alice[aIndex].name, final[0], alice[aIndex].hp);
        aIndex++;
		while(aIndex < n){
            
            if(alice[aIndex].hp > 0){
			    printf("%s %d %d\n", alice[aIndex].name, alice[aIndex].atk, alice[aIndex].hp);
            }
            aIndex++;
		}
	}


}