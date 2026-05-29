//#pragma once
//#include "include.h"
//BOOL ThereUAre=false;
//
////클래스로?
//class MonsterAi
//{
//public:
//
//void RandomMove()
//{
//	int brain;
//	if (ThereUAre == false)
//	{
//		
//	}
//		//움직이는 속도는 내 속도와 동일하게? 아님 더 느리게? key쪽을 보면 속도조정에 대해 알 수 있겠다.
//		//위치 tamp도 항상 시켜줘야하는데 그거는 또 따로 선언해줘야하나 플레이어의move함수는 쓰기에 힘들거같음.
//		//카메라 위치조절도 거기서 하고있고.. 그것도 따로 뺀다면 못할건없겠다.
//	
//	//Move MonsterMove 랑 상호작용해서 랜덤무브하게.
//}
//void EnemyChack()
//{
//	int col, row; //for문 2개 돌리기.
//
//	//이 if조건도 다시 조정해야할듯. 앞에 벽이 있으면 저기 +2나 -2한 숫자도 다른이름으로 선언하고
//	//막히는 벽이 있으면 해당부분을 0으로
//	//이렇게 해두긴했는데 for문2개를 범위지정해서 돌리면 될거같음
//	//내(몬스터) 위치를 전달받기.
//	if (Rmap[col + 2][row]&& Rmap[col - 2][row] && Rmap[col][row + 2]  && Rmap[col][row - 2]
//		&&Rmap[col+2][row+2]&&Rmap[col+2][row-2]&&Rmap[col-2][row+2]&&Rmap[col+2][row-2]&&Rmap[col-2][row-2]==1)
//	{
//		ThereUAre = true;
//	}
//
//}
//void GetHim()
//{
//	if (ThereUAre == true)
//	{
//		if (player.x > player2[10].x) //같아질때까지 추격?
//		{
//
//		}//플레이어 추적해야함.
//	}
//}
////5칸 이상 벌어지면 lost 하고 다시 랜덤무브로. 
////어택은 따로 이미지를 여러장 따와야하니 일단 패스하고 추적시스템부터.
//
////몬스터마다 각기 다른 이름으로 만들어줘야하나 모두 똑같으면 다같이 똑같이 움직이고 행동한다.
////아이디가 바뀌든 뭐든 해야할거같다. 이 내용은 보스도 똑같이 쓸예정
////attack 부분은 몬스터마다 다르게 해야할거같음.
//};