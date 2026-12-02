
	/*
	 EXAMEN FINAL - CÁTEDRA TÉCNICAS DE DESARROLLO -
	 Código Monolítico Base para Refactorizar
	*/
	
#include <stdio.h>
#include <stdlib.h>
	
	struct Boveda {
	int id;
	double saldo;
	double* hist;
	int cant;
	int max;
};

void OperarBoveda(struct Boveda* b, int op, double a, double c) {
	if (op == 1) {
		b->id = (int)a;
		b->saldo = c;
		b->cant = 0;
		b->max = 4;
		b->hist = (double*)malloc(b->max * sizeof(double));
		if (b->hist == NULL) {
			printf("Error fatal de memoria!\n");
			exit(1);
		}
		printf("Boveda %d iniciada con saldo %.2f\n", b->id, b->saldo);
	} else if (op == 2) {
		if (b->cant < b->max && b->saldo >= a) {
			b->saldo -= a;
			b->hist[b->cant] = -a;
			b->cant++;
			printf("Extraccion OK. Saldo: %.2f\n", b->saldo);
		} else {
			printf("Error: Sin saldo o historial lleno!\n");
		}
	} else if (op == 3) {
		int est = 0;
		if (a <= 0.0) {
			est = -1;
		} else if (a >= 100.0) {
			if (a <= 50000.0) {
				est = 1;
			}
		}
		printf("Estado riesgo: %d\n", est);
	}
}

int main() {
	struct Boveda b1;
	int opcion = 0;
	double monto = 0.0;
	
	OperarBoveda(&b1, 1, 101, 10000.0);
	
	do {
		printf("\n=== BOVEDA #%d | Saldo: $%.2f | Movs: %d/%d ===\n", b1.id, b1.saldo, b1.cant, b1.max);
		printf("1. Extraer Monto\n");
		printf("2. Evaluar Riesgo de Monto\n");
		printf("0. Salir\n");
		printf("Opcion: ");
		scanf("%d", &opcion);
		
		if (opcion == 1 || opcion == 2) {
			printf("Ingrese monto: ");
			scanf("%lf", &monto);
			OperarBoveda(&b1, opcion + 1, monto, 0.0);
		} else if (opcion != 0) {
			printf("Opcion invalida.\n");
		}
	} while (opcion != 0);
	
	return 0;
}
