#include "SistemaVentas.h"
#include <fstream>
#include <sstream>
#include <cstdlib> // atoi, atof
#include <cctype>

// =====================
// Helpers locales (solo para este .cpp)
// =====================

static vector<string> SepararPorDelimitador(const string &texto, char delim) {
	vector<string> v;
	string item;
	stringstream ss(texto);
	while (getline(ss, item, delim)) {
		v.push_back(item);
	}
	if (texto.size() > 0 && texto[texto.size() - 1] == delim) {
		v.push_back("");
	}
	return v;
}

static int ToInt(const string &s) {
	return atoi(s.c_str());
}

static float ToFloat(const string &s) {
	return static_cast<float>(atof(s.c_str()));
}

static bool EsBool01(const string &s) {
	return s == "0" || s == "1";
}

static int ProximoNumeroVenta(const vector<Venta> &ventas) {
	int maxNumero = 0;
	for (size_t i = 0; i < ventas.size(); ++i) {
		if (ventas[i].VerNumeroVenta() > maxNumero) {
			maxNumero = ventas[i].VerNumeroVenta();
		}
	}
	return maxNumero + 1;
}

static string Recortar(const string &s) {
	size_t ini = 0;
	while (ini < s.size() && isspace(static_cast<unsigned char>(s[ini]))) {
		++ini;
	}
	size_t fin = s.size();
	while (fin > ini && isspace(static_cast<unsigned char>(s[fin - 1]))) {
		--fin;
	}
	return s.substr(ini, fin - ini);
}

static string Minusculas(const string &s) {
	string out = s;
	for (size_t i = 0; i < out.size(); ++i) {
		out[i] = static_cast<char>(tolower(static_cast<unsigned char>(out[i])));
	}
	return out;
}

static string NormalizarNombreCategoria(const string &s) {
	return Minusculas(Recortar(s));
}

// =====================
// Constructor
// =====================

SistemaVentas::SistemaVentas()
	: m_usuarios(),
	m_productos(),
	m_categorias(),
	m_ventas(),
	m_carrito(),
	m_usuarioActual(-1) {
}

// =====================
// Metodos privados
// =====================

int SistemaVentas::BuscarUsuarioPorEmail(const string &email) const {
	for (size_t i = 0; i < m_usuarios.size(); ++i) {
		if (m_usuarios[i].VerEmail() == email) {
			return static_cast<int>(i);
		}
	}
	return -1;
}

int SistemaVentas::BuscarProductoPorCodigo(const string &codigo) const {
	for (size_t i = 0; i < m_productos.size(); ++i) {
		if (m_productos[i].VerCodigo() == codigo) {
			return static_cast<int>(i);
		}
	}
	return -1;
}

int SistemaVentas::BuscarProductoPorSku(const string &sku, int *idxVariante) const {
	for (size_t i = 0; i < m_productos.size(); ++i) {
		const vector<ProductVariant> &vars = m_productos[i].VerVariantes();
		for (size_t j = 0; j < vars.size(); ++j) {
			if (vars[j].VerSku() == sku) {
				if (idxVariante != NULL) {
					*idxVariante = static_cast<int>(j);
				}
				return static_cast<int>(i);
			}
		}
	}
	return -1;
}

int SistemaVentas::BuscarCategoriaPorId(int id) const {
	for (size_t i = 0; i < m_categorias.size(); ++i) {
		if (m_categorias[i].VerId() == id) {
			return static_cast<int>(i);
		}
	}
	return -1;
}

int SistemaVentas::BuscarCategoriaPorNombre(const string &nombre) const {
	string buscado = NormalizarNombreCategoria(nombre);
	if (buscado.size() == 0) return -1;
	
	for (size_t i = 0; i < m_categorias.size(); ++i) {
		if (NormalizarNombreCategoria(m_categorias[i].VerName()) == buscado) {
			return static_cast<int>(i);
		}
	}
	return -1;
}

int SistemaVentas::ProximoIdCategoria() const {
	int maxId = 0;
	for (size_t i = 0; i < m_categorias.size(); ++i) {
		if (m_categorias[i].VerId() > maxId) {
			maxId = m_categorias[i].VerId();
		}
	}
	return maxId + 1;
}

