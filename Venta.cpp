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

void Venta::AgregarLinea(const LineaVenta &lv) {
	m_lineas.push_back(lv);
}
