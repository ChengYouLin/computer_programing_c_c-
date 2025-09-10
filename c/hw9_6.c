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

int checkHP(Pokemon *pok){
    if(pok->hp<=0){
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

    int kIndex[2] = {1,1};

    // 現在輪到誰的回合
    int turn = 0 ;

    int print = 0;

    int final[2]={0,0};

    while(aIndex != -1  || bIndex != -1){

        //如果戰場上都有人，才可以做以下判斷
        if(field[0] != -1 && field[1] != -1){

            // 先判斷是否進入特殊攻擊
            // 如果有特殊攻擊就先進行特殊攻擊
            // 在裡面就會一起處理普通攻擊
            // 注意、kIndex也要跟著計算！！！

            // 否則就只進行普通攻擊

            if(spkDur[0][0] > 0 || spkDur[0][1] > 0){

                if (turn == 0){
                    
                    if(spkDur[0][1] > 0 && spkDur[1][1] == 5){
                        int none = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]); 
                        

                        //

                        if (spkDur[0][1] > 0 && (spkDur[1][1] == 2 || spkDur[1][1] == 4)){
                if(spkDur[1][1] == 4){
                    int none = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);  
                }
                spkDur[0][1]--;
                
            }else{
                // 如果Ａ的特殊回合大於零
                if(spkDur[0][0] > 0){
                    int none = goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);
                    spkDur[0][0]--;
                    final[0] =1;
                }
                // 先處理Ａ的特殊回合
                // 並且Ａ的特殊攻擊回合數減一
                // 這段不進行普通攻擊！
                // 重點放在對Ｂ的ＨＰ影響

                int atkNum = alice[field[0]].atk;
                // 初始化攻擊力 是戰場上的Ａ的攻擊力

                // 如果Ｂ的特殊回合大於零
                if(spkDur[0][1] > 0){
                    atkNum = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);
                    spkDur[0][1]--;
                }
            }



            aIndex++;
            
            if(aIndex >= n){
                aIndex = -1;
                break;
            }
            final[0]=0;
            spkDur[0][1] = 0;
            spkDur[0][0] = 0;
            field[0] = aIndex;

            spkDur[1][0] = alice[field[0]].spk;
            //A沒有人，所以處理兩方的特殊攻擊回合數歸零、處理Ａ方的Ｋ數量歸1
            turn = 1;
            
            //
                        

                    }else if (spkDur[0][1] > 0 && (spkDur[1][1] == 2 || spkDur[1][1] == 4)){
                        if(spkDur[1][1] == 4){
                            int none = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);  
                        }
                        spkDur[0][1]--;
                        
                    }else{
                        // 如果Ａ的特殊回合大於零
                        if(spkDur[0][0] > 0){
                            int none = goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);

                            if(checkHP(&bob[field[1]]) == 1){
                                spkDur[0][0]--;
                            }

                        }
                        // 先處理Ａ的特殊回合
                        // 並且Ａ的特殊攻擊回合數減一
                        // 這段不進行普通攻擊！
                        // 重點放在對Ｂ的ＨＰ影響

                        int atkNum = alice[field[0]].atk;
                        // 初始化攻擊力 是戰場上的Ａ的攻擊力

                        // 如果Ｂ的特殊回合大於零
                        if(spkDur[0][1] > 0){
                            atkNum = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);
                            
                            if(checkHP(&bob[field[1]]) == 1){
                                spkDur[0][1]--;
                            }
                        }
                        // 那進行Ｂ對Ａ的特殊攻擊
                        // 並且接收該特殊攻擊的攻擊力
                        // 並且Ａ的特殊攻擊回合數減一

                        // 進行普通攻擊（用初始化的）
                        normalStk(atkNum, &bob[field[1]]);


                        // 並且Ｋ數量加一
                        // 如果Ｋ數量等於Ｋ，就要進行特殊攻擊
                            // 判斷特殊攻擊種類是否相同
                            // 相同就延續不相同就取代

                        if (kIndex[0] == k){
                            
                            if(spkDur[1][0] == alice[field[0]].spk){
                                spkDur[0][0] = spkDur[0][0] + alice[field[0]].a;
                            }else{
                                spkDur[0][0] = alice[field[0]].a;
                            }
                            kIndex[0] = 1;

                        }else{
                            kIndex[0]++;
                        }
                    }

                    turn = 1;
                
                }else if(turn == 1){
                    if(spkDur[0][0] > 0 && spkDur[1][0] == 5){
                    
if(spkDur[0][0] > 0 && (spkDur[1][0] == 2 || spkDur[1][0] == 4)){
                if( spkDur[1][0] == 4){
                    int none = goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);  
                }
                spkDur[0][0]--;
            }else{
                // 初始化攻擊力 是戰場上的Ｂ的攻擊力
                int atkNum = bob[field[1]].atk;

                if(spkDur[0][0] > 0){
                    atkNum = goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);
                    spkDur[0][0]--;
                }

                // 如果A的特殊回合大於零
                // 那進行Ａ對Ｂ的特殊攻擊
                // 並且接收該特殊攻擊的攻擊力
                // 並且Ａ的特殊攻擊回合數減一

                if(spkDur[0][1] > 0){
                    
                    int none = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);
                    spkDur[0][1]--;
                    final[1]=1;
                }
            }

            bIndex++;

            if(bIndex >= n){


                bIndex = -1;
                break;
            }
            final[1] = 0;
            spkDur[0][1] = 0;
            spkDur[0][0] = 0;
            field[1] = bIndex;

            spkDur[1][1] = bob[field[1]].spk;
        
    // B沒有人，所以處理兩方的特殊攻擊回合數歸零、處理Ｂ方的Ｋ數量歸1，

    
            turn = 0;

                    }
                   //A的特殊攻擊大於零 且 A的特殊攻擊種類是2或4
                    else if(spkDur[0][0] > 0 && (spkDur[1][0] == 2 || spkDur[1][0] == 4)){
                        if( spkDur[1][0] == 4){
                            int none = goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);  
                        }
                        spkDur[0][0]--;
                    }else{
                        // 初始化攻擊力 是戰場上的Ｂ的攻擊力
                        int atkNum = bob[field[1]].atk;

                        if(spkDur[0][0] > 0){
                            atkNum = goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);
                            
                            if(checkHP(&alice[field[0]]) == 1){
                                spkDur[0][0]--;
                            }
                        }

                        // 如果A的特殊回合大於零
                        // 那進行Ａ對Ｂ的特殊攻擊
                        // 並且接收該特殊攻擊的攻擊力
                        // 並且Ａ的特殊攻擊回合數減一

                        if(spkDur[0][1] > 0){
                           
                            int none = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);
                            
                            if(checkHP(&alice[field[0]]) == 1){
                                spkDur[0][1]--;
                            }
                        }
                        // 處理B對A的特殊攻擊
                        // 並且Ｂ的特殊攻擊回合數減一
                        // 重點放在對Ａ的ＨＰ影響
                        // 這段不進行普通攻擊！

                        // 進行普通攻擊（用初始化的）
                        normalStk(atkNum, &alice[field[0]]);

                        // 並且Ｋ數量加一
                        // 如果Ｋ數量等於Ｋ，就要進行特殊攻擊回合數增加
                            // 判斷特殊攻擊種類是否相同
                            // 相同就延續不相同就取代

                        if (kIndex[1] == k){
                            if(spkDur[1][1] == bob[field[1]].spk){
                                spkDur[0][1] = spkDur[0][1] + bob[field[1]].a;
                            }else{
                                spkDur[0][1] = bob[field[1]].a;
                            }
                            kIndex[1] = 1;
                        }else{
                            kIndex[1]++;
                        }

                        

                    }

                    turn = 0;
                }



            }else{

                if(turn == 0){
                    // 普通攻擊
                    normalStk(alice[field[0]].atk, &bob[field[1]]);
                    // 如果Ｋ數量等於Ｋ，就要進行特殊攻擊回合數增加
                    // 判斷特殊攻擊種類是否相同
                    // 相同就延續不相同就取代

                    if(kIndex[0] == k){
                        if(spkDur[1][0] == alice[field[0]].spk){
                            spkDur[0][0] = spkDur[0][0] + alice[field[0]].a;
                    
                        }else{
                            spkDur[0][0] = alice[field[0]].a;
                        }
                        kIndex[0] = 1;
                    }else{
                        kIndex[0]++;

                    }
                    turn = 1;
                }else{

                    // 普通攻擊
                    normalStk(bob[field[1]].atk,  &alice[field[0]]);
                    // 如果Ｋ數量等於Ｋ，就要進行特殊攻擊回合數增加
                    // 判斷特殊攻擊種類是否相同
                    // 相同就延續不相同就取代

                    // 進行普通攻擊

                    if(kIndex[1]== k ){
                        if(spkDur[1][1] == bob[field[1]].spk){
                            spkDur[0][1] = spkDur[0][1] + bob[field[1]].a;
                        }else{
                            spkDur[0][1] = bob[field[1]].a;
                        }
                        kIndex[1] = 1;
                    }else{
                        kIndex[1]++;
                    }

                    turn = 0;
                }

            }

            if(alice[field[0]].hp <= 0){
                field[0] = -1;

                kIndex[0] = 1;
                alice[field[0]].atk = 0;

                // 確認Ａ ＨＰ是否小於等於零，是的話就要處理Ａ沒有人的情況
                // 讓戰場上先設為-1
                // 並且處理Ａ的特殊攻擊回合數歸零、處理Ａ方的Ｋ數量歸1
            }

            if(bob[field[1]].hp <= 0){
                field[1] = -1;

                kIndex[1] = 1;
                bob[field[1]].atk = 0;
            }   
            //確認Ｂ ＨＰ是否小於等於零，是的話就要處理Ｂ沒有人的情況

        
        }else if (field[0] == -1){

            if (spkDur[0][1] > 0 && (spkDur[1][1] == 2 || spkDur[1][1] == 4)){
                if(spkDur[1][1] == 4){
                    int none = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);  
                }
                spkDur[0][1]--;
                
            }else{
                // 如果Ａ的特殊回合大於零
                if(spkDur[0][0] > 0){
                    int none = goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);
                    spkDur[0][0]--;
                    final[0] =1;
                }
                // 先處理Ａ的特殊回合
                // 並且Ａ的特殊攻擊回合數減一
                // 這段不進行普通攻擊！
                // 重點放在對Ｂ的ＨＰ影響

                int atkNum = alice[field[0]].atk;
                // 初始化攻擊力 是戰場上的Ａ的攻擊力

                // 如果Ｂ的特殊回合大於零
                if(spkDur[0][1] > 0){
                    atkNum = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);
                    spkDur[0][1]--;
                }
            }



            aIndex++;
            
            if(aIndex >= n){
                aIndex = -1;
                break;
            }
            final[0]=0;
            spkDur[0][1] = 0;
            spkDur[0][0] = 0;
            field[0] = aIndex;

            spkDur[1][0] = alice[field[0]].spk;
            //A沒有人，所以處理兩方的特殊攻擊回合數歸零、處理Ａ方的Ｋ數量歸1
            turn = 1;

        }else if (field[1] == -1){
            
            if(spkDur[0][0] > 0 && (spkDur[1][0] == 2 || spkDur[1][0] == 4)){
                if( spkDur[1][0] == 4){
                    int none = goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);  
                }
                spkDur[0][0]--;
            }else{
                // 初始化攻擊力 是戰場上的Ｂ的攻擊力
                int atkNum = bob[field[1]].atk;

                if(spkDur[0][0] > 0){
                    atkNum = goSpk(&alice[field[0]], &bob[field[1]], &spkDur[0][0]);
                    spkDur[0][0]--;
                }

                // 如果A的特殊回合大於零
                // 那進行Ａ對Ｂ的特殊攻擊
                // 並且接收該特殊攻擊的攻擊力
                // 並且Ａ的特殊攻擊回合數減一

                if(spkDur[0][1] > 0){
                    
                    int none = goSpk(&bob[field[1]], &alice[field[0]], &spkDur[0][1]);
                    spkDur[0][1]--;
                    final[1]=1;
                }
            }

            bIndex++;

            if(bIndex >= n){


                bIndex = -1;
                break;
            }
            final[1] = 0;
            spkDur[0][1] = 0;
            spkDur[0][0] = 0;
            field[1] = bIndex;

            spkDur[1][1] = bob[field[1]].spk;
        
    // B沒有人，所以處理兩方的特殊攻擊回合數歸零、處理Ｂ方的Ｋ數量歸1，

    
            turn = 0;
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
        if(final[0] == 1 && spkDur[1][0] == 3){
            printf("%s %d %d\n", bob[bIndex].name, (int)ceil(bob[bIndex].atk / 2.0), bob[bIndex].hp);
            bIndex++;
        }
		while(bIndex < n){
            if(bob[bIndex].hp > 0){
			    printf("%s %d %d\n", bob[bIndex].name, bob[bIndex].atk, bob[bIndex].hp);
            }
            bIndex++;
		}
	}else{
		printf("Alice\n");
        if(final[1] == 1 && spkDur[1][1] == 3){
            printf("%s %d %d\n", alice[aIndex].name, (int)ceil(alice[aIndex].atk / 2.0), alice[aIndex].hp);
            aIndex++;
        }
		while(aIndex < n){
            
            if(alice[aIndex].hp > 0){
			    printf("%s %d %d\n", alice[aIndex].name, alice[aIndex].atk, alice[aIndex].hp);
            }
            aIndex++;
		}
	}


}