#ifndef VENTA_H
#define VENTA_H

#include <string>
#include <vector>
#include "LineaVenta.h"

using namespace std;

class Venta {
private:
	int m_numeroVenta;
	string m_emailComprador;
	string m_fecha;
	vector<LineaVenta> m_lineas;
	
public:
	Venta();
	Venta(int numeroVenta,
		  const string &emailComprador,
		  const string &fecha);
	
	int VerNumeroVenta() const;
	string VerEmailComprador() const;
	string VerFecha() const;
	const vector<LineaVenta>& VerLineas() const;
	
	void AgregarLinea(const LineaVenta &lv);
};

#endif
