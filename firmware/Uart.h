#ifndef __UART_H__
#define __UART_H__
void Uart_Init(void);
void Uart_SendByte(unsigned char Byte);
void Uart_SendString(unsigned char code *str);
void Uart_Toggle(void);
//extern:这个东西真的存在，但它在别的文件里定义的，我这儿只是告诉你它叫什么、是什么类型
extern unsigned char code MSG_CUR_PRE [];
extern unsigned char code MSG_CUR_NXT [];
extern unsigned char code MSG_UNLOCK  [];
extern unsigned char code MSG1_IN [];
extern unsigned char code MSG1_OUT[];
extern unsigned char code MSG2_IN [];
extern unsigned char code MSG2_OUT[];
extern unsigned char code MSG3_IN [];
extern unsigned char code MSG3_OUT[];
extern unsigned char code MSG4_IN [];
extern unsigned char code MSG4_OUT[];
extern unsigned char code MSG_SPEED_UP  [];
extern unsigned char code MSG_SPEED_DOWN[];
extern unsigned char code MSG_DIR_CHG   [];
extern unsigned char code MSG_WAY_CHG   [];
extern unsigned char code MSG_PICK_IN   [];
extern unsigned char code MSG_PICK_PLAY [];
extern unsigned char code MSG_UART_ON [];
extern unsigned char code MSG_UART_OFF[];
extern unsigned char code MSG_ADD_IN [];
extern unsigned char code MSG_SUB_IN [];
extern unsigned char code MSG_MUL_IN [];
extern unsigned char code MSG_DIV_IN [];
extern unsigned char code MSG_RESULT [];
extern unsigned char code MSG_CLEAR  [];
extern unsigned char code MSG_BEEP_ON [];
extern unsigned char code MSG_BEEP_OFF[];
extern unsigned char code MSG_TONE_UP [];
extern unsigned char code MSG_TONE_DN [];
extern unsigned char code MSG_BR_UP   [];
extern unsigned char code MSG_BR_DN   [];
extern unsigned char code MSG_BR_TOG  [];

#endif