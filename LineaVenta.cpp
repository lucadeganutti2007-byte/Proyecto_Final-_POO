#include "LineaVenta.h"

LineaVenta::LineaVenta()
	: m_cantidad(0), m_precioUnitario(0.0f) {
}

LineaVenta::LineaVenta(const string &codigoProducto,
					   int cantidad,
					   float precioUnitario)
	: m_codigoProducto(codigoProducto),
	m_cantidad(cantidad),
	m_precioUnitario(precioUnitario) {
}

string LineaVenta::VerCodigoProducto() const {
	return m_codigoProducto;
}

int LineaVenta::VerCantidad() const {
	return m_cantidad;
}

float LineaVenta::VerPrecioUnitario() const {
	return m_precioUnitario;
}

float LineaVenta::CalcularSubtotal() const {
	return m_cantidad * m_precioUnitario;
}