float SistemaVentas::ObtenerPrecioCompraPorCodigo(const string &codigoProducto) const {
	int idx = BuscarProductoPorCodigo(codigoProducto);
	if (idx != -1) {
		return m_productos[(size_t)idx].VerPrecioCompra();
	}
	
	idx = BuscarProductoPorSku(codigoProducto, NULL);
	if (idx != -1) {
		return m_productos[(size_t)idx].VerPrecioCompra();
	}
	
	return 0.0f;
}

// =====================
// Carga / Guardado (TEXTO)
// =====================

// usuarios.txt: email;password;nombre;admin(0/1)
void SistemaVentas::CargarUsuarios() {
	m_usuarios.clear();
	
	ifstream f("usuarios.txt");
	if (!f.is_open()) {
		return;
	}
	
	string linea;
	while (getline(f, linea)) {
		if (linea.size() == 0) continue;
		
		vector<string> campos = SepararPorDelimitador(linea, ';');
		if (campos.size() < 4) continue;
		
		bool esAdmin = (campos[3] == "1");
		Usuario u(campos[0], campos[1], campos[2], esAdmin);
		m_usuarios.push_back(u);
	}
	
	f.close();
}

void SistemaVentas::GuardarUsuarios() {
	ofstream f("usuarios.txt");
	if (!f.is_open()) {
		return;
	}
	
	for (size_t i = 0; i < m_usuarios.size(); ++i) {
		f << m_usuarios[i].VerEmail() << ";"
			<< m_usuarios[i].VerPassword() << ";"
			<< m_usuarios[i].VerNombre() << ";"
			<< (m_usuarios[i].EsAdmin() ? 1 : 0)
			<< "\n";
	}
	
	f.close();
}

// productos.txt (nuevo):
// codigo;nombre;descripcion;categoria;tipo;genero;precioCompra;basePrecioVenta;activo;variantes
// variantes: sku,color,talle,stock,largo,ancho,precioOverride,activa|...
// compatibilidad legacy:
// codigo;nombre;descripcion;tipo;genero;color;talle;ancho;largo;precioCompra;precioVenta;stock[;columnaExtraLegacy]
void SistemaVentas::CargarProductos() {
	m_productos.clear();
	
	ifstream f("productos.txt");
	if (!f.is_open()) {
		return;
	}
	
	string linea;
	while (getline(f, linea)) {
		if (linea.size() == 0) continue;
		
		vector<string> campos = SepararPorDelimitador(linea, ';');
		
		// Formato nuevo
		if (campos.size() >= 10 && EsBool01(campos[8])) {
			string codigo = campos[0];
			string nombre = campos[1];
			string descripcion = campos[2];
			string categoria = campos[3];
			string tipo = campos[4];
			string genero = campos[5];
			float precioCompra = ToFloat(campos[6]);
			float precioVenta = ToFloat(campos[7]);
			bool activo = (campos[8] == "1");
			string variantesStr = campos[campos.size() - 1];
			
			Producto p(codigo,
					 nombre,
					 descripcion,
					 categoria,
					 tipo,
					 genero,
					 precioCompra,
					 precioVenta,
					 activo);
			
			vector<string> variantes = SepararPorDelimitador(variantesStr, '|');
			for (size_t i = 0; i < variantes.size(); ++i) {
				if (variantes[i].size() == 0) continue;
				
				vector<string> v = SepararPorDelimitador(variantes[i], ',');
				if (v.size() < 6) continue;
				
				string sku = v[0];
				string color = v[1];
				string talle = v[2];
				int stock = ToInt(v[3]);
				float largo = ToFloat(v[4]);
				float ancho = ToFloat(v[5]);
				float overridePrecio = -1.0f;
				bool activaVar = true;
				
				if (v.size() >= 7 && v[6].size() > 0) {
					overridePrecio = ToFloat(v[6]);
				}
				if (v.size() >= 8 && EsBool01(v[7])) {
					activaVar = (v[7] == "1");
				}
				
				ProductVariant var(sku,
							 color,
							 talle,
							 stock,
							 largo,
							 ancho,
							 overridePrecio,
							 activaVar);
				p.AgregarVariante(var);
			}
			
			if (p.VerVariantes().size() == 0) {
				ProductVariant base(p.VerCodigo() + "-STD-UNI", "UNICO", "UNICO", 0, 0.0f, 0.0f);
				p.AgregarVariante(base);
			}
			
			m_productos.push_back(p);
			continue;
		}
		
		// Formato legacy
		if (campos.size() >= 12) {
			string codigo = campos[0];
			string nombre = campos[1];
			string descripcion = campos[2];
			string tipo = campos[3];
			string genero = campos[4];
			string color = campos[5];
			string talle = campos[6];
			float ancho = ToFloat(campos[7]);
			float largo = ToFloat(campos[8]);
			float precioCompra = ToFloat(campos[9]);
			float precioVenta = ToFloat(campos[10]);
			int stock = ToInt(campos[11]);
			
			Producto p(codigo,
					 nombre,
					 descripcion,
					 "",
					 tipo,
					 genero,
					 precioCompra,
					 precioVenta,
					 true);
			
			if (color.size() == 0) color = "UNICO";
			if (talle.size() == 0) talle = "UNICO";
			string codigoSku = (codigo.size() > 0) ? codigo : "PRD";
			string sku = codigoSku + "-" + color + "-" + talle;
			
			ProductVariant var(sku, color, talle, stock, largo, ancho);
			p.AgregarVariante(var);
			
			m_productos.push_back(p);
		}
	}
	
	f.close();
}

