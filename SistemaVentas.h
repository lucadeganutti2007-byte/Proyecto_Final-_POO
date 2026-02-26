#ifndef SISTEMAVENTAS_H
#define SISTEMAVENTAS_H

#include <vector>
#include <string>

#include "Usuario.h"
#include "Producto.h"
#include "Venta.h"
#include "Carrito.h"

using namespace std;

class SistemaVentas {
private:
	vector<Usuario> m_usuarios;
	vector<Producto> m_productos;
	vector<Category> m_categorias;
	vector<Venta> m_ventas;
	
	Carrito m_carrito;
	
	int m_usuarioActual; // -1 si no hay usuario logueado
	
	int BuscarUsuarioPorEmail(const string &email) const;
	int BuscarProductoPorCodigo(const string &codigo) const;
	int BuscarProductoPorSku(const string &sku, int *idxVariante = NULL) const;
	int BuscarCategoriaPorId(int id) const;
	int BuscarCategoriaPorNombre(const string &nombre) const;
	float ObtenerPrecioCompraPorCodigo(const string &codigoProducto) const;
	int ProximoIdCategoria() const;
	
public:
	SistemaVentas();
	
	// Carga/guardado (texto)
	void CargarUsuarios();
	void GuardarUsuarios();
	
	void CargarProductos();
	void GuardarProductos();

	void CargarCategorias();
	void GuardarCategorias();
	
	void CargarVentas();
	void GuardarVentas();
	
	// Sesion
	bool Login(const string &email, const string &password);
	void Logout();
	
	bool HayUsuarioLogueado() const;
	bool UsuarioActualEsAdmin() const;
	Usuario VerUsuarioActual() const;
	
	// Usuarios
	bool RegistrarUsuario(const string &email,
						  const string &password,
						  const string &nombre);
	
	// Productos
	const vector<Producto>& VerProductos() const;
	const vector<Category>& VerCategorias() const;

	bool AgregarCategoria(const string &nombre, bool activa);
	bool CambiarActivoCategoria(int idCategoria, bool activa);
	bool EliminarCategoria(int idCategoria);
	
	bool AgregarProducto(const Producto &p);   // admin
	bool ModificarProducto(const Producto &p); // admin
	bool EliminarProducto(const string &codigo); //admin
	bool AgregarVarianteProducto(const string &codigoProducto, const ProductVariant &variante);
	bool ModificarVarianteProducto(const string &codigoProducto,
							   const string &skuActual,
							   const ProductVariant &variante);
	bool EliminarVarianteProducto(const string &codigoProducto, const string &sku);
	bool AjustarStockVarianteProducto(const string &codigoProducto,
							  const string &sku,
							  int cantidad);
	
	// Ticket en armado (carrito)
	const vector<LineaVenta>& VerCarritoItems() const;
	bool AgregarAlCarrito(const string &codigoProducto,
						  const string &skuVariante,
						  int cantidad);
	
	void VaciarCarrito();
	float VerTotalCarrito() const;
	float CalcularGananciaLinea(const string &codigoProducto,
							int cantidad,
							float precioVentaUnitario) const;
	
	// Confirmacion de registro de venta
	bool ConfirmarCompra(const string &fecha);
	bool EliminarVenta(int numeroVenta);
	
	bool RecuperarPassword(const string &email,
						   const string &codigo,
						   const string &nuevaPassword);
	
};

#endif
