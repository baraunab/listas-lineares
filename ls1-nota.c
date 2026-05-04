#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

int main (){
	char resp;
	float valor;

	struct ListaNota {
		float nota; // valor da nota
		struct ListaNota *proxNota; // ponteiro para proxima nota
	} inicio, *no;

	system("clear");
	printf("Programa para guardar notas em uma Lista Simplesmente Encadeada\n");

	inicio.proxNota = NULL; // lista vazia
	no = &inicio; // inicio da lista
	
	do {
		// aloca o espaço da lista
		no->proxNota = 
			(struct ListaNota *) malloc(sizeof(struct ListaNota)); 

		no = no->proxNota; // define no como o espaço atual sendo modificado
						   
		printf("\nDigite a nota: ");
		scanf("%f", &valor); // recebe a nota
		getchar();
		
		no->nota = valor; // armazena a nota 
		no->proxNota = NULL; // adiciona o proximo espaço da lista como nul
		printf("Deseja continuar? Sim [S] Não [N] \n> ");
		scanf("%c", &resp);
	}while(resp == 'S' || resp == 's');

	// Mostrando as notas
	no = inicio.proxNota;
	
	printf("\nLISTA DAS NOTAS\n");
	while (no){
		printf("%.1f\t", no->nota);
		no = no->proxNota;
	}

	printf("\n");

}
