#include <stdio.h>
#include "pacientes.h"
#include "medicos.h"
#include "citas.h"

void menuActores() {
	printf("\n=== SISTEMA DE CITAS MEDICAS ===\n");
	printf("1. Operador\n");
	printf("2. Medico\n");
	printf("3. Paciente\n");
	printf("4. Salir\n");
	printf("Seleccione el tipo de usuario: ");
}

void menuOperador() {
	printf("\n=== MENU OPERADOR ===\n");
	printf("1. Registrar Paciente\n");
	printf("2. Listar Pacientes\n");
	printf("3. Registrar Medico\n");
	printf("4. Listar Medicos\n");
	printf("5. Asignar Cita\n");
	printf("6. Listar Citas\n");
	printf("7. Salir\n");
	printf("Elija una opcion: ");
}

void menuMedico() {
	printf("\n=== MENU MEDICO ===\n");
	printf("1. Listar Mis Citas\n");
	printf("2. Atender Cita\n");
	printf("3. Salir\n");
	printf("Elija una opcion: ");
}

int main() {
	int actor;
	int opcion;
	
	do {
		menuActores();
		scanf("%d", &actor);
		fflush(stdin);
		
		if (actor == 1) { // OPERADOR
			do {
				menuOperador();
				scanf("%d", &opcion);
				fflush(stdin);
				
				switch (opcion) {
				case 1: registrarPaciente(); break;
				case 2: listarPacientes(); break;
				case 3: registrarMedico(); break;
				case 4: listarMedicos(); break;
				case 5: asignarCita(); break;
				case 6: listarTodasLasCitas();break;
				case 7: printf("Saliendo del modulo operador...\n"); break;
				default: printf("Opcion incorrecta.\n");
				}
			} while (opcion != 8);
		}
		
		else if (actor == 2) {   // MEDICO
			int opcionMedico;
			int codigoMedico;
			
			printf("\nIngrese su codigo de medico: ");
			scanf("%d", &codigoMedico);
			fflush(stdin);
			
			do {
				printf("\n=== MENU MEDICO ===\n");
				printf("1. Listar citas\n");
				printf("2. Salir\n");
				printf("Seleccione una opcion: ");
				scanf("%d", &opcionMedico);
				fflush(stdin);
				
				switch (opcionMedico) {
				case 1:
					listarYGestionarCitasMedico(codigoMedico);
					break;
					
				case 2:
					printf("Saliendo del modulo medico...\n");
					break;
					
				default:
					printf("Opcion incorrecta.\n");
				}
				
			} while (opcionMedico != 2);
		}
		
		else if (actor == 3) {   // PACIENTE
			menuPaciente();
		}
		
		else if (actor == 4) {
			printf("Saliendo del sistema...\n");
		}
		
		else {
			printf("Opcion incorrecta.\n");
		}
		
	} while (actor != 4);
	
	return 0;
} 
