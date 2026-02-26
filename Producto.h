#ifndef PRODUCTO_H
#define PRODUCTO_H

#include <string>
#include <vector>

using namespace std;

class Category {
private:
	int m_id;
	string m_name;
	bool m_isActive;

public:
	Category();
	Category(int id, const string &name, bool isActive = true);

	int VerId() const;
	string VerName() const;
	bool EstaActiva() const;

	void CambiarActiva(bool activa);
};

class ProductVariant {
private:
	string m_sku;
	string m_color;
	string m_talle;
	int m_stock;
	float m_largo;
	float m_ancho;
	float m_precioVentaOverride;
	bool m_activa;

public:
	ProductVariant();
	ProductVariant(const string &sku,
				   const string &color,
				   const string &talle,
				   int stock,
				   float largo,
				   float ancho,
				   float precioVentaOverride = -1.0f,
				   bool activa = true);

	string VerSku() const;
	string VerColor() const;
	string VerTalle() const;
	int VerStock() const;
	float VerLargo() const;
	float VerAncho() const;
	float VerPrecioVentaOverride() const;
	bool TienePrecioVentaOverride() const;
	bool EstaActiva() const;

	void CambiarStock(int stock);
	void AjustarStock(int cantidad);
	void CambiarPrecioVentaOverride(float precio);
	void CambiarActiva(bool activa);

	float CalcularPrecioFinal(float precioBase) const;
};

class Producto {
private:
	string m_codigo;
	string m_nombre;
	string m_descripcion;
	string m_categoria;
	string m_tipo;
	string m_genero;
	float m_precioCompra;
	float m_precioVenta;
	bool m_activo;

	vector<ProductVariant> m_variantes;

	int BuscarIndiceVariantePorSku(const string &sku) const;
	int BuscarIndiceVariantePorColorTalle(const string &color,
										  const string &talle,
										  const string &skuIgnorar) const;

public:
	Producto();

	Producto(const string &codigo,
			 const string &nombre,
			 const string &descripcion,
			 const string &categoria,
			 const string &tipo,
			 const string &genero,
			 float precioCompra,
			 float precioVenta,
			 bool activo = true);

	// Getters
	string VerCodigo() const;
	string VerNombre() const;
	string VerDescripcion() const;
	string VerCategoria() const;
	string VerTipo() const;
	string VerGenero() const;
	float VerPrecioCompra() const;
	float VerPrecioVenta() const;
	bool EstaActivo() const;
	int VerStock() const;
	int VerStockPorSku(const string &sku) const;
	float VerPrecioFinalPorSku(const string &sku) const;
	const vector<ProductVariant>& VerVariantes() const;

	void CambiarActivo(bool activo);
	void AjustarStock(int cantidad);

	// Variantes
	bool AgregarVariante(const ProductVariant &variante);
	bool ModificarVariante(const string &sku, const ProductVariant &variante);
	bool QuitarVariante(const string &sku);
	bool AjustarStockVariante(const string &sku, int cantidad);
	bool BuscarVariante(const string &sku, ProductVariant &outVariante) const;
};

#endif
