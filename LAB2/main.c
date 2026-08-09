// main.c
// Desenvolvido para a placa EK-TM4C1294XL

#include <stdint.h>
#include <stdio.h>

// Chama dos outros arquivos
void PLL_Init(void);
void SysTick_Init(void);
void SysTick_Wait1ms(uint16_t);
void SysTick_Wait1us(uint16_t);
void Teclado_Init(void);
void Tela_Init(void);
void Timer_Init(void);

char teclado_varredura(void);							
void processa_tecla(void);								
void executa_estado(void);								
void altera_angulo(uint32_t);							
void LCD_limpa(void);											
void LCD_escreve(char[]);									
uint32_t converte_angulo(char);						
void LCD_cursor(int, int);								
void enable_timer0(int);										

// Nossos 3 estados principais do projeto
typedef enum {
    IDLE,       // Parado em 90°
    POSITION,   // Vai para o ângulo que o usuário digitar no teclado
    SCAN        // Fica varrendo de 0 a 180°
} Estado;

// variáveis
volatile Estado estado = IDLE;          
volatile Estado estado_anterior = SCAN;  
volatile int angulo = 90;               
volatile int direcao_scan = 1;           
volatile char tecla_atual = 0;           
volatile char tecla_anterior = 0;        
volatile int angulo_anterior = 0;        
volatile int ms_atual = 0;               


int main(void) {
	
	// Inits na ordem certa
	PLL_Init();       // 80MHz ativado
	SysTick_Init();   // Delay ativado 
	Teclado_Init();   // Botões okays
	Tela_Init();      // Visor limpo
	Timer_Init();     // pwm
	
	// loop
	while(1)
	{
		char tecla = teclado_varredura();
	
		// Se apertou uma tecla
		if(tecla != 0 && tecla != tecla_anterior)
		{
			tecla_atual = tecla;   
			processa_tecla();
			tecla_anterior = tecla; // Trava pra não registrar a mesma tecla mil vezes num click
		}

		executa_estado();         // Roda a lógica do estado atual 

		SysTick_Wait1ms(1);       // Delay 
	}
}

// Analisa a tecla e troca de estado
void processa_tecla(void)
{
	if(tecla_atual == 'A')
			estado = SCAN;        // 'A' liga modo automático
	else if(tecla_atual >= '0' && tecla_atual <= '9')
			estado = POSITION;    // Números mandam pra posição específica
	else if(tecla_atual == '*')
			estado = IDLE;        //Reset pra 90°
}

// Máquina de Estados
void executa_estado(void)
{
	switch(estado)
	{
		// Modo Idle
		case IDLE:
			if(estado_anterior != IDLE) // Faz isso aqui só 1 vez quando entra no estado
			{
				altera_angulo(90);
				angulo_anterior = 90;
				enable_timer0(0x00); // Pausa o motor automático

				LCD_limpa();
				LCD_cursor(0,0);
				LCD_escreve("Modo Idle");

				estado_anterior = IDLE;
			}
			break;

		// Modo Position
		case POSITION:
			if(estado_anterior != POSITION)
			{
				enable_timer0(0x00); // Para automático
				
				LCD_limpa();
				LCD_cursor(0,0);
				LCD_escreve("Modo Position:");
				
				estado_anterior = POSITION;
			}
			
			// Se apertarem outro botão
			if (angulo_anterior != converte_angulo(tecla_atual))
			{
				char texto[32];
				angulo_anterior = converte_angulo(tecla_atual); 
				
				// Calculo pra mostrar na tela o microsegundo do PWM
				ms_atual = 500 + ((angulo_anterior * 2000) / 180);
				
				// print
				snprintf(texto, sizeof(texto), "Pos: %3d/%4dus", angulo_anterior, ms_atual);

				LCD_cursor(1, 0);       
				LCD_escreve(texto);

				altera_angulo(angulo_anterior);
			}
			break;

		// Modo Scan
		case SCAN:
			if(estado_anterior != SCAN)
			{
				enable_timer0(0x01);    // LIGA o Timer de 500ms (O motor ganha vida!)
				
				altera_angulo(90);
				angulo_anterior = 90;
				
				LCD_limpa();
				LCD_cursor(0,0);
				LCD_escreve("Modo SCAN");

				estado_anterior = SCAN;
			}
			
			// Fica imprimindo posição atualizada pela interrupção
			char texto[32];
			ms_atual = 500 + ((angulo_anterior * 2000) / 180); 
		
			snprintf(texto, sizeof(texto), "Pos: %3d/%4dus", angulo_anterior, ms_atual);

			LCD_cursor(1, 0);
			LCD_escreve(texto);
			break;
    }
	tecla_anterior = tecla_atual;
}

// traduzir número em grau do motor
uint32_t converte_angulo(char tecla) {
	if(tecla == '0')
		return 180;                         

	if (tecla >= '1' && tecla <= '9')
		return (tecla - '1') * 20;          

	return 90;                             
}

void mudaAngulo(int angulo) {
	angulo_anterior = angulo;
}