void SistemaVentas::GuardarProductos() {
	ofstream f("productos.txt");
	if (!f.is_open()) {
		return;
	}
	
	for (size_t i = 0; i < m_productos.size(); ++i) {
		const Producto &p = m_productos[i];
		
		string variantes = "";
		const vector<ProductVariant> &vars = p.VerVariantes();
		for (size_t j = 0; j < vars.size(); ++j) {
			const ProductVariant &v = vars[j];
			
			stringstream ss;
			ss << v.VerSku() << ","
			   << v.VerColor() << ","
			   << v.VerTalle() << ","
			   << v.VerStock() << ","
			   << v.VerLargo() << ","
			   << v.VerAncho() << ",";
			
			if (v.TienePrecioVentaOverride()) {
				ss << v.VerPrecioVentaOverride();
			}
			
			ss << "," << (v.EstaActiva() ? 1 : 0);
			
			variantes += ss.str();
			if (j + 1 < vars.size()) {
				variantes += "|";
			}
		}
		
		f << p.VerCodigo() << ";"
			<< p.VerNombre() << ";"
			<< p.VerDescripcion() << ";"
			<< p.VerCategoria() << ";"
			<< p.VerTipo() << ";"
			<< p.VerGenero() << ";"
			<< p.VerPrecioCompra() << ";"
			<< p.VerPrecioVenta() << ";"
			<< (p.EstaActivo() ? 1 : 0) << ";"
			<< variantes
			<< "\n";
	}
	
	f.close();
}

// categorias.txt:
// id;nombre;activa(0/1)
void SistemaVentas::CargarCategorias() {
	m_categorias.clear();
	
	ifstream f("categorias.txt");
	bool archivoExistia = f.is_open();
	if (archivoExistia) {
		string linea;
		while (getline(f, linea)) {
			if (linea.size() == 0) continue;
			
			vector<string> campos = SepararPorDelimitador(linea, ';');
			if (campos.size() < 2) continue;
			
			int id = 0;
			string nombre = "";
			bool activa = true;
			
			if (campos.size() >= 3 && EsBool01(campos[2])) {
				id = ToInt(campos[0]);
				nombre = Recortar(campos[1]);
				activa = (campos[2] == "1");
			} else if (EsBool01(campos[1])) {
				id = ProximoIdCategoria();
				nombre = Recortar(campos[0]);
				activa = (campos[1] == "1");
			} else {
				continue;
			}
			
			if (nombre.size() == 0) continue;
			if (id <= 0 || BuscarCategoriaPorId(id) != -1) {
				id = ProximoIdCategoria();
			}
			if (BuscarCategoriaPorNombre(nombre) != -1) {
				continue;
			}
			
			m_categorias.push_back(Category(id, nombre, activa));
		}
		f.close();
	}
	
	bool sincronizado = false;
	for (size_t i = 0; i < m_productos.size(); ++i) {
		string nombreCat = Recortar(m_productos[i].VerCategoria());
		if (nombreCat.size() == 0) continue;
		
		if (BuscarCategoriaPorNombre(nombreCat) == -1) {
			m_categorias.push_back(Category(ProximoIdCategoria(), nombreCat, true));
			sincronizado = true;
		}
	}
	
	if (!archivoExistia || sincronizado) {
		GuardarCategorias();
	}
}

