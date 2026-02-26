#include "Producto.h"
#include <cctype>

static string SanitizarSkuToken(const string &valor, const string &fallback) {
	string out = "";
	for (size_t i = 0; i < valor.size(); ++i) {
		unsigned char c = static_cast<unsigned char>(valor[i]);
		if (isalnum(c)) {
			out += static_cast<char>(toupper(c));
		}
	}
	if (out.size() == 0) {
		return fallback;
	}
	return out;
}

static string ConstruirSku(const string &codigo, const string &color, const string &talle) {
	string cod = SanitizarSkuToken(codigo, "PRD");
	string col = SanitizarSkuToken(color, "NA");
	string tal = SanitizarSkuToken(talle, "UNI");
	return cod + "-" + col + "-" + tal;
}

// =====================
// Category
// =====================

Category::Category()
	: m_id(0), m_name(""), m_isActive(true) {
}

Category::Category(int id, const string &name, bool isActive)
	: m_id(id), m_name(name), m_isActive(isActive) {
}

int Category::VerId() const { return m_id; }
string Category::VerName() const { return m_name; }
bool Category::EstaActiva() const { return m_isActive; }

void Category::CambiarActiva(bool activa) { m_isActive = activa; }

// =====================
// ProductVariant
// =====================

ProductVariant::ProductVariant()
	: m_sku(""),
	m_color(""),
	m_talle(""),
	m_stock(0),
	m_largo(0.0f),
	m_ancho(0.0f),
	m_precioVentaOverride(-1.0f),
	m_activa(true) {
}

ProductVariant::ProductVariant(const string &sku,
							   const string &color,
							   const string &talle,
							   int stock,
							   float largo,
							   float ancho,
							   float precioVentaOverride,
							   bool activa)
	: m_sku(sku),
	m_color(color),
	m_talle(talle),
	m_stock(stock < 0 ? 0 : stock),
	m_largo(largo),
	m_ancho(ancho),
	m_precioVentaOverride(precioVentaOverride),
	m_activa(activa) {
}

string ProductVariant::VerSku() const { return m_sku; }
string ProductVariant::VerColor() const { return m_color; }
string ProductVariant::VerTalle() const { return m_talle; }
int ProductVariant::VerStock() const { return m_stock; }
float ProductVariant::VerLargo() const { return m_largo; }
float ProductVariant::VerAncho() const { return m_ancho; }
float ProductVariant::VerPrecioVentaOverride() const { return m_precioVentaOverride; }
bool ProductVariant::TienePrecioVentaOverride() const { return m_precioVentaOverride >= 0.0f; }
bool ProductVariant::EstaActiva() const { return m_activa; }

void ProductVariant::CambiarStock(int stock) { m_stock = (stock < 0 ? 0 : stock); }
void ProductVariant::AjustarStock(int cantidad) {
	int nuevo = m_stock + cantidad;
	if (nuevo < 0) nuevo = 0;
	m_stock = nuevo;
}
void ProductVariant::CambiarPrecioVentaOverride(float precio) { m_precioVentaOverride = precio; }
void ProductVariant::CambiarActiva(bool activa) { m_activa = activa; }

float ProductVariant::CalcularPrecioFinal(float precioBase) const {
	return TienePrecioVentaOverride() ? m_precioVentaOverride : precioBase;
}

// =====================
// Producto
// =====================

Producto::Producto()
	: m_codigo(""),
	m_nombre(""),
	m_descripcion(""),
	m_categoria(""),
	m_tipo(""),
	m_genero(""),
	m_precioCompra(0.0f),
	m_precioVenta(0.0f),
	m_activo(true) {
}

Producto::Producto(const string &codigo,
				   const string &nombre,
				   const string &descripcion,
				   const string &categoria,
				   const string &tipo,
				   const string &genero,
				   float precioCompra,
				   float precioVenta,
				   bool activo)
	: m_codigo(codigo),
	m_nombre(nombre),
	m_descripcion(descripcion),
	m_categoria(categoria),
	m_tipo(tipo),
	m_genero(genero),
	m_precioCompra(precioCompra),
	m_precioVenta(precioVenta),
	m_activo(activo) {
}

int Producto::BuscarIndiceVariantePorSku(const string &sku) const {
	for (size_t i = 0; i < m_variantes.size(); ++i) {
		if (m_variantes[i].VerSku() == sku) {
			return static_cast<int>(i);
		}
	}
	return -1;
}

