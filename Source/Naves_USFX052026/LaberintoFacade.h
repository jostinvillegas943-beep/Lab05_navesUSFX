#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LaberintoFacade.generated.h"

// Estructura de Nodo Genérico (Template)
template <typename T>
class Nodo
{
public:
	T Dato;
	Nodo<T>* Siguiente;

	Nodo(T Valor)
	{
		Dato = Valor;
		Siguiente = nullptr;
	}
};

// Estructura de Datos Personalizada: Lista Simplemente Enlazada Genérica (Template)
template <typename T>
class TLista
{
public:
	Nodo<T>* Cabeza;

	TLista()
	{
		Cabeza = nullptr;
	}

	void Agregar(T Valor)
	{
		Nodo<T>* Nuevo = new Nodo<T>(Valor);

		if (!Cabeza)
		{
			Cabeza = Nuevo;
			return;
		}

		Nodo<T>* Aux = Cabeza;
		while (Aux->Siguiente)
		{
			Aux = Aux->Siguiente;
		}
		Aux->Siguiente = Nuevo;
	}

	~TLista()
	{
		Nodo<T>* Actual = Cabeza;
		while (Actual)
		{
			Nodo<T>* SiguienteNodo = Actual->Siguiente;
			delete Actual;
			Actual = SiguienteNodo;
		}
	}
};

UCLASS()
class NAVES_USFX052026_API ALaberintoFacade : public AActor
{
	GENERATED_BODY()

public:
	ALaberintoFacade();

	// Método principal de la Fachada para construir todo el escenario
	void GenerarLaberintoYEnemigos();

private:
	TLista<FVector> ListaBloques;
};