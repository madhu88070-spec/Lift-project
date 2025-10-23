/*
 * File:   Lift.c
 * Author: Lenovo
 *
 * Created on 22 October, 2025, 4:12 PM
 */


// PIC16F887 Configuration Bit Settings

// 'C' source line config statements

// CONFIG1
#pragma config FOSC = INTRC_NOCLKOUT// Oscillator Selection bits (INTOSCIO oscillator: I/O function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = OFF      // Brown Out Reset Selection bits (BOR disabled)
#pragma config IESO = ON        // Internal External Switchover bit (Internal/External Switchover mode is enabled)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is enabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
void delay(unsigned int t)
{
    while(t--);
}
void enable()
{
    RE1=1;
    delay(5000);
    RE1=0;
    delay(5000);
}

void lcd(char rs,char data)
{
    RE0=rs;
    PORTD=data;
    enable();
}
void str(char *ptr)
{
    while(*ptr)
    {
        lcd(1,*ptr++);
    }
}
void main(void) 
{
    PORTA=PORTB=PORTC=PORTE=0X00;
    TRISA=0XFF;
    TRISB=0X00;
    PORTD=TRISD=0X00;
    TRISC=TRISE=0X00;
    ANSEL=ANSELH=0X00;
    int F,s;
    lcd(0,0x38);
    lcd(0,0x0E);
    lcd(0,0x80);
           while(1)
           {
              if(RA0==1)
               {
                F=0;
                 lcd(0,0x80);
                 str("Ground floor");
                 
                }
                if(RA1==1)
                {
                    F=1;
                    lcd(0,0x80);
                    str("1st floor");
                }
                 if(RA2==1)
                {
                     F=2;
                    lcd(0,0x80);
                    str("2nd floor");
                    
                    
                }
                 if(RA3==1)
                {
                    F=1;
                    lcd(0,0x80);
                    str("3rd floor");
                   
                }
                 if(RB0==0)
                {
                    s=0;
                    //lcd(0,0x80);
                    //str("Ground floor");
                    //while(RB0==1); 
                }
                 if(RB1==0)
                {
                    s=1;
                    //lcd(0,0x80);
                    //str("First floor");
                    //while(RB1==1); 
                    
                }
                 if(RB2==0)
                {
                     s=2;
                    //lcd(0,0x80);
                    //string("Second floor");
                    //while(RB2==1); 
                }
                if(RB3==0)
                {
                    s=3;
                   // lcd(0,0x80);
                    //string("Third floor");
                   // while(RB3==1);  
                }
                if(F==s)
                {
                    RC0=RC1=0;
                }
                if(F>s)
                {
                    RC0=1;RC1=0;
                }
                if(F<s)
                {
                    RC0=0;RC1=1;
                }
            }
    
    return;
}
