#include "Carrito.h"

Carrito::Carrito()
{
}

const vector<LineaVenta>& Carrito::VerItems() const {
	return m_items;
}

void Carrito::AgregarProducto(const string &codigo,
							  int cantidad,
							  float precioUnitario,
							  float precioCompraUnitario) {
	m_items.push_back(LineaVenta(codigo, cantidad, precioUnitario, precioCompraUnitario));
}

void Carrito::Vaciar() {
	m_items.clear();
}
