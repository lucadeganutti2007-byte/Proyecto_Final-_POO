#ifndef LINEAVENTA_H
#define LINEAVENTA_H

#include <string>

using namespace std;

class LineaVenta {
private:
	string m_codigoProducto;
	int m_cantidad;
	float m_precioUnitario;
	float m_precioCompraUnitario;
	
public:
	LineaVenta();
	LineaVenta(const string &codigoProducto,
			   int cantidad,
			   float precioUnitario,
			   float precioCompraUnitario = -1.0f);
	
	string VerCodigoProducto() const;
	int VerCantidad() const;
	float VerPrecioUnitario() const;
	float VerPrecioCompraUnitario() const;
	bool TienePrecioCompraUnitario() const;
	
	float CalcularSubtotal() const;
	float CalcularSubtotalCompra() const;
};

#endif