void SistemaVentas::GuardarCategorias() {
	ofstream f("categorias.txt");
	if (!f.is_open()) {
		return;
	}
	
	for (size_t i = 0; i < m_categorias.size(); ++i) {
		f << m_categorias[i].VerId() << ";"
			<< m_categorias[i].VerName() << ";"
			<< (m_categorias[i].EstaActiva() ? 1 : 0)
			<< "\n";
	}
	
	f.close();
}

// ventas.txt:
// numeroVenta;emailComprador;fecha;sku,cant,precioVenta[,precioCompra]|...
void SistemaVentas::CargarVentas() {
	m_ventas.clear();
	
	ifstream f("ventas.txt");
	if (!f.is_open()) {
		return;
	}
	
	string linea;
	while (getline(f, linea)) {
		if (linea.size() == 0) continue;
		
		vector<string> campos = SepararPorDelimitador(linea, ';');
		if (campos.size() < 4) continue;
		
		int numero = ToInt(campos[0]);
		Venta v(numero, campos[1], campos[2]);
		
		vector<string> items = SepararPorDelimitador(campos[3], '|');
		for (size_t i = 0; i < items.size(); ++i) {
			vector<string> c = SepararPorDelimitador(items[i], ',');
			if (c.size() < 3) continue;
			
			string codigo = c[0];
			int cant = ToInt(c[1]);
			float precio = ToFloat(c[2]);
			LineaVenta lv(codigo, cant, precio);
			v.AgregarLinea(lv);
		}
		
		m_ventas.push_back(v);
	}
	
	f.close();
}

void SistemaVentas::GuardarVentas() {
	ofstream f("ventas.txt");
	if (!f.is_open()) {
		return;
	}
	
	for (size_t i = 0; i < m_ventas.size(); ++i) {
		const Venta &v = m_ventas[i];
		string itemsStr = "";
		const vector<LineaVenta> &lins = v.VerLineas();
		
		for (size_t j = 0; j < lins.size(); ++j) {
			itemsStr += lins[j].VerCodigoProducto();
			itemsStr += ",";
			
			{
				stringstream tmp;
				tmp << lins[j].VerCantidad();
				itemsStr += tmp.str();
			}
			
			itemsStr += ",";
			{
				stringstream tmp;
				tmp << lins[j].VerPrecioUnitario();
				itemsStr += tmp.str();
			}
			
			itemsStr += ",";
			{
				float precioCompra = ObtenerPrecioCompraPorCodigo(lins[j].VerCodigoProducto());
				stringstream tmp;
				tmp << precioCompra;
				itemsStr += tmp.str();
			}
			
			if (j + 1 < lins.size()) {
				itemsStr += "|";
			}
		}
		
		f << v.VerNumeroVenta() << ";"
			<< v.VerEmailComprador() << ";"
			<< v.VerFecha() << ";"
			<< itemsStr
			<< "\n";
	}
	
	f.close();
}

// =====================
// Sesion
// =====================

bool SistemaVentas::Login(const string &email, const string &password) {
	int idx = BuscarUsuarioPorEmail(email);
	if (idx == -1) return false;
	
	if (!m_usuarios[(size_t)idx].PasswordCorrecta(password)) return false;
	
	m_usuarioActual = idx;
	return true;
}

