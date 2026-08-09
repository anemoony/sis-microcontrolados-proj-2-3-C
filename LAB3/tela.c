// tela.c
// Desenvolvido para a placa EK-TM4C1294XL

#include <stdint.h>
#include "tm4c1294ncpdt.h"

void SysTick_Wait1us(uint32_t delay);
void SysTick_Wait1ms(uint32_t delay);
void LCD_comando(uint8_t);
void PortK_Output(uint32_t);

#define GPIO_PORTM  (0x0800) //bit 11
#define GPIO_PORTK  (0x0200) //bit 9

void Tela_Init(void)
{
	//1a. Ativar o clock para a porta setando o bit correspondente no registrador RCGCGPIO
	SYSCTL_RCGCGPIO_R |= (GPIO_PORTM | GPIO_PORTK);
	//1b.   após isso verificar no PRGPIO se a porta está pronta para uso.
  while((SYSCTL_PRGPIO_R & (GPIO_PORTM | GPIO_PORTK) ) != (GPIO_PORTM | GPIO_PORTK) ){};
	
	// 2. Limpar o AMSEL para desabilitar a analógica
	GPIO_PORTM_AMSEL_R = 0x00;
	GPIO_PORTK_AMSEL_R = 0x00;
		
	// 3. Limpar PCTL para selecionar o GPIO
	GPIO_PORTM_PCTL_R = 0x00;
	GPIO_PORTK_PCTL_R = 0x00;

	// 4. DIR para 0 se for entrada, 1 se for saída
	GPIO_PORTM_DIR_R |= 0x07;					//0000 0111
	GPIO_PORTK_DIR_R |= 0xFF; 					//1111 1111
		
	// 5. Limpar os bits AFSEL para 0 para selecionar GPIO sem função alternativa	
	GPIO_PORTM_AFSEL_R = 0x00;
	GPIO_PORTK_AFSEL_R = 0x00; 
		
	// 6. Setar os bits de DEN para habilitar I/O digital	
	GPIO_PORTM_DEN_R |= 0x07;   			//PM0-2
	GPIO_PORTK_DEN_R |= 0xFF; 		   	//PK0-7
	
	// 7. Habilitar resistor de pull-up interno, setar PUR para 1
	// GPIO_PORTJ_AHB_PUR_R = 0x03;   //Bit0 e bit1
	
	SysTick_Wait1ms(40);

	LCD_comando(0x38); // 8 bits, 2 linhas
	LCD_comando(0x0C); // display ON
	LCD_comando(0x01); // clear
	LCD_comando(0x06); // incrementa cursor
}	

void PortM_Output(uint32_t valor)
{
	uint32_t temp;
	//vamos zerar somente os bits menos significativos
	temp = GPIO_PORTM_DATA_R & 0xF8;
	//agora vamos fazer o OR com o valor recebido na função
	temp = temp | valor;
	GPIO_PORTM_DATA_R = temp; 
}

void PortK_Output(uint32_t valor)
{
	GPIO_PORTK_DATA_R = valor; 
}

void LCD_enable(uint32_t controle)
{
	PortM_Output(0x4 | controle);				// EN/RW/RS - 1/#/#
	SysTick_Wait1us(50);
	
	PortM_Output(controle);							// EN/RW/RS - 0/#/#
}

void LCD_comando(uint8_t cmd)
{
    PortK_Output(cmd);
    LCD_enable(0x0);   	// RS=0
}

void LCD_caractere(uint8_t c)
{
	PortK_Output(c);
  LCD_enable(0x1);   		// RS=1
}

void LCD_escreve(char texto[])
{
	int i = 0;
	
	while(texto[i] != '\0')
  {
		LCD_caractere(texto[i]);
		i++;
	}
}

void LCD_limpa(void)
{
    LCD_comando(0x01);
    SysTick_Wait1ms(3);
}

void LCD_cursor(int linha, int coluna)
{
    uint8_t endereco;

    if(linha == 0)
    {
        endereco = 0x00 + coluna;
    }
    else
    {
        endereco = 0x40 + coluna;
    }

    LCD_comando(0x80 | endereco);
}


