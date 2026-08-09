// teclado.c
// Desenvolvido para a placa EK-TM4C1294XL

#include <stdint.h>
#include "tm4c1294ncpdt.h"

void SysTick_Wait1us(uint32_t delay);

#define GPIO_PORTM  (0x0800) //bit 11
#define GPIO_PORTL  (0x0400) //bit 10

// Mapa dos Pinos Utilizados
#define LINHA0     (1<<0)   // PL0
#define LINHA1     (1<<1)   // PL1
#define LINHA2     (1<<2)   // PL2
#define LINHA3     (1<<3)   // PL3

#define COLUNA0    (1<<4)   // PM4
#define COLUNA1    (1<<5)   // PM5
#define COLUNA2    (1<<6)   // PM6
#define COLUNA3    (1<<7)   // PM7

#define LINHAS	(LINHA0 | LINHA1 | LINHA2 | LINHA3)
#define COLUNAS	(COLUNA0 | COLUNA1 | COLUNA2 | COLUNA3)

// Mapa do Teclado Matricial
const char teclado[4][4] =
{
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

void Teclado_Init(void)
{
	//1a. Ativar o clock para a porta setando o bit correspondente no registrador RCGCGPIO
	SYSCTL_RCGCGPIO_R = (GPIO_PORTM | GPIO_PORTL);
	//1b.   após isso verificar no PRGPIO se a porta está pronta para uso.
  while((SYSCTL_PRGPIO_R & (GPIO_PORTM | GPIO_PORTL) ) != (GPIO_PORTM | GPIO_PORTL) ){};
	
	// 2. Limpar o AMSEL para desabilitar a analógica
	GPIO_PORTM_AMSEL_R = 0x00;
	GPIO_PORTL_AMSEL_R = 0x00;
		
	// 3. Limpar PCTL para selecionar o GPIO
	GPIO_PORTM_PCTL_R = 0x00;
	GPIO_PORTL_PCTL_R = 0x00;

	// 4. DIR para 0 se for entrada, 1 se for saída
		// Configurar todos como entrada pela questão da alta impedancia
	GPIO_PORTM_DIR_R &= ~COLUNAS;					//0000 ####
	GPIO_PORTL_DIR_R &= ~LINHAS; 					//#### 0000
		
	// 5. Limpar os bits AFSEL para 0 para selecionar GPIO sem função alternativa	
	GPIO_PORTM_AFSEL_R = 0x00;
	GPIO_PORTL_AFSEL_R = 0x00; 
		
	// 6. Setar os bits de DEN para habilitar I/O digital	
	GPIO_PORTM_DEN_R |= 0xF0;   			//PM4-7
	GPIO_PORTL_DEN_R |= 0x0F; 		   	//PL0-3
	
	// 7. Habilitar resistor de pull-up interno, setar PUR para 1
	
	GPIO_PORTM_PUR_R |= 0xF0;   //PM4-7	
	GPIO_PORTL_PUR_R |= 0x0F;   //PL0-3	
}

char teclado_varredura(void)
{
    int linha, coluna;

    for(coluna = 0; coluna < 4; coluna++)
    {
        // PM4-7 tudo entrada
        GPIO_PORTM_DIR_R &= ~0xF0;

        // habilita somente a coluna atual como saída
        GPIO_PORTM_DIR_R |= (1 << (coluna + 4));

        // coloca a coluna atual em LOW
        GPIO_PORTM_DATA_R &= ~(1 << (coluna + 4));

        // pequeno atraso
        SysTick_Wait1us(5);

        // lê linhas
        int leitura = GPIO_PORTL_DATA_R & 0x0F;

        for(linha = 0; linha < 4; linha++)
        {
            // linha foi puxada para LOW
            if(!(leitura & (1 << linha)))
            {
                return teclado[linha][coluna];
            }
        }
    }
		
		return 0;
}