void SistemaVentas::Logout() {
	m_usuarioActual = -1;
	m_carrito.Vaciar();
}

bool SistemaVentas::HayUsuarioLogueado() const {
	return m_usuarioActual != -1;
}

bool SistemaVentas::UsuarioActualEsAdmin() const {
	if (!HayUsuarioLogueado()) return false;
	return m_usuarios[(size_t)m_usuarioActual].EsAdmin();
}

Usuario SistemaVentas::VerUsuarioActual() const {
	if (!HayUsuarioLogueado()) return Usuario();
	return m_usuarios[(size_t)m_usuarioActual];
}

// =====================
// Usuarios
// =====================

bool SistemaVentas::RegistrarUsuario(const string &email,
						 const string &password,
						 const string &nombre) {
	if (BuscarUsuarioPorEmail(email) != -1) {
		return false;
	}
	
	Usuario nuevo(email, password, nombre, false);
	m_usuarios.push_back(nuevo);
	
	GuardarUsuarios();
	return true;
}

bool SistemaVentas::RecuperarPassword(const string &email,
						 const string &codigo,
						 const string &nuevaPassword) {
	if (codigo != "123") return false;
	
	int idx = BuscarUsuarioPorEmail(email);
	if (idx == -1) return false;
	
	if (nuevaPassword.size() == 0) return false;
	
	m_usuarios[(size_t)idx].CambiarPassword(nuevaPassword);
	GuardarUsuarios();
	return true;
}

// =====================
// Productos
// =====================

const vector<Producto>& SistemaVentas::VerProductos() const {
	return m_productos;
}

const vector<Category>& SistemaVentas::VerCategorias() const {
	return m_categorias;
}

bool SistemaVentas::AgregarCategoria(const string &nombre, bool activa) {
	if (!UsuarioActualEsAdmin()) return false;
	
	string limpio = Recortar(nombre);
	if (limpio.size() == 0) return false;
	if (BuscarCategoriaPorNombre(limpio) != -1) return false;
	
	m_categorias.push_back(Category(ProximoIdCategoria(), limpio, activa));
	GuardarCategorias();
	return true;
}

bool SistemaVentas::CambiarActivoCategoria(int idCategoria, bool activa) {
	if (!UsuarioActualEsAdmin()) return false;
	
	int idx = BuscarCategoriaPorId(idCategoria);
	if (idx == -1) return false;
	
	m_categorias[(size_t)idx].CambiarActiva(activa);
	GuardarCategorias();
	return true;
}

bool SistemaVentas::EliminarCategoria(int idCategoria) {
	if (!UsuarioActualEsAdmin()) return false;
	
	int idx = BuscarCategoriaPorId(idCategoria);
	if (idx == -1) return false;
	
	string nombre = m_categorias[(size_t)idx].VerName();
	string nombreNorm = NormalizarNombreCategoria(nombre);
	
	for (size_t i = 0; i < m_productos.size(); ++i) {
		if (NormalizarNombreCategoria(m_productos[i].VerCategoria()) == nombreNorm) {
			return false;
		}
	}
	
	m_categorias.erase(m_categorias.begin() + idx);
	GuardarCategorias();
	return true;
}

bool SistemaVentas::AgregarProducto(const Producto &p) {
	if (!UsuarioActualEsAdmin()) return false;
	
	string categoria = Recortar(p.VerCategoria());
	if (categoria.size() > 0 && BuscarCategoriaPorNombre(categoria) == -1) {
		return false;
	}
	
	if (BuscarProductoPorCodigo(p.VerCodigo()) != -1) {
		return false;
	}
	
	if (p.VerVariantes().size() == 0) {
		return false;
	}
	
	for (size_t i = 0; i < p.VerVariantes().size(); ++i) {
		if (BuscarProductoPorSku(p.VerVariantes()[i].VerSku(), NULL) != -1) {
			return false;
		}
	}
	
	m_productos.push_back(p);
	GuardarProductos();
	return true;
}

