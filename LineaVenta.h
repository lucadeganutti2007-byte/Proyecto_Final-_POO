#ifndef LINEAVENTA_H
#define LINEAVENTA_H

#include <string>

using namespace std;

class LineaVenta {
private:
	string m_codigoProducto;
	int m_cantidad;
	float m_precioUnitario;
	
public:
	LineaVenta();
	LineaVenta(const string &codigoProducto,
			   int cantidad,
			   float precioUnitario);
	
	string VerCodigoProducto() const;
	int VerCantidad() const;
	float VerPrecioUnitario() const;
	
	float CalcularSubtotal() const;
};

#endif
