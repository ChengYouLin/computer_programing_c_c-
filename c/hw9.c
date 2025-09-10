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

void goSpk(Pokemon *atk, Pokemon *opn, int *atkStatu, int *const spkDur){
	switch (atk->spk) {
		case 1:
			opn->hp = (int)ceil(opn->hp / 2.0);
			printf("Spk1: %s hp: %d\n", opn->name, opn->hp);
			break;
		case 2:
			*atkStatu = -1;
			break;
		case 3:
			if(*spkDur == atk->a){
				*atkStatu = (int)ceil(opn->atk / 2.0);
			}
			break;
		case 4:
			opn->hp = (int)ceil(opn->hp / 2.0);
			*atkStatu = -1;
			printf("Spk4: %s atk: %d\n", opn->name, *atkStatu);
			break;
		case 5:
			opn->hp = 0;
			break;
	}
}


int checkHp(Pokemon *thePokemon){
	//printf("Check %s hp: %d\n", thePokemon->name, thePokemon->hp);
	if(thePokemon->hp <= 0){
		//printf("The Pokemon %s is dead!\n", thePokemon->name);
		return 0;
	}else{
		return 1;
	}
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

	int kIndex = 0;
	int spkDur[2] = {0,0};

	// 預設為第一隻戰鬥的戰鬥力
	int atkStatu[2] = {alice[0].atk ,bob[0].atk};
	
	int aIndex, bIndex;
	aIndex = 0;
	bIndex = 0;

	// 戰場上的寶可夢編號
	int field[2] = {aIndex, bIndex};

	int turn = 0;

	while(aIndex != -1 || bIndex != -1){
		printf("====%d====\n",turn);

		// 如果特殊攻擊回合都為零時，把攻擊力恢復原狀
		if(spkDur[0] == 0){
			atkStatu[0] = alice[field[0]].atk;
		}
		if(spkDur[1] == 0){
			atkStatu[1] = bob[field[1]].atk;
		}

		//printf("spkDur: %d, %d\n", spkDur[0], spkDur[1]);

	
		///////////////
		// 進行普通攻擊
		//printf("Alice atk: %d\nBob atk: %d\n", atkStatu[0], atkStatu[1]);
		// Alice 回合，如果戰場上沒有ALice的角色，這回合只能召喚
		// 如果alice 的角色被特殊攻擊休眠，那本回合不進行普通攻擊！
		if(field[0] == -1){
			//field[0] = aIndex;
			//spkDur[1] = 0;
			//spkDur[0] = 0;
			//atkStatu[0] = alice[field[0]].atk;
		}else if(atkStatu[0] != -1 && field[1] != -1){
			bob[field[1]].hp = bob[field[1]].hp - atkStatu[0];
			printf("Alice attack:%d\nBob hp:%d\n",atkStatu[0],  bob[field[1]].hp);
		}

		// 確認bob是否掛掉
		// 如果掛掉，特殊攻擊的回合也要歸零，並讓場上先標記為-1 
		// 受到對方的特殊攻擊會結束、自己給對方的也會結束
		if(checkHp(&bob[bIndex]) == 0){
				field[1] = -1;
				spkDur[1] = 0;
				//spkDur[0] = 0;
				atkStatu[1] = 0;
				bIndex++;
				if(bIndex >= n){
					bIndex = -1;
					break;
				}
		}

		// Bob進行特殊攻擊 alice 接收
		if(turn-1 == k || spkDur[1] != 0){
			if(atkStatu[1] != -1){
			printf("Bob spk\n");
				// 如果是特殊攻擊的回合，進行「發動」(spkDur = 初始值，所以會進行第三種特殊攻擊)
				if(turn == k){
					spkDur[1] = spkDur[1] + bob[field[1]].a;
					//turn = -1;
				}
				// 進行持續發動的回合，不會重複減半第三種特殊攻擊
				goSpk(&bob[field[1]], &alice[field[0]], &atkStatu[0], &spkDur[1]);
				spkDur[1]--;

				if(checkHp(&alice[aIndex]) == 0){
					field[0] = -1;
					//spkDur[1] = 0;
					spkDur[0] = 0;
					atkStatu[0] = 0;
					aIndex++;
					if(aIndex >= n){
						aIndex = -1;
						break;
					}
				}
			}
		}

		if(turn == k){
			spkDur[1] = spkDur[1] + bob[field[1]].a;
				//turn = -1;
		}
	

		// alice 的回合結束
		turn++;




		// Bob 回合，如果戰場上沒有Bob的角色，這回合只能召喚
		// 連特殊攻擊都沒有！！
		if(field[1] == -1){
			//field[1] = bIndex;
			//spkDur[1] = 0;
			//spkDur[0] = 0;
			//atkStatu[1] = bob[field[1]].atk;
			if(turn-1 == k){
				turn = 0;
			}
		}else {

			
			// 進行普通攻擊
			if(atkStatu[1] != -1 && field[0] != -1){
				alice[field[0]].hp = alice[field[0]].hp - atkStatu[1];
				printf("Bob attack:%d\nAlice hp:%d\n",atkStatu[1],  alice[field[0]].hp);
			}
			
			if(turn-1 == k){
				spkDur[0] = spkDur[0] + alice[field[0]].a;
				turn = -1;
			}
			
			if(checkHp(&alice[aIndex]) == 0){
				field[0] = -1;
				//spkDur[1] = 0;
				spkDur[0] = 0;
				atkStatu[0] = 0;
				aIndex++;
				if(aIndex >= n){
					aIndex = -1;
					break;
				}
			}

			//////////
			// Alice進行特殊攻擊 bob 接收
			if(turn == k || spkDur[0] != 0){
				if(atkStatu[0] != -1){
					printf("Alice spk\n");
					// 如果是特殊攻擊的回合，進行「發動」(spkDur = 初始值，所以會進行第三種特殊攻擊)
					if(turn == k){
						spkDur[0] = spkDur[0] + alice[field[0]].a;
						turn = -1;
					}
					// 進行持續發動的回合，不會重複減半之第三種特殊攻擊
					goSpk(&alice[field[0]], &bob[field[1]], &atkStatu[1], &spkDur[0]);
					spkDur[0]--;

					if(checkHp(&bob[bIndex]) == 0){
						field[1] = -1;
						spkDur[1] = 0;
						//spkDur[0] = 0;
						atkStatu[1] = 0;
						bIndex++;
						if(bIndex >= n){
							bIndex = -1;
							break;
						}
					}
				}
			}

			// bob 的回合結束
			turn++;
			}


		printf("-End- \n\nAlice:\n %s hp: %d\n",
					alice[field[0]].name, alice[field[0]].hp);
		printf("Bob:\n %s hp: %d\n", bob[field[1]].name, bob[field[1]].hp);

		if(field[1] == -1){
			field[1] = bIndex;
			spkDur[1] = 0;
			//spkDur[0] = 0;
			atkStatu[1] = bob[field[1]].atk;
		}
		if(field[0] == -1){
			field[0] = aIndex;
			//spkDur[1] = 0;
			spkDur[0] = 0;
			atkStatu[0] = alice[field[0]].atk;
		}

		if(turn>k){
			turn = 0;
		}

	}




	if(aIndex == -1){
		printf("Bob\n");
		while(bIndex < n){
			printf("%s %d %d\n", bob[bIndex].name, bob[bIndex].atk, bob[bIndex].hp);
			bIndex++;
		}
	}else{
		printf("Alice\n");
		while(aIndex < n){
			printf("%s %d %d\n", alice[aIndex].name, alice[aIndex].atk, alice[aIndex].hp);
			aIndex++;
		}
	}
}