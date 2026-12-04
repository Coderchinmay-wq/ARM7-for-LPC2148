//working 10-bit internal ADC 
//AIN4 pin is selected 
//you can change the channel by changing PINSEL1 and ADCR value	
#include <lpc214x.h>
#include <Stdio.h> 
unsigned int i;
void delay(unsigned  long int r1)
{
  	unsigned  long int r;
  	for(r=0;r<r1;r++);
}
unsigned  int adc_value=0,temp_adc=0;
char val[30]; 
void serial()
   {
   PINSEL0=0X0000005;  		//select TXD0 and RXD0 lines			
    U0LCR  = 0X83;		//enable baud rate divisor loading and //select the data format  						
    U0DLM = 0X00; 
    U0DLL = 0x61;      		//select baud rate 9600 bps
    U0LCR  = 0X03;
		}
int main()
{	    PINSEL1  = 0X00040000;       //AD0.4 pin is selected(P0.25)
       serial();	   
 while(1)
    {  	
		//CONTROL register for ADC
		AD0CR = 0x09200010;      	//command register for ADC-AD0.4
	  delay(100);
		while(!(AD0GDR) == 0x80000000);	//to check the interrupt bit
		adc_value = AD0GDR;          				//reading the ADC value
		adc_value >>=6;
		adc_value &= 0x000003ff;
 		sprintf(val,"The digital value is %x",adc_value);
  	while (val[i] != '\0')
	{
	  	while (!(U0LSR & 0x20));
	  	U0THR = val[i];
		i++;
	}
	delay(20000);
		U0THR='\t';
	  i=0;           	
	}	 
}		

