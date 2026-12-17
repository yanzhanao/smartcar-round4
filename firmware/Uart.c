#include <STC89C5xRC.H>
extern unsigned char uart_mode;
/* ===== 菜单页操作 ===== 光标前移 / 光标后移 / 解锁 */
unsigned char code MSG_CUR_PRE []="CURSOR <  | \xB9\xE2\xB1\xEA\xC7\xB0\xD2\xC6\r\n";
unsigned char code MSG_CUR_NXT []="CURSOR >  | \xB9\xE2\xB1\xEA\xBA\xF3\xD2\xC6\r\n";
unsigned char code MSG_UNLOCK  []="UNLOCK    | \xD2\xD1\xBD\xE2\xCB\xF8\r\n";
unsigned char code MSG1_IN []="MODE1 IN  | \xC4\xA3\xCA\xBD\xD2\xBB\xBD\xF8\xC8\xEB\r\n";
unsigned char code MSG1_OUT[]="MODE1 OUT | \xC4\xA3\xCA\xBD\xD2\xBB\xCD\xCB\xB3\xF6\r\n";
unsigned char code MSG2_IN []="MODE2 IN  | \xC4\xA3\xCA\xBD\xB6\xFE\xBD\xF8\xC8\xEB\r\n";
unsigned char code MSG2_OUT[]="MODE2 OUT | \xC4\xA3\xCA\xBD\xB6\xFE\xCD\xCB\xB3\xF6\r\n";
unsigned char code MSG3_IN []="MODE3 IN  | \xC4\xA3\xCA\xBD\xC8\xFD\xBD\xF8\xC8\xEB\r\n";
unsigned char code MSG3_OUT[]="MODE3 OUT | \xC4\xA3\xCA\xBD\xC8\xFD\xCD\xCB\xB3\xF6\r\n";
unsigned char code MSG4_IN []="MODE4 IN  | \xC4\xA3\xCA\xBD\xCB\xC4\xBD\xF8\xC8\xEB\r\n";
unsigned char code MSG4_OUT[]="MODE4 OUT | \xC4\xA3\xCA\xBD\xCB\xC4\xCD\xCB\xB3\xF6\r\n";
unsigned char code MSG_UART_ON []="UART ON   | \xB4\xAE\xBF\xDA\xBF\xD8\xD6\xC6\xBD\xF8\xC8\xEB\r\n";
unsigned char code MSG_UART_OFF[]="UART OFF  | \xB4\xAE\xBF\xDA\xBF\xD8\xD6\xC6\xCD\xCB\xB3\xF6\r\n";


/* ===== 模式一操作 ===== 频率变高 / 频率变低 / 方向改变 / 流水方式改变*/
unsigned char code MSG_SPEED_UP  []="SPEED UP  | \xC6\xB5\xC2\xCA\xB1\xE4\xB8\xDF\r\n";
unsigned char code MSG_SPEED_DOWN[]="SPEED DOWN| \xC6\xB5\xC2\xCA\xB1\xE4\xB5\xCD\r\n";
unsigned char code MSG_DIR_CHG   []="DIR CHG   | \xB7\xBD\xCF\xF2\xB8\xC4\xB1\xE4\r\n";
unsigned char code MSG_WAY_CHG   []="WAY CHG   | \xC1\xF7\xCB\xAE\xB7\xBD\xCA\xBD\xB8\xC4\xB1\xE4\r\n";
unsigned char code MSG_PICK_IN   []="PICK IN   | \xBD\xF8\xC8\xEB\xD7\xD4\xD1\xA1\xC4\xA3\xCA\xBD\r\n";
unsigned char code MSG_PICK_PLAY []="PICK PLAY | \xD7\xD4\xD1\xA1\xB8\xB4\xCF\xD6\r\n";

/* ===== 模式二操作 ===== 加减乘除 / 求结果 / 清零 */
unsigned char code MSG_ADD_IN []="ADD       | \xBC\xD3\xB7\xA8\r\n";
unsigned char code MSG_SUB_IN []="SUB       | \xBC\xF5\xB7\xA8\r\n";
unsigned char code MSG_MUL_IN []="MUL       | \xB3\xCB\xB7\xA8\r\n";
unsigned char code MSG_DIV_IN []="DIV       | \xB3\xFD\xB7\xA8\r\n";
unsigned char code MSG_RESULT []="RESULT    | \xB5\xC3\xB3\xF6\xBD\xE1\xB9\xFB\r\n";
unsigned char code MSG_CLEAR  []="CLEAR     | \xC7\xE5\xC1\xE3\r\n";

/* ===== 模式四操作 ===== 蜂鸣器 / 音调 / 亮度 */
unsigned char code MSG_BEEP_ON []="BEEP ON   | \xB7\xE4\xC3\xF9\xC6\xF7\xBF\xAA\r\n";
unsigned char code MSG_BEEP_OFF[]="BEEP OFF  | \xB7\xE4\xC3\xF9\xC6\xF7\xB9\xD8\r\n";
unsigned char code MSG_TONE_UP []="TONE UP   | \xD2\xF4\xB5\xF7\xB1\xE4\xB8\xDF\r\n";
unsigned char code MSG_TONE_DN []="TONE DOWN | \xD2\xF4\xB5\xF7\xB1\xE4\xB5\xCD\r\n";
unsigned char code MSG_BR_UP   []="BRIGHT UP | \xC1\xC1\xB6\xC8\xB1\xE4\xB8\xDF\r\n";
unsigned char code MSG_BR_DN   []="BRIGHT DN | \xC1\xC1\xB6\xC8\xB1\xE4\xB5\xCD\r\n";
unsigned char code MSG_BR_TOG  []="BRIGHT TOG| \xC1\xC1\xB6\xC8\xC7\xD0\xBB\xBB\r\n";

/**
  * @brief 串口初始化，4800bps@11.0592MHz
  * @param 无
  * @retval 无
  */
void Uart_Init(void)
{
	PCON &= 0x7F;		//波特率不倍速
	SCON = 0x50;		//8位数据,可变波特率
	AUXR &= 0xBF;		//定时器时钟12T模式
	AUXR &= 0xFE;		//串口1选择定时器1为波特率发生器
	TMOD &= 0x0F;		//设置定时器模式
	TMOD |= 0x20;		//设置定时器模式
	TL1 = 0xFA;			//设置定时初始值
	TH1 = 0xFA;			//设置定时重载值
	ET1 = 0;			//禁止定时器中断
	TR1 = 1;			//定时器1开始计时
	EA=1;
	ES=1;
}

/**
  * @brief 串口发送一个字节数据
  * @param Byte 要发送的一个字节数据
  * @retval 无
  */
void Uart_SendByte(unsigned char Byte)
{
	SBUF=Byte;
	while(TI==0);
	TI=0;
}

void Uart_SendString(unsigned char code *str){
	if(!uart_mode) return;
	while(*str!='\0'){
		Uart_SendByte(*str);
		str++;
	}
}


void Uart_Toggle(void){
	if(uart_mode){
		Uart_SendString(MSG_UART_OFF);
		uart_mode=0;
	}else{
		uart_mode=1;
		Uart_SendString(MSG_UART_ON);
	}
}
/*串口中断函数模板
void Uart_Routine() interrupt 4
{
	if(RI==1)
	{
		=SBUF;
		RI=0;
	}

}
*/
