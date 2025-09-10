# include "stdio.h"
# include "string.h"
# include "math.h"
# define MAX 50000

typedef struct{
	char name[21];
	int atk;
    int hp;
    int spk;
    int a;
}Pokemon;

void normalStk(const int atkNum, Pokemon *opn){
    //printf("======\n");

    opn->hp = opn->hp - atkNum;
    //printf("attack:%d  %s hp:%d  atk:%d\n", atkNum, opn->name, opn->hp, opn->atk);
}

int goSpk(Pokemon *atk, Pokemon *opn, int *const spkDur){
    if(*spkDur > 0){
	switch (atk->spk) {
		case 1:
			opn->hp = (int)ceil(opn->hp / 2.0);
            return opn->atk;
			break;
		case 2:
			return 0;
			break;
		case 3:
			return (int)ceil(opn->atk / 2.0);
			break;
		case 4:
			opn->hp = (int)ceil(opn->hp / 2.0);
            return 0;
			break;
		case 5:
			opn->hp = 0;
            return 0;
			break;
	}
    }
    return 0;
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

    // 戰場上的寶可夢戰鬥力
    // int atkStatu[2] = {alice[0].atk, bob[0].atk};

    // 戰場上的寶可夢實施的特殊攻擊剩餘回合數
    int spkDur[2] = {0,0};

    // 兩隊各自使用到第幾隻寶可夢
    int aIndex = 0;
    int bIndex = 0;

    // 戰場上的寶可夢編號
    int field[2] = {aIndex, bIndex};

    // 紀錄各自發動普通攻擊的次數
    int kIndex[2] = {1,1};

    while(aIndex != -1  || bIndex != -1){
        
        // Alice
        //printf("V A:name: %s , hp: %d\n", alice[field[0]].name, alice[field[0]].hp);
        //printf("  B:name: %s , hp: %d\n", bob[field[1]].name, bob[field[1]].hp);

        if(field[0] != -1 && field[1] != -1){

            if(spkDur[1] > 0 || spkDur[0] > 0){

                // Ａ（我）方有特殊攻擊的回合數
                // 造成對方的影響，所以不用接收對方影響的攻擊數值
                // 主要影響hp是否減少
                if(spkDur[0]>0){
                    int buffer = goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0]);
                    spkDur[0]--;
                }
                
                // 對方有特殊攻擊的回合數，
                // 造成我方的影響，可能是攻擊力歸零或減半
                // 所以要接收攻擊力並進行普通攻擊
                int atkNum = alice[field[0]].atk;
                if(spkDur[1] > 0){
                    atkNum = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[1]);
                    spkDur[1]--;
                }
                normalStk(atkNum, &bob[field[1]]);


                //printf("=AliceRound=here\n");
                //printf("spkDur: %d, %d\n", spkDur[0], spkDur[1]);

                
                if (kIndex[0] == k){
                    spkDur[0] = bob[field[0]].a;
                    kIndex[0] = 1;
                }else{
                    kIndex[0]++;
                }

            }else{
                //printf("name: %s , hp: %d\n", bob[field[0]].name, bob[field[0]].hp);

                if (kIndex[0] == k){
                    //printf("!!!here\n");
                    //printf("^^^^ bob hp:%d\n", bob[field[1]].hp);
                    spkDur[0] = alice[field[0]].a;
                    kIndex[0] = 1;
                    normalStk(alice[field[0]].atk, &bob[field[1]]);
                    //printf("^^^^ alice atk:%d\n", alice[field[0]].atk);
                    //printf("^^^^ bob hp:%d\n", bob[field[1]].hp);
                }else{
                    kIndex[0]++;
                    normalStk(alice[field[0]].atk, &bob[field[1]]);
                }
                
            }
        }else if (field[0] == -1){
            aIndex++;
            if(aIndex >= n){
                aIndex = -1;
                break;
            }
            field[0] = aIndex;
        }
        
        if(alice[field[0]].hp <= 0){
            field[0] = -1;
            spkDur[0] = 0;
            spkDur[1] = 0;
            kIndex[0] = 1;
        }
        
        if(bob[field[1]].hp <= 0){
            field[1] = -1;
            spkDur[1] = 0;
            spkDur[0] = 0;
            kIndex[1] = 1; 
        }

        //printf("-\n");
        //printf("  A:name: %s , hp: %d\n", alice[field[0]].name, alice[field[0]].hp);
        //printf("V B:name: %s , hp: %d\n", bob[field[1]].name, bob[field[1]].hp);
        //printf("-\n");
        //printf("-\n");


        // Bob
        if(field[1] != -1 && field[0] != -1){
            if(spkDur[0] > 0 || spkDur[1] > 0){
                //printf("=BobRound=here\n");
                //printf("!spkDur: %d, %d\n", spkDur[0], spkDur[1]);
                
                // B（我）方有特殊攻擊的回合數
                // 造成對方的影響，所以不用接收對方影響的攻擊數值
                // 主要影響hp是否減少
                if(spkDur[1] > 0){
                    //printf("PP\n");
                    int buffer = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[1]);
                    //printf("P hp:%d\n", alice[field[0]].hp);
                    spkDur[1]--;
                }
                
                // 對方有特殊攻擊的回合數，
                // 造成我方的影響，可能是攻擊力歸零或減半
                // 所以要接收攻擊力並進行普通攻擊
                int atkNum = bob[field[1]].atk;
                if(spkDur[0] > 0){
                    atkNum = goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0]);
                    spkDur[0]--;
                }
                normalStk(atkNum, &alice[field[0]]);

                if (kIndex[1] == k){
                    spkDur[1] = bob[field[1]].a;
                    kIndex[1] = 1;
                }else{
                    kIndex[1]++;
                }

            }else{
                //printf("name: %s , hp: %d\n", bob[field[1]].name, bob[field[1]].hp);
                if (kIndex[1] == k){

                    spkDur[1] = bob[field[1]].a;
                    kIndex[1] = 1;
                    normalStk(bob[field[1]].atk, &alice[field[0]]);
                    //printf("======here spkDur[1] %d\n", spkDur[1]);
                }else{
                    kIndex[1]++;
                    normalStk(bob[field[1]].atk, &alice[field[0]]);

                }
            }

        }else if (field[1] == -1){
            bIndex++;
            if(bIndex >= n){
                bIndex = -1;
                break;
            }
            field[1] = bIndex;
        }
        
        if(alice[field[0]].hp <= 0){
            field[0] = -1;
            spkDur[0] = 0;
            spkDur[1] = 0;
            kIndex[0] = 1;
        }
        
        if(bob[field[1]].hp <= 0){
            field[1] = -1;
            spkDur[1] = 0;
            spkDur[0] = 0;
            kIndex[1] = 1; 
        }

        //printf("^^\n");
        //printf("kIndex: %d, %d\n", kIndex[0], kIndex[1]);
        //printf("^^\n");
        

        

        if (aIndex == -1 || bIndex == -1) {
            break;
        }

    }

	if(aIndex == -1){
		printf("Bob\n");
		while(bIndex < n){
            if(bob[bIndex].hp > 0){
			    printf("%s %d %d\n", bob[bIndex].name, bob[bIndex].atk, bob[bIndex].hp);
            }
            bIndex++;
		}
	}else{
		printf("Alice\n");
		while(aIndex < n){
            if(alice[aIndex].hp > 0){
			    printf("%s %d %d\n", alice[aIndex].name, alice[aIndex].atk, alice[aIndex].hp);
            }
            aIndex++;
		}
	}

}