int Producto::BuscarIndiceVariantePorColorTalle(const string &color,
												const string &talle,
												const string &skuIgnorar) const {
	for (size_t i = 0; i < m_variantes.size(); ++i) {
		if (m_variantes[i].VerSku() == skuIgnorar) continue;
		if (m_variantes[i].VerColor() == color && m_variantes[i].VerTalle() == talle) {
			return static_cast<int>(i);
		}
	}
	return -1;
}

// Getters
string Producto::VerCodigo() const { return m_codigo; }
string Producto::VerNombre() const { return m_nombre; }
string Producto::VerDescripcion() const { return m_descripcion; }
string Producto::VerCategoria() const { return m_categoria; }
string Producto::VerTipo() const { return m_tipo; }
string Producto::VerGenero() const { return m_genero; }
float Producto::VerPrecioCompra() const { return m_precioCompra; }
float Producto::VerPrecioVenta() const { return m_precioVenta; }
bool Producto::EstaActivo() const { return m_activo; }

int Producto::VerStock() const {
	int total = 0;
	for (size_t i = 0; i < m_variantes.size(); ++i) {
		if (!m_variantes[i].EstaActiva()) continue;
		total += m_variantes[i].VerStock();
	}
	return total;
}

int Producto::VerStockPorSku(const string &sku) const {
	int idx = BuscarIndiceVariantePorSku(sku);
	if (idx == -1) return 0;
	if (!m_variantes[(size_t)idx].EstaActiva()) return 0;
	return m_variantes[(size_t)idx].VerStock();
}

float Producto::VerPrecioFinalPorSku(const string &sku) const {
	int idx = BuscarIndiceVariantePorSku(sku);
	if (idx == -1) return m_precioVenta;
	if (!m_variantes[(size_t)idx].EstaActiva()) return m_precioVenta;
	return m_variantes[(size_t)idx].CalcularPrecioFinal(m_precioVenta);
}

const vector<ProductVariant>& Producto::VerVariantes() const {
	return m_variantes;
}

void Producto::CambiarActivo(bool activo) {
	m_activo = activo;
}

void Producto::AjustarStock(int cantidad) {
	if (m_variantes.size() == 0) {
		if (cantidad <= 0) return;
		ProductVariant base(
			ConstruirSku(m_codigo, "UNICO", "UNICO"),
			"UNICO",
			"UNICO",
			cantidad,
			0.0f,
			0.0f
		);
		m_variantes.push_back(base);
		return;
	}
	m_variantes[0].AjustarStock(cantidad);
}

bool Producto::AgregarVariante(const ProductVariant &variante) {
	if (variante.VerSku().size() == 0) return false;
	if (BuscarIndiceVariantePorSku(variante.VerSku()) != -1) return false;
	if (BuscarIndiceVariantePorColorTalle(variante.VerColor(), variante.VerTalle(), "") != -1) return false;
	m_variantes.push_back(variante);
	return true;
}

bool Producto::ModificarVariante(const string &sku, const ProductVariant &variante) {
	int idx = BuscarIndiceVariantePorSku(sku);
	if (idx == -1) return false;
	
	if (variante.VerSku().size() == 0) return false;
	
	int idxSkuNuevo = BuscarIndiceVariantePorSku(variante.VerSku());
	if (idxSkuNuevo != -1 && idxSkuNuevo != idx) return false;
	
	if (BuscarIndiceVariantePorColorTalle(variante.VerColor(),
										  variante.VerTalle(),
										  sku) != -1) {
		return false;
	}
	
	ProductVariant copia = variante;
	if (copia.VerStock() < 0) {
		copia.CambiarStock(0);
	}
	m_variantes[(size_t)idx] = copia;
	return true;
}

bool Producto::QuitarVariante(const string &sku) {
	int idx = BuscarIndiceVariantePorSku(sku);
	if (idx == -1) return false;
	m_variantes.erase(m_variantes.begin() + idx);
	return true;
}

bool Producto::AjustarStockVariante(const string &sku, int cantidad) {
	int idx = BuscarIndiceVariantePorSku(sku);
	if (idx == -1) return false;
	m_variantes[(size_t)idx].AjustarStock(cantidad);
	return true;
}

bool Producto::BuscarVariante(const string &sku, ProductVariant &outVariante) const {
	int idx = BuscarIndiceVariantePorSku(sku);
	if (idx == -1) return false;
	outVariante = m_variantes[(size_t)idx];
	return true;
}
