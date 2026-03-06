#ifndef SISTEMAVENTAS_H
#define SISTEMAVENTAS_H

#include <vector>
#include <string>

#include "Usuario.h"
#include "Producto.h"
#include "Venta.h"
#include "Carrito.h"

using namespace std;

struct SalesSummary {
	int cantidadVentas;
	int cantidadLineas;
	int cantidadUnidades;
	float totalCobrado;
	float totalCosto;
	float totalGanancia;
	float promedioCobrado;
	float promedioCosto;
	float promedioGanancia;
	
	SalesSummary()
		: cantidadVentas(0),
		cantidadLineas(0),
		cantidadUnidades(0),
		totalCobrado(0.0f),
		totalCosto(0.0f),
		totalGanancia(0.0f),
		promedioCobrado(0.0f),
		promedioCosto(0.0f),
		promedioGanancia(0.0f) {
	}
};

class SistemaVentas {
private:
	vector<Usuario> m_usuarios;
	vector<Producto> m_productos;
	vector<Category> m_categorias;
	vector<Venta> m_ventas;
	
	Carrito m_carrito;
	
	int m_usuarioActual; 
	string m_emailRecuperacionPendiente;
	string m_codigoRecuperacionPendiente;
	int m_preguntaRecuperacionPendiente;
	string m_respuestaRecuperacionPendiente;
	
	int BuscarUsuarioPorEmail(const string &email) const;
	int BuscarProductoPorCodigo(const string &codigo) const;
	int BuscarProductoPorSku(const string &sku, int *idxVariante = NULL) const;
	int BuscarCategoriaPorId(int id) const;
	int BuscarCategoriaPorNombre(const string &nombre) const;
	bool HayOtroAdminDistinto(const string &email) const;
	float ObtenerPrecioCompraPorCodigo(const string &codigoProducto) const;
	bool CalcularTotalesVenta(const Venta &venta,
							  float &totalCobrado,
							  float &totalCosto,
							  float &totalGanancia) const;
	int ProximoIdCategoria() const;
	bool TienePermisoAdmin(const string &claveMaestra) const;
	
public:
	SistemaVentas();
	
	
	void CargarUsuarios();
	void GuardarUsuarios();
	
	void CargarProductos();
	void GuardarProductos();

	void CargarCategorias();
	void GuardarCategorias();
	
	void CargarVentas();
	void GuardarVentas();
	
	
	bool Login(const string &email, const string &password);
	void Logout();
	
	bool HayUsuarioLogueado() const;
	bool UsuarioActualEsAdmin() const;
	const Usuario* VerUsuarioActual() const;
	bool EsClaveMaestraValida(const string &claveMaestra) const;
	
	
	const vector<Usuario>& VerUsuarios() const;
	const vector<string>& VerPreguntasSeguridad() const;
	bool RegistrarUsuario(const string &email,
						  const string &password,
						  const string &nombre,
						  int idPreguntaSeguridad,
						  const string &respuestaSeguridad);
	bool CambiarRolAdmin(const string &email,
						 bool esAdmin,
						 const string &claveMaestra = "");
	bool SolicitarRecuperacionPassword(const string &email,
									   string &outPregunta,
									   string &outCodigoGenerado);
	bool ValidarCodigoRecuperacion(const string &email,
								   const string &codigo) const;
	bool ValidarDesafioRecuperacion(const string &email,
									const string &codigo,
									const string &respuesta) const;
	bool ConfirmarRecuperacionPassword(const string &email,
									   const string &codigo,
									   const string &respuesta,
									   const string &nuevaPassword);
	
	
	const vector<Producto>& VerProductos() const;
	const vector<Category>& VerCategorias() const;
	vector<Producto> VerProductosPorCategoria(int idCategoria) const;

	bool AgregarCategoria(const string &nombre, bool activa, const string &claveMaestra = "");
	bool CambiarActivoCategoria(int idCategoria, bool activa, const string &claveMaestra = "");
	bool EliminarCategoria(int idCategoria, const string &claveMaestra = "", int *outProductosEliminados = NULL);
	
	bool AgregarProducto(const Producto &p, const string &claveMaestra = "");   
	bool ModificarProducto(const Producto &p, const string &claveMaestra = ""); 
	bool EliminarProducto(const string &codigo, const string &claveMaestra = ""); 
	bool AgregarVarianteProducto(const string &codigoProducto,
								 const ProductVariant &variante,
								 const string &claveMaestra = "");
	bool ModificarVarianteProducto(const string &codigoProducto,
							   const string &skuActual,
							   const ProductVariant &variante,
							   const string &claveMaestra = "");
	bool EliminarVarianteProducto(const string &codigoProducto,
								  const string &sku,
								  const string &claveMaestra = "");
	bool AjustarStockVarianteProducto(const string &codigoProducto,
							  const string &sku,
							  int cantidad,
							  const string &claveMaestra = "");
	
	
	const vector<LineaVenta>& VerCarritoItems() const;
	bool AgregarAlCarrito(const string &codigoProducto,
						  const string &skuVariante,
						  int cantidad);
	
	void VaciarCarrito();
	float VerIngresoCarrito() const;
	float VerCostoCarrito() const;
	float VerGananciaCarrito() const;
	float VerTotalCarrito() const;
	float CalcularCostoLinea(const string &codigoProducto,
						 int cantidad,
						 float precioCompraUnitario = -1.0f) const;
	float CalcularGananciaLinea(const string &codigoProducto,
							int cantidad,
							float precioVentaUnitario) const;
	
	
	bool ConfirmarCompra(const string &fecha);
	bool EliminarVenta(int numeroVenta, const string &claveMaestra = "");
	
	
	const vector<Venta>& VerVentas() const;
	bool BuscarVentaPorNumero(int numeroVenta, Venta &outVenta) const;
	bool FiltrarVentas(const string &fechaHoraDesde,
					  const string &fechaHoraHasta,
					  const string &textoLibre,
					  vector<Venta> &outVentas,
					  string *error = NULL) const;
	SalesSummary CalcularResumenVentas(const vector<Venta> &ventas) const;
	
};

#endif
