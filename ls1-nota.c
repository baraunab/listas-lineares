#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

int main (){
	setlocale(LC_ALL, "Portuguese"); // faz com que float use virgulas
	char resp;
	float valor;

	struct ListaNota {
		char matricula[11]; // matricula ligada a nota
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
				
		printf("\nMatrícula: ");
		fgets(no->matricula, 11, stdin); // recebe matricula
		no->matricula[strcspn(no->matricula, "\n")] = '\0'; // coloca fim de string no lugar do \n

		printf("\nDigite a nota: ");
		scanf("%f", &valor); // recebe a nota
		getchar();
		
		no->nota = valor; // armazena a nota 
		no->proxNota = NULL; // adiciona o proximo espaço da lista como nul
		printf("Deseja continuar? Sim [S] Não [N] \n> ");
		scanf("%c", &resp);
		getchar();
	}while(resp == 'S' || resp == 's');

	// Mostrando as notas
	no = inicio.proxNota;
	
	printf("\nLISTA DAS NOTAS\n");
	while (no){
		printf("\n* %s - %.1f", no->matricula, no->nota);
		no = no->proxNota;
	}

	printf("\n");

}
