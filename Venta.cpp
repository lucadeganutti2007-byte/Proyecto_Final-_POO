#include "Venta.h"

Venta::Venta()
	: m_numeroVenta(0) {
}

Venta::Venta(int numeroVenta,
			 const string &emailComprador,
			 const string &fecha)
	: m_numeroVenta(numeroVenta),
	m_emailComprador(emailComprador),
	m_fecha(fecha) {
}

int Venta::VerNumeroVenta() const {
	return m_numeroVenta;
}

string Venta::VerEmailComprador() const {
	return m_emailComprador;
}

string Venta::VerFecha() const {
	return m_fecha;
}

const vector<LineaVenta>& Venta::VerLineas() const {
	return m_lineas;
}

int Venta::ContarLineas() const {
	return static_cast<int>(m_lineas.size());
}

int Venta::ContarUnidades() const {
	int total = 0;
	for (size_t i = 0; i < m_lineas.size(); ++i) {
		total += m_lineas[i].VerCantidad();
	}
	return total;
}

float Venta::CalcularIngresoTotal() const {
	float total = 0.0f;
	for (size_t i = 0; i < m_lineas.size(); ++i) {
		total += m_lineas[i].CalcularSubtotal();
	}
	return total;
}

float Venta::CalcularCostoTotal() const {
	float total = 0.0f;
	for (size_t i = 0; i < m_lineas.size(); ++i) {
		total += m_lineas[i].CalcularSubtotalCompra();
	}
	return total;
}

float Venta::CalcularGananciaTotal() const {
	return CalcularIngresoTotal() - CalcularCostoTotal();
}

void Venta::AgregarLinea(const LineaVenta &lv) {
	m_lineas.push_back(lv);
}
