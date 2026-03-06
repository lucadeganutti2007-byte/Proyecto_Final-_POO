#ifndef CARRITO_H
#define CARRITO_H

#include <vector>
#include <string>
#include "LineaVenta.h"

using namespace std;

class Carrito {
private:
	vector<LineaVenta> m_items;
	
public:
	Carrito();
	
	const vector<LineaVenta>& VerItems() const;
	
	void AgregarProducto(const string &codigo,
						 int cantidad,
						 float precioUnitario,
						 float precioCompraUnitario);
	
	void Vaciar();
};

#endif
