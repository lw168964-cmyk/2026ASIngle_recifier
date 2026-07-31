#include "initial.h"
#include "main.h"

#define idmax 200
#define iqmax 200
#define uqmax 200
#define udmax 200

ST_PID U_PID={.fpDes=0,.fpFB= 0,						 /*Des, FB*/
						  .fpKp=0.2,.fpKi= 3, .fpKd=0,					 /*Kp, Ki, Kd*/
						  .fpUp=0,.fpUi= 0,.fpUd= 0,					 /*Up, Ui, Ud*/
						  .fpE=0, .fpPreE=0,.fpSumE= 0,.fpU= 0,				 /*E, PreE, SumE, U*/
						  .fpUMax=10,.fpEpMax=udmax, .fpEiMax_p=udmax,.fpEiMax_n= -udmax,.fpEdMax= udmax,.fpEMin= 0,
						  .fpUiMax=0, .fpDt=CTRL_DT};	
ST_PID I_PID={.fpDes=0,.fpFB= 0,						 /*Des, FB*/
						  .fpKp=15,.fpKi= 0, .fpKd=0,					 /*Kp, Ki, Kd*/
						  .fpUp=0,.fpUi= 0,.fpUd= 0,					 /*Up, Ui, Ud*/
						  .fpE=0, .fpPreE=0,.fpSumE= 0,.fpU= 0,				 /*E, PreE, SumE, U*/
						  .fpUMax=udmax,.fpEpMax=udmax, .fpEiMax_p=udmax,.fpEiMax_n= -udmax,.fpEdMax= udmax,.fpEMin= 0,
						  .fpUiMax=0, .fpDt=CTRL_DT};	
ST_PID PLL_PID={.fpDes=0,.fpFB= 0,						 /*Des, FB*/
						  .fpKp=0.5,.fpKi=0.35, .fpKd=0,					 /*Kp, Ki, Kd*/
						  .fpUp=0,.fpUi= 0,.fpUd= 0,					 /*Up, Ui, Ud*/
						  .fpE=0, .fpPreE=0,.fpSumE= 0,.fpU= 0,				 /*E, PreE, SumE, U*/
						  .fpUMax=200,.fpEpMax=udmax , .fpEiMax_p=udmax,.fpEiMax_n= udmax,.fpEdMax= udmax,.fpEMin= 0,
						  .fpUiMax=0, .fpDt=CTRL_DT};					 /*Dt*/


ST_PR I_PR_PID={.fpE=0,.fpPreE=0,.fpPre_PreE=0,.fpSumE=0,
			 .fpU=0,.pre_fpU=0,.pre_pre_fpU=0,
			 .omiga_c=6.28,.omiga_0=314,.fpDt=0.0001,.Kp=5,.Kr=25
			};
