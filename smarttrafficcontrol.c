/*
 * File:   smarttrafficcontrol.c
 * Author: Asus
 *
 * Created on 24 July, 2025, 6:55 AM
 */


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

#include <xc.h>
int count,countint=0;
unsigned int interruptflag=0;
char n[10]={0x3f,0x06,0x5B,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};
char v[30]={"VEHICLES STOP"};
char v1[30]={"VEHICLES WAIT"};
char v2[30]={"VEHICLES GO"};
char p[30]={"PEDESTRIANS CROSS"};
char p1[30]={"PEDESTRIANS WAIT"};
char p2[30]={"VEHICLES PASSING"};
char p3[30]="PLEASE WAIT";

void delay(unsigned int a)
{
    while(a--);
}
void enable()
{
    RE1=1;
    delay(50);
    RE1=0;
    delay(50);
}
void preset(char rs,char val)
{
    RE0=rs;
    PORTD=val;
    enable();
}
void display(char *x)
{
    for(int i=0;x[i]!='\0';i++)
    {
        preset(1,x[i]);
    }
}
void timer(int t)
{
  count=t*4;
  while(count)
  {
      if(TMR1IF==1)
      {
      count--;
      TMR1IF=0;
      TMR1=2958;
      }
              
  }
}
void countdown()
{
    for(int i=25;i>=0;i--)
    {
        
          RA6=0;RA7=1;
          PORTC=n[i/10];
          delay(30000);
          RA7=0;RA6=1;
          PORTC=n[i%10];
          delay(20000);
        
    }

    
}
void __interrupt()ntr()
{
    if(INTF==1)
    {
            countint++;
            if(countint==1)
            {
            RA0=1;RA3=1;
            RA5=RA4=RA1=RA2=0;
            preset(0,0x01);
            preset(0,0x80);
            display(v);
            preset(0,0xc0);
            display(p); 
            
            countdown();
            RA0=0;RA3=0;
            }
           
       if(countint==2)
    {
      preset(0,0x01);
      preset(0,0x80);
      display(p2);
      preset(0,0xc0);
      display(p3);
      timer(10);  
      countint=0;
      
    }
            INTF=0;
    }
    
    

}

void polling()
{
        RA0=1;//RA3=1;
        preset(0,0x80);
        display(v);
        timer(5);
        RA0=0;//RA3=0;
        RA1=1;//RA4=1;
        preset(0,0x01);
        preset(0,0x80);
        display(v1);
        timer(2);
        RA1=0;//RA4=0;
        RA2=1;//RA5=1;
        preset(0,0x01);
        preset(0,0x80);
        display(v2);
        timer(5);
        RA2=0;//RA5=0; 
}


void main(void)
{
    PORTA=PORTB=PORTC=0x00;
    PORTD=0x00;
    PORTE=0X00;
    TRISB=0X01;
    TRISA=TRISC=TRISD=TRISE=0X00;
    ANSEL=ANSELH=0X00;
    T1CON=0X21;
    TMR1=2958;
    INTCON=0X90;
    preset(0,0x38);
    preset(0,0x0e);
    preset(0,0x80);
    while(1)
    {
        
       polling(); 
       
     

    }
}