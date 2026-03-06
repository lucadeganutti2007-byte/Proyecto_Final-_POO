#include "LineaVenta.h"

LineaVenta::LineaVenta()
	: m_cantidad(0), m_precioUnitario(0.0f), m_precioCompraUnitario(-1.0f) {
}

LineaVenta::LineaVenta(const string &codigoProducto,
					   int cantidad,
					   float precioUnitario,
					   float precioCompraUnitario)
	: m_codigoProducto(codigoProducto),
	m_cantidad(cantidad),
	m_precioUnitario(precioUnitario),
	m_precioCompraUnitario(precioCompraUnitario) {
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

float LineaVenta::VerPrecioCompraUnitario() const {
	return m_precioCompraUnitario;
}

bool LineaVenta::TienePrecioCompraUnitario() const {
	return m_precioCompraUnitario >= 0.0f;
}

float LineaVenta::CalcularSubtotal() const {
	return m_cantidad * m_precioUnitario;
}

float LineaVenta::CalcularSubtotalCompra() const {
	if (!TienePrecioCompraUnitario()) return 0.0f;
	return m_cantidad * m_precioCompraUnitario;
}