bool SistemaVentas::ModificarProducto(const Producto &p) {
	if (!UsuarioActualEsAdmin()) return false;
	
	string categoria = Recortar(p.VerCategoria());
	if (categoria.size() > 0 && BuscarCategoriaPorNombre(categoria) == -1) {
		return false;
	}
	
	int idx = BuscarProductoPorCodigo(p.VerCodigo());
	if (idx == -1) return false;
	if (p.VerVariantes().size() == 0) return false;
	
	for (size_t i = 0; i < p.VerVariantes().size(); ++i) {
		int idxProdSku = BuscarProductoPorSku(p.VerVariantes()[i].VerSku(), NULL);
		if (idxProdSku != -1 && idxProdSku != idx) {
			return false;
		}
	}
	
	m_productos[(size_t)idx] = p;
	GuardarProductos();
	return true;
}

bool SistemaVentas::EliminarProducto(const string &codigo) {
	int idx = BuscarProductoPorCodigo(codigo);
	if (idx == -1) return false;
	
	if (!UsuarioActualEsAdmin()) return false;
	
	const vector<LineaVenta>& items = m_carrito.VerItems();
	for (size_t i = 0; i < items.size(); ++i) {
		const string &codigoCarrito = items[i].VerCodigoProducto();
		if (codigoCarrito == codigo) {
			return false;
		}
		
		int idxProdSku = BuscarProductoPorSku(codigoCarrito, NULL);
		if (idxProdSku == idx) {
			return false;
		}
	}
	
	m_productos.erase(m_productos.begin() + idx);
	GuardarProductos();
	return true;
}

bool SistemaVentas::AgregarVarianteProducto(const string &codigoProducto, const ProductVariant &variante) {
	if (!UsuarioActualEsAdmin()) return false;
	
	int idx = BuscarProductoPorCodigo(codigoProducto);
	if (idx == -1) return false;
	
	int idxProdSku = BuscarProductoPorSku(variante.VerSku(), NULL);
	if (idxProdSku != -1 && idxProdSku != idx) return false;
	
	bool ok = m_productos[(size_t)idx].AgregarVariante(variante);
	if (!ok) return false;
	
	GuardarProductos();
	return true;
}

bool SistemaVentas::ModificarVarianteProducto(const string &codigoProducto,
								 const string &skuActual,
								 const ProductVariant &variante) {
	if (!UsuarioActualEsAdmin()) return false;
	
	int idx = BuscarProductoPorCodigo(codigoProducto);
	if (idx == -1) return false;
	
	int idxProdSku = BuscarProductoPorSku(variante.VerSku(), NULL);
	if (idxProdSku != -1 && idxProdSku != idx) return false;
	
	bool ok = m_productos[(size_t)idx].ModificarVariante(skuActual, variante);
	if (!ok) return false;
	
	GuardarProductos();
	return true;
}

bool SistemaVentas::EliminarVarianteProducto(const string &codigoProducto, const string &sku) {
	if (!UsuarioActualEsAdmin()) return false;
	
	int idx = BuscarProductoPorCodigo(codigoProducto);
	if (idx == -1) return false;
	if (m_productos[(size_t)idx].VerVariantes().size() <= 1) return false;
	
	const vector<LineaVenta>& items = m_carrito.VerItems();
	for (size_t i = 0; i < items.size(); ++i) {
		if (items[i].VerCodigoProducto() == sku) {
			return false;
		}
	}
	
	bool ok = m_productos[(size_t)idx].QuitarVariante(sku);
	if (!ok) return false;
	
	GuardarProductos();
	return true;
}

bool SistemaVentas::AjustarStockVarianteProducto(const string &codigoProducto,
									const string &sku,
									int cantidad) {
	if (!UsuarioActualEsAdmin()) return false;
	
	int idx = BuscarProductoPorCodigo(codigoProducto);
	if (idx == -1) return false;
	
	bool ok = m_productos[(size_t)idx].AjustarStockVariante(sku, cantidad);
	if (!ok) return false;
	
	GuardarProductos();
	return true;
}

// =====================
// Carrito (ticket en armado)
// =====================

const vector<LineaVenta>& SistemaVentas::VerCarritoItems() const {
	return m_carrito.VerItems();
}

bool SistemaVentas::AgregarAlCarrito(const string &codigoProducto,
						 const string &skuVariante,
						 int cantidad) {
	if (!HayUsuarioLogueado()) return false;
	if (cantidad <= 0) return false;
	
	int idxProd = BuscarProductoPorCodigo(codigoProducto);
	if (idxProd == -1) return false;
	
	int stockDisponible = m_productos[(size_t)idxProd].VerStockPorSku(skuVariante);
	if (stockDisponible <= 0) return false;
	if (cantidad > stockDisponible) return false;
	
	float precio = m_productos[(size_t)idxProd].VerPrecioFinalPorSku(skuVariante);
	m_carrito.AgregarProducto(skuVariante, cantidad, precio);
	
	return true;
}

void SistemaVentas::VaciarCarrito() {
	m_carrito.Vaciar();
}

float SistemaVentas::VerTotalCarrito() const {
	float total = 0.0f;
	const vector<LineaVenta>& items = m_carrito.VerItems();
	for (size_t i = 0; i < items.size(); ++i) {
		total += CalcularGananciaLinea(items[i].VerCodigoProducto(),
								  items[i].VerCantidad(),
								  items[i].VerPrecioUnitario());
	}
	return total;
}

float SistemaVentas::CalcularGananciaLinea(const string &codigoProducto,
							   int cantidad,
							   float precioVentaUnitario) const {
	float precioCompraUnitario = ObtenerPrecioCompraPorCodigo(codigoProducto);
	return cantidad * (precioVentaUnitario - precioCompraUnitario);
}

// =====================
// Confirmacion (registro de venta)
// =====================

bool SistemaVentas::ConfirmarCompra(const string &fecha) {
	if (!HayUsuarioLogueado()) return false;
	
	const vector<LineaVenta> &items = m_carrito.VerItems();
	if (items.size() == 0) return false;
	
	// Validar stock de todos
	for (size_t i = 0; i < items.size(); ++i) {
		const string &codigoItem = items[i].VerCodigoProducto();
		int idxVar = -1;
		int idxProd = BuscarProductoPorSku(codigoItem, &idxVar);
		
		if (idxProd != -1) {
			int stock = m_productos[(size_t)idxProd].VerStockPorSku(codigoItem);
			if (items[i].VerCantidad() > stock) {
				return false;
			}
			continue;
		}
		
		// Compatibilidad: si estaba guardando codigo de producto en carrito
		idxProd = BuscarProductoPorCodigo(codigoItem);
		if (idxProd == -1) return false;
		if (items[i].VerCantidad() > m_productos[(size_t)idxProd].VerStock()) {
			return false;
		}
	}
	
	int numeroVenta = ProximoNumeroVenta(m_ventas);
	Venta v(numeroVenta, m_usuarios[(size_t)m_usuarioActual].VerEmail(), fecha);
	
	// Agregar lineas y descontar stock
	for (size_t i = 0; i < items.size(); ++i) {
		v.AgregarLinea(items[i]);
		
		const string &codigoItem = items[i].VerCodigoProducto();
		int idxProd = BuscarProductoPorSku(codigoItem, NULL);
		if (idxProd != -1) {
			m_productos[(size_t)idxProd].AjustarStockVariante(codigoItem, -items[i].VerCantidad());
			continue;
		}
		
		idxProd = BuscarProductoPorCodigo(codigoItem);
		if (idxProd != -1) {
			m_productos[(size_t)idxProd].AjustarStock(-items[i].VerCantidad());
		}
	}
	
	m_ventas.push_back(v);
	
	GuardarVentas();
	GuardarProductos();
	
	m_carrito.Vaciar();
	return true;
}

bool SistemaVentas::EliminarVenta(int numeroVenta) {
	for (size_t i = 0; i < m_ventas.size(); ++i) {
		if (m_ventas[i].VerNumeroVenta() != numeroVenta) {
			continue;
		}
		
		m_ventas.erase(m_ventas.begin() + (int)i);
		GuardarVentas();
		return true;
	}
	
	return false;
}
