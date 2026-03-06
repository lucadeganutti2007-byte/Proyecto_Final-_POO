#include "SistemaVentas.h"
#include <fstream>
#include <sstream>
#include <cstdlib> 
#include <iomanip>
#include <ctime>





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

static bool EsEspacioSimple(char c) {
	return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

static bool EsDigitoSimple(char c) {
	return c >= '0' && c <= '9';
}

static bool EsLetraMayusculaSimple(char c) {
	return c >= 'A' && c <= 'Z';
}

static bool EsLetraMinusculaSimple(char c) {
	return c >= 'a' && c <= 'z';
}

static bool EsAlfaNumSimple(char c) {
	return EsDigitoSimple(c) || EsLetraMayusculaSimple(c) || EsLetraMinusculaSimple(c);
}

static char AMinusculaSimple(char c) {
	if (EsLetraMayusculaSimple(c)) {
		return c + ('a' - 'A');
	}
	return c;
}

static char AMayusculaSimple(char c) {
	if (EsLetraMinusculaSimple(c)) {
		return c - ('a' - 'A');
	}
	return c;
}

static string Recortar(const string &s) {
	size_t ini = 0;
	while (ini < s.size() && EsEspacioSimple(s[ini])) {
		++ini;
	}
	size_t fin = s.size();
	while (fin > ini && EsEspacioSimple(s[fin - 1])) {
		--fin;
	}
	return s.substr(ini, fin - ini);
}

static string Minusculas(const string &s) {
	string out = s;
	for (size_t i = 0; i < out.size(); ++i) {
		out[i] = AMinusculaSimple(out[i]);
	}
	return out;
}

static string NormalizarNombreCategoria(const string &s) {
	return Minusculas(Recortar(s));
}

struct FechaHoraValor {
	int dia;
	int mes;
	int anio;
	int hora;
	int minuto;
	int segundo;
	
	FechaHoraValor()
		: dia(0), mes(0), anio(0), hora(0), minuto(0), segundo(0) {
	}
};

static bool EsNumero(const string &s) {
	if (s.size() == 0) return false;
	for (size_t i = 0; i < s.size(); ++i) {
		if (!EsDigitoSimple(s[i])) return false;
	}
	return true;
}

static bool ParseFechaHoraFlexible(const string &texto,
								   bool asumirFinDiaSiNoHora,
								   FechaHoraValor &outFechaHora) {
	(void)asumirFinDiaSiNoHora;
	string limpio = Recortar(texto);
	if (limpio.size() == 0) return false;
	
	size_t posEspacio = limpio.find(' ');
	if (posEspacio == string::npos) return false;
	if (limpio.find(' ', posEspacio + 1) != string::npos) return false;
	
	string fechaTxt = limpio.substr(0, posEspacio);
	string horaTxt = limpio.substr(posEspacio + 1);
	if (fechaTxt.size() == 0 || horaTxt.size() == 0) return false;
	
	vector<string> partesFecha = SepararPorDelimitador(fechaTxt, '/');
	if (partesFecha.size() != 3) return false;
	if (!EsNumero(partesFecha[0]) || !EsNumero(partesFecha[1]) || !EsNumero(partesFecha[2])) return false;
	
	FechaHoraValor fh;
	fh.dia = ToInt(partesFecha[0]);
	fh.mes = ToInt(partesFecha[1]);
	fh.anio = ToInt(partesFecha[2]);
	
	if (fh.anio < 1) return false;
	if (fh.mes < 1 || fh.mes > 12) return false;
	if (fh.dia < 1 || fh.dia > 31) return false;
	
	vector<string> partesHora = SepararPorDelimitador(horaTxt, ':');
	if (partesHora.size() < 2 || partesHora.size() > 3) return false;
	if (!EsNumero(partesHora[0]) || !EsNumero(partesHora[1])) return false;
	
	fh.hora = ToInt(partesHora[0]);
	fh.minuto = ToInt(partesHora[1]);
	fh.segundo = 0;
	if (partesHora.size() == 3) {
		if (!EsNumero(partesHora[2])) return false;
		fh.segundo = ToInt(partesHora[2]);
	}
	
	if (fh.hora < 0 || fh.hora > 23) return false;
	if (fh.minuto < 0 || fh.minuto > 59) return false;
	if (fh.segundo < 0 || fh.segundo > 59) return false;
	
	outFechaHora = fh;
	return true;
}

static long long FechaHoraAClave(const FechaHoraValor &fh) {
	long long clave = fh.anio;
	clave = (clave * 100LL) + fh.mes;
	clave = (clave * 100LL) + fh.dia;
	clave = (clave * 100LL) + fh.hora;
	clave = (clave * 100LL) + fh.minuto;
	clave = (clave * 100LL) + fh.segundo;
	return clave;
}

static string FormatearFechaHora(const FechaHoraValor &fh) {
	stringstream ss;
	ss << setfill('0')
	   << setw(2) << fh.dia << "/"
	   << setw(2) << fh.mes << "/"
	   << setw(4) << fh.anio << " "
	   << setw(2) << fh.hora << ":"
	   << setw(2) << fh.minuto << ":"
	   << setw(2) << fh.segundo;
	return ss.str();
}

static string NormalizarFechaHoraVenta(const string &fechaTexto) {
	FechaHoraValor fh;
	if (!ParseFechaHoraFlexible(fechaTexto, false, fh)) {
		return fechaTexto;
	}
	return FormatearFechaHora(fh);
}

static bool ContieneTextoCaseInsensitive(const string &texto, const string &filtro) {
	if (filtro.size() == 0) return true;
	return Minusculas(texto).find(Minusculas(filtro)) != string::npos;
}

static string NormalizarRespuestaSeguridad(const string &respuesta) {
	return Minusculas(Recortar(respuesta));
}

static bool RespuestaSeguridadValida(const string &respuesta) {
	string limpia = Recortar(respuesta);
	if (limpia.size() == 0) return false;
	for (size_t i = 0; i < limpia.size(); ++i) {
		if (EsEspacioSimple(limpia[i])) return false;
	}
	return true;
}

static bool EscribirIntBin(ofstream &f, int valor) {
	f.write(reinterpret_cast<const char*>(&valor), sizeof(valor));
	return f.good();
}

static bool LeerIntBin(ifstream &f, int &valor) {
	f.read(reinterpret_cast<char*>(&valor), sizeof(valor));
	return f.good();
}

static bool EscribirStringBin(ofstream &f, const string &valor) {
	int largo = static_cast<int>(valor.size());
	if (!EscribirIntBin(f, largo)) return false;
	if (largo > 0) {
		f.write(valor.data(), largo);
	}
	return f.good();
}

static bool LeerStringBin(ifstream &f, string &valor) {
	int largo = 0;
	if (!LeerIntBin(f, largo)) return false;
	if (largo < 0) return false;
	valor.clear();
	if (largo == 0) return true;
	valor.resize(static_cast<size_t>(largo));
	f.read(&valor[0], largo);
	return f.good();
}

static string GenerarCodigoRecuperacion() {
	const char letras[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	const char numeros[] = "0123456789";
	string codigo = "";
	for (int i = 0; i < 3; ++i) {
		codigo += letras[rand() % 26];
	}
	for (int i = 0; i < 2; ++i) {
		codigo += numeros[rand() % 10];
	}
	return codigo;
}

static string NormalizarCodigoRecuperacion(const string &codigo) {
	string out = "";
	for (size_t i = 0; i < codigo.size(); ++i) {
		char c = codigo[i];
		if (EsAlfaNumSimple(c)) {
			out += AMayusculaSimple(c);
		}
	}
	return out;
}

static const char* ARCHIVO_USUARIOS_BIN = "usuarios.dat";
static const char* ARCHIVO_PRODUCTOS_BIN = "productos.dat";
static const char* ARCHIVO_CATEGORIAS_BIN = "categorias.dat";
static const char* ARCHIVO_VENTAS_BIN = "ventas.dat";
static const char* CLAVE_MAESTRA_ADMIN = "TPPOO2026";





SistemaVentas::SistemaVentas()
	: m_usuarios(),
	m_productos(),
	m_categorias(),
	m_ventas(),
	m_carrito(),
	m_usuarioActual(-1),
	m_emailRecuperacionPendiente(""),
	m_codigoRecuperacionPendiente(""),
	m_preguntaRecuperacionPendiente(-1),
	m_respuestaRecuperacionPendiente("") {
	srand(static_cast<unsigned int>(time(NULL)));
}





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

bool SistemaVentas::HayOtroAdminDistinto(const string &email) const {
	for (size_t i = 0; i < m_usuarios.size(); ++i) {
		if (!m_usuarios[i].EsAdmin()) continue;
		if (m_usuarios[i].VerEmail() != email) {
			return true;
		}
	}
	return false;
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

bool SistemaVentas::TienePermisoAdmin(const string &claveMaestra) const {
	if (!HayUsuarioLogueado()) return false;
	if (UsuarioActualEsAdmin()) return true;
	return EsClaveMaestraValida(claveMaestra);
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

bool SistemaVentas::CalcularTotalesVenta(const Venta &venta,
										 float &totalCobrado,
										 float &totalCosto,
										 float &totalGanancia) const {
	totalCobrado = 0.0f;
	totalCosto = 0.0f;
	totalGanancia = 0.0f;
	
	const vector<LineaVenta> &lineas = venta.VerLineas();
	for (size_t i = 0; i < lineas.size(); ++i) {
		const LineaVenta &lv = lineas[i];
		totalCobrado += lv.CalcularSubtotal();
		
		float precioCompraUnitario = lv.TienePrecioCompraUnitario()
			? lv.VerPrecioCompraUnitario()
			: ObtenerPrecioCompraPorCodigo(lv.VerCodigoProducto());
		totalCosto += lv.VerCantidad() * precioCompraUnitario;
	}
	
	totalGanancia = totalCobrado - totalCosto;
	return true;
}






void SistemaVentas::CargarUsuarios() {
	m_usuarios.clear();
	
	ifstream fBin(ARCHIVO_USUARIOS_BIN, ios::binary);
	if (fBin.is_open()) {
		int version = 0;
		int cantidad = 0;
		if (LeerIntBin(fBin, version) && version == 1 && LeerIntBin(fBin, cantidad) && cantidad >= 0) {
			for (int i = 0; i < cantidad; ++i) {
				string linea;
				if (!LeerStringBin(fBin, linea)) break;
				if (linea.size() == 0) continue;
				
				vector<string> campos = SepararPorDelimitador(linea, ';');
				if (campos.size() < 4) continue;
				
				bool esAdmin = (campos[3] == "1");
				int idPregunta = -1;
				string respuesta = "";
				if (campos.size() >= 6) {
					idPregunta = ToInt(campos[4]);
					respuesta = campos[5];
				} else {
					
					idPregunta = 0;
					respuesta = campos[2];
				}
				
				Usuario u(campos[0], campos[1], campos[2], esAdmin, idPregunta, respuesta);
				m_usuarios.push_back(u);
			}
			fBin.close();
			return;
		}
		fBin.close();
	}
	
	ifstream f("usuarios.txt");
	if (not f.is_open()) {
		return;
	}
	
	string linea;
	while (getline(f, linea)) {
		if (linea.size() == 0) continue;
		
		vector<string> campos = SepararPorDelimitador(linea, ';');
		if (campos.size() < 4) continue;
		
		bool esAdmin = (campos[3] == "1");
		int idPregunta = -1;
		string respuesta = "";
		if (campos.size() >= 6) {
			idPregunta = ToInt(campos[4]);
			respuesta = campos[5];
		} else {
			idPregunta = 0;
			respuesta = campos[2];
		}
		
		Usuario u(campos[0], campos[1], campos[2], esAdmin, idPregunta, respuesta);
		m_usuarios.push_back(u);
	}
	
	f.close();
	GuardarUsuarios();
}

void SistemaVentas::GuardarUsuarios() {
	ofstream f(ARCHIVO_USUARIOS_BIN, ios::binary | ios::trunc);
	if (not f.is_open()) {
		return;
	}
	
	if (!EscribirIntBin(f, 1)) return;
	if (!EscribirIntBin(f, static_cast<int>(m_usuarios.size()))) return;
	
	for (size_t i = 0; i < m_usuarios.size(); ++i) {
		int admin = 0;
		if (m_usuarios[i].EsAdmin()) {
			admin = 1;
		}
		stringstream linea;
		linea << m_usuarios[i].VerEmail() << ";"
			  << m_usuarios[i].VerPassword() << ";"
			  << m_usuarios[i].VerNombre() << ";"
			  << admin << ";"
			  << m_usuarios[i].VerPreguntaSeguridad() << ";"
			  << m_usuarios[i].VerRespuestaSeguridad();
		if (!EscribirStringBin(f, linea.str())) return;
	}
	
	f.close();
}






void SistemaVentas::CargarProductos() {
	m_productos.clear();
	
	vector<string> lineas;
	bool usadoTextoLegacy = false;
	bool binarioValido = false;
	
	ifstream fBin(ARCHIVO_PRODUCTOS_BIN, ios::binary);
	if (fBin.is_open()) {
		int version = 0;
		int cantidad = 0;
		if (LeerIntBin(fBin, version) && version == 1 && LeerIntBin(fBin, cantidad) && cantidad >= 0) {
			binarioValido = true;
			for (int i = 0; i < cantidad; ++i) {
				string lineaBin;
				if (!LeerStringBin(fBin, lineaBin)) break;
				lineas.push_back(lineaBin);
			}
		}
		fBin.close();
	}
	
	if (!binarioValido) {
		ifstream fTxt("productos.txt");
		if (not fTxt.is_open()) {
			return;
		}
		usadoTextoLegacy = true;
		string lineaTxt;
		while (getline(fTxt, lineaTxt)) {
			lineas.push_back(lineaTxt);
		}
		fTxt.close();
	}
	
	for (size_t idxLinea = 0; idxLinea < lineas.size(); ++idxLinea) {
		string linea = lineas[idxLinea];
		if (linea.size() == 0) continue;
		
		vector<string> campos = SepararPorDelimitador(linea, ';');
		
		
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
			string codigoSku = "PRD";
			if (codigo.size() > 0) {
				codigoSku = codigo;
			}
			string sku = codigoSku + "-" + color + "-" + talle;
			
			ProductVariant var(sku, color, talle, stock, largo, ancho);
			p.AgregarVariante(var);
			
			m_productos.push_back(p);
		}
	}
	
	if (usadoTextoLegacy) {
		GuardarProductos();
	}
}

void SistemaVentas::GuardarProductos() {
	ofstream f(ARCHIVO_PRODUCTOS_BIN, ios::binary | ios::trunc);
	if (not f.is_open()) {
		return;
	}
	
	if (!EscribirIntBin(f, 1)) return;
	if (!EscribirIntBin(f, static_cast<int>(m_productos.size()))) return;
	
	for (size_t i = 0; i < m_productos.size(); ++i) {
		const Producto &p = m_productos[i];
		
		string variantes = "";
		const vector<ProductVariant> &vars = p.VerVariantes();
		for (size_t j = 0; j < vars.size(); ++j) {
			const ProductVariant &v = vars[j];
			int activaVar = 0;
			if (v.EstaActiva()) {
				activaVar = 1;
			}
			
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
			
			ss << "," << activaVar;
			
			variantes += ss.str();
			if (j + 1 < vars.size()) {
				variantes += "|";
			}
		}
		
		int activo = 0;
		if (p.EstaActivo()) {
			activo = 1;
		}
		
		stringstream linea;
		linea << p.VerCodigo() << ";"
			  << p.VerNombre() << ";"
			  << p.VerDescripcion() << ";"
			  << p.VerCategoria() << ";"
			  << p.VerTipo() << ";"
			  << p.VerGenero() << ";"
			  << p.VerPrecioCompra() << ";"
			  << p.VerPrecioVenta() << ";"
			  << activo << ";"
			  << variantes;
		if (!EscribirStringBin(f, linea.str())) return;
	}
	
	f.close();
}



void SistemaVentas::CargarCategorias() {
	m_categorias.clear();
	
	vector<string> lineas;
	bool archivoExistia = false;
	bool usadoTextoLegacy = false;
	bool binarioValido = false;
	
	ifstream fBin(ARCHIVO_CATEGORIAS_BIN, ios::binary);
	if (fBin.is_open()) {
		int version = 0;
		int cantidad = 0;
		if (LeerIntBin(fBin, version) && version == 1 && LeerIntBin(fBin, cantidad) && cantidad >= 0) {
			archivoExistia = true;
			binarioValido = true;
			for (int i = 0; i < cantidad; ++i) {
				string lineaBin;
				if (!LeerStringBin(fBin, lineaBin)) break;
				lineas.push_back(lineaBin);
			}
		}
		fBin.close();
	}
	
	if (!binarioValido) {
		ifstream fTxt("categorias.txt");
		if (fTxt.is_open()) {
			archivoExistia = true;
			usadoTextoLegacy = true;
			string lineaTxt;
			while (getline(fTxt, lineaTxt)) {
				lineas.push_back(lineaTxt);
			}
			fTxt.close();
		}
	}
	
	if (archivoExistia) {
		for (size_t idxLinea = 0; idxLinea < lineas.size(); ++idxLinea) {
			string linea = lineas[idxLinea];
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
	
	if (!archivoExistia || sincronizado || usadoTextoLegacy) {
		GuardarCategorias();
	}
}

void SistemaVentas::GuardarCategorias() {
	ofstream f(ARCHIVO_CATEGORIAS_BIN, ios::binary | ios::trunc);
	if (not f.is_open()) {
		return;
	}
	
	if (!EscribirIntBin(f, 1)) return;
	if (!EscribirIntBin(f, static_cast<int>(m_categorias.size()))) return;
	
	for (size_t i = 0; i < m_categorias.size(); ++i) {
		int activa = 0;
		if (m_categorias[i].EstaActiva()) {
			activa = 1;
		}
		stringstream linea;
		linea << m_categorias[i].VerId() << ";"
			  << m_categorias[i].VerName() << ";"
			  << activa;
		if (!EscribirStringBin(f, linea.str())) return;
	}
	
	f.close();
}



void SistemaVentas::CargarVentas() {
	m_ventas.clear();
	
	vector<string> lineas;
	bool usadoTextoLegacy = false;
	bool binarioValido = false;
	
	ifstream fBin(ARCHIVO_VENTAS_BIN, ios::binary);
	if (fBin.is_open()) {
		int version = 0;
		int cantidad = 0;
		if (LeerIntBin(fBin, version) && version == 1 && LeerIntBin(fBin, cantidad) && cantidad >= 0) {
			binarioValido = true;
			for (int i = 0; i < cantidad; ++i) {
				string lineaBin;
				if (!LeerStringBin(fBin, lineaBin)) break;
				lineas.push_back(lineaBin);
			}
		}
		fBin.close();
	}
	
	if (!binarioValido) {
		ifstream fTxt("ventas.txt");
		if (not fTxt.is_open()) {
			return;
		}
		usadoTextoLegacy = true;
		string lineaTxt;
		while (getline(fTxt, lineaTxt)) {
			lineas.push_back(lineaTxt);
		}
		fTxt.close();
	}
	
	for (size_t idxLinea = 0; idxLinea < lineas.size(); ++idxLinea) {
		string linea = lineas[idxLinea];
		if (linea.size() == 0) continue;
		
		vector<string> campos = SepararPorDelimitador(linea, ';');
		if (campos.size() < 4) continue;
		
		int numero = ToInt(campos[0]);
		Venta v(numero, campos[1], NormalizarFechaHoraVenta(campos[2]));
		
		vector<string> items = SepararPorDelimitador(campos[3], '|');
		for (size_t i = 0; i < items.size(); ++i) {
			vector<string> c = SepararPorDelimitador(items[i], ',');
			if (c.size() < 3) continue;
			
			string codigo = c[0];
			int cant = ToInt(c[1]);
			float precio = ToFloat(c[2]);
			float precioCompra = -1.0f;
			if (c.size() >= 4 && c[3].size() > 0) {
				precioCompra = ToFloat(c[3]);
			}
			LineaVenta lv(codigo, cant, precio, precioCompra);
			v.AgregarLinea(lv);
		}
		
		m_ventas.push_back(v);
	}
	
	if (usadoTextoLegacy) {
		GuardarVentas();
	}
}

void SistemaVentas::GuardarVentas() {
	ofstream f(ARCHIVO_VENTAS_BIN, ios::binary | ios::trunc);
	if (not f.is_open()) {
		return;
	}
	
	if (!EscribirIntBin(f, 1)) return;
	if (!EscribirIntBin(f, static_cast<int>(m_ventas.size()))) return;
	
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
				float precioCompra = lins[j].TienePrecioCompraUnitario()
					? lins[j].VerPrecioCompraUnitario()
					: ObtenerPrecioCompraPorCodigo(lins[j].VerCodigoProducto());
				stringstream tmp;
				tmp << precioCompra;
				itemsStr += tmp.str();
			}
			
			if (j + 1 < lins.size()) {
				itemsStr += "|";
			}
		}
		
		stringstream linea;
		linea << v.VerNumeroVenta() << ";"
			  << v.VerEmailComprador() << ";"
			  << v.VerFecha() << ";"
			  << itemsStr;
		if (!EscribirStringBin(f, linea.str())) return;
	}
	
	f.close();
}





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
	m_emailRecuperacionPendiente = "";
	m_codigoRecuperacionPendiente = "";
	m_preguntaRecuperacionPendiente = -1;
	m_respuestaRecuperacionPendiente = "";
}

bool SistemaVentas::HayUsuarioLogueado() const {
	return m_usuarioActual != -1;
}

bool SistemaVentas::UsuarioActualEsAdmin() const {
	if (!HayUsuarioLogueado()) return false;
	return m_usuarios[(size_t)m_usuarioActual].EsAdmin();
}

const Usuario* SistemaVentas::VerUsuarioActual() const {
	if (!HayUsuarioLogueado()) return NULL;
	return &m_usuarios[(size_t)m_usuarioActual];
}

bool SistemaVentas::EsClaveMaestraValida(const string &claveMaestra) const {
	return claveMaestra == CLAVE_MAESTRA_ADMIN;
}





const vector<Usuario>& SistemaVentas::VerUsuarios() const {
	return m_usuarios;
}

const vector<string>& SistemaVentas::VerPreguntasSeguridad() const {
	static vector<string> preguntas;
	if (preguntas.size() == 0) {
		preguntas.push_back("Nombre de tu primera mascota");
		preguntas.push_back("Ciudad donde naciste");
		preguntas.push_back("Tu comida favorita");
		preguntas.push_back("Nombre de tu escuela primaria");
		preguntas.push_back("Tu color favorito");
	}
	return preguntas;
}

bool SistemaVentas::RegistrarUsuario(const string &email,
						 const string &password,
						 const string &nombre,
						 int idPreguntaSeguridad,
						 const string &respuestaSeguridad) {
	if (BuscarUsuarioPorEmail(email) != -1) {
		return false;
	}
	if (idPreguntaSeguridad < 0 || idPreguntaSeguridad >= static_cast<int>(VerPreguntasSeguridad().size())) {
		return false;
	}
	if (!RespuestaSeguridadValida(respuestaSeguridad)) {
		return false;
	}
	
	Usuario nuevo(email,
				 password,
				 nombre,
				 false,
				 idPreguntaSeguridad,
				 NormalizarRespuestaSeguridad(respuestaSeguridad));
	m_usuarios.push_back(nuevo);
	
	GuardarUsuarios();
	return true;
}

bool SistemaVentas::CambiarRolAdmin(const string &email,
						 bool esAdmin,
						 const string &claveMaestra) {
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
	int idx = BuscarUsuarioPorEmail(email);
	if (idx == -1) return false;
	
	if (!esAdmin && m_usuarios[(size_t)idx].EsAdmin() && !HayOtroAdminDistinto(email)) {
		return false;
	}
	
	m_usuarios[(size_t)idx].CambiarEsAdmin(esAdmin);
	GuardarUsuarios();
	return true;
}

bool SistemaVentas::SolicitarRecuperacionPassword(const string &email,
									 string &outPregunta,
									 string &outCodigoGenerado) {
	outPregunta = "";
	outCodigoGenerado = "";
	
	int idx = BuscarUsuarioPorEmail(email);
	if (idx == -1) return false;
	
	int idPregunta = m_usuarios[(size_t)idx].VerPreguntaSeguridad();
	if (idPregunta < 0 || idPregunta >= static_cast<int>(VerPreguntasSeguridad().size())) {
		return false;
	}
	string respuestaEsperada = m_usuarios[(size_t)idx].VerRespuestaSeguridad();
	if (respuestaEsperada.size() == 0) {
		return false;
	}
	
	string codigo = GenerarCodigoRecuperacion();
	m_emailRecuperacionPendiente = email;
	m_codigoRecuperacionPendiente = codigo;
	m_preguntaRecuperacionPendiente = idPregunta;
	m_respuestaRecuperacionPendiente = respuestaEsperada;
	outPregunta = VerPreguntasSeguridad()[(size_t)idPregunta];
	outCodigoGenerado = codigo;
	return true;
}

bool SistemaVentas::ValidarCodigoRecuperacion(const string &email,
								  const string &codigo) const {
	if (m_emailRecuperacionPendiente.size() == 0 || m_codigoRecuperacionPendiente.size() == 0) return false;
	if (m_preguntaRecuperacionPendiente < 0) return false;
	if (email != m_emailRecuperacionPendiente) return false;
	if (NormalizarCodigoRecuperacion(codigo) != NormalizarCodigoRecuperacion(m_codigoRecuperacionPendiente)) return false;
	
	int idx = BuscarUsuarioPorEmail(email);
	if (idx == -1) return false;
	if (m_usuarios[(size_t)idx].VerPreguntaSeguridad() != m_preguntaRecuperacionPendiente) return false;
	return true;
}

bool SistemaVentas::ValidarDesafioRecuperacion(const string &email,
									const string &codigo,
									const string &respuesta) const {
	if (m_emailRecuperacionPendiente.size() == 0 || m_codigoRecuperacionPendiente.size() == 0) return false;
	if (m_respuestaRecuperacionPendiente.size() == 0) return false;
	if (m_preguntaRecuperacionPendiente < 0) return false;
	if (!ValidarCodigoRecuperacion(email, codigo)) return false;
	if (NormalizarRespuestaSeguridad(respuesta) != m_respuestaRecuperacionPendiente) return false;
	return true;
}

bool SistemaVentas::ConfirmarRecuperacionPassword(const string &email,
									 const string &codigo,
									 const string &respuesta,
									 const string &nuevaPassword) {
	if (nuevaPassword.size() == 0) return false;
	if (!ValidarDesafioRecuperacion(email, codigo, respuesta)) return false;
	
	int idx = BuscarUsuarioPorEmail(email);
	if (idx == -1) return false;
	
	m_usuarios[(size_t)idx].CambiarPassword(nuevaPassword);
	GuardarUsuarios();
	
	m_emailRecuperacionPendiente = "";
	m_codigoRecuperacionPendiente = "";
	m_preguntaRecuperacionPendiente = -1;
	m_respuestaRecuperacionPendiente = "";
	return true;
}





const vector<Producto>& SistemaVentas::VerProductos() const {
	return m_productos;
}

const vector<Category>& SistemaVentas::VerCategorias() const {
	return m_categorias;
}

vector<Producto> SistemaVentas::VerProductosPorCategoria(int idCategoria) const {
	vector<Producto> out;
	int idx = BuscarCategoriaPorId(idCategoria);
	if (idx == -1) return out;
	
	string nombreNorm = NormalizarNombreCategoria(m_categorias[(size_t)idx].VerName());
	for (size_t i = 0; i < m_productos.size(); ++i) {
		if (NormalizarNombreCategoria(m_productos[i].VerCategoria()) == nombreNorm) {
			out.push_back(m_productos[i]);
		}
	}
	return out;
}

bool SistemaVentas::AgregarCategoria(const string &nombre, bool activa, const string &claveMaestra) {
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
	string limpio = Recortar(nombre);
	if (limpio.size() == 0) return false;
	if (BuscarCategoriaPorNombre(limpio) != -1) return false;
	
	m_categorias.push_back(Category(ProximoIdCategoria(), limpio, activa));
	GuardarCategorias();
	return true;
}

bool SistemaVentas::CambiarActivoCategoria(int idCategoria, bool activa, const string &claveMaestra) {
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
	int idx = BuscarCategoriaPorId(idCategoria);
	if (idx == -1) return false;
	
	m_categorias[(size_t)idx].CambiarActiva(activa);
	GuardarCategorias();
	return true;
}

bool SistemaVentas::EliminarCategoria(int idCategoria, const string &claveMaestra, int *outProductosEliminados) {
	if (outProductosEliminados != NULL) {
		*outProductosEliminados = 0;
	}
	
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
	int idx = BuscarCategoriaPorId(idCategoria);
	if (idx == -1) return false;
	
	string nombre = m_categorias[(size_t)idx].VerName();
	string nombreNorm = NormalizarNombreCategoria(nombre);
	vector<size_t> idxProductosAEliminar;
	
	for (size_t i = 0; i < m_productos.size(); ++i) {
		if (NormalizarNombreCategoria(m_productos[i].VerCategoria()) == nombreNorm) {
			idxProductosAEliminar.push_back(i);
		}
	}
	
	const vector<LineaVenta>& items = m_carrito.VerItems();
	for (size_t i = 0; i < idxProductosAEliminar.size(); ++i) {
		size_t idxProd = idxProductosAEliminar[i];
		const string &codigoProducto = m_productos[idxProd].VerCodigo();
		
		for (size_t j = 0; j < items.size(); ++j) {
			const string &codigoCarrito = items[j].VerCodigoProducto();
			if (codigoCarrito == codigoProducto) {
				return false;
			}
			
			int idxProdSku = BuscarProductoPorSku(codigoCarrito, NULL);
			if (idxProdSku == static_cast<int>(idxProd)) {
				return false;
			}
		}
	}
	
	for (size_t i = idxProductosAEliminar.size(); i > 0; --i) {
		size_t idxProd = idxProductosAEliminar[i - 1];
		m_productos.erase(m_productos.begin() + idxProd);
	}
	
	m_categorias.erase(m_categorias.begin() + idx);
	GuardarCategorias();
	GuardarProductos();
	
	if (outProductosEliminados != NULL) {
		*outProductosEliminados = (int)idxProductosAEliminar.size();
	}
	
	return true;
}

bool SistemaVentas::AgregarProducto(const Producto &p, const string &claveMaestra) {
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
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

bool SistemaVentas::ModificarProducto(const Producto &p, const string &claveMaestra) {
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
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

bool SistemaVentas::EliminarProducto(const string &codigo, const string &claveMaestra) {
	int idx = BuscarProductoPorCodigo(codigo);
	if (idx == -1) return false;
	
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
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

bool SistemaVentas::AgregarVarianteProducto(const string &codigoProducto,
								 const ProductVariant &variante,
								 const string &claveMaestra) {
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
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
								 const ProductVariant &variante,
								 const string &claveMaestra) {
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
	int idx = BuscarProductoPorCodigo(codigoProducto);
	if (idx == -1) return false;
	
	int idxProdSku = BuscarProductoPorSku(variante.VerSku(), NULL);
	if (idxProdSku != -1 && idxProdSku != idx) return false;
	
	bool ok = m_productos[(size_t)idx].ModificarVariante(skuActual, variante);
	if (!ok) return false;
	
	GuardarProductos();
	return true;
}

bool SistemaVentas::EliminarVarianteProducto(const string &codigoProducto,
								 const string &sku,
								 const string &claveMaestra) {
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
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
									int cantidad,
									const string &claveMaestra) {
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
	int idx = BuscarProductoPorCodigo(codigoProducto);
	if (idx == -1) return false;
	
	bool ok = m_productos[(size_t)idx].AjustarStockVariante(sku, cantidad);
	if (!ok) return false;
	
	GuardarProductos();
	return true;
}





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
	
	int cantidadReservadaEnCarrito = 0;
	const vector<LineaVenta>& items = m_carrito.VerItems();
	for (size_t i = 0; i < items.size(); ++i) {
		if (items[i].VerCodigoProducto() == skuVariante) {
			cantidadReservadaEnCarrito += items[i].VerCantidad();
		}
	}
	
	if (cantidadReservadaEnCarrito + cantidad > stockDisponible) return false;
	
	float precio = m_productos[(size_t)idxProd].VerPrecioFinalPorSku(skuVariante);
	m_carrito.AgregarProducto(skuVariante, cantidad, precio, -1.0f);
	
	return true;
}

void SistemaVentas::VaciarCarrito() {
	m_carrito.Vaciar();
}

float SistemaVentas::VerIngresoCarrito() const {
	float total = 0.0f;
	const vector<LineaVenta>& items = m_carrito.VerItems();
	for (size_t i = 0; i < items.size(); ++i) {
		total += items[i].CalcularSubtotal();
	}
	return total;
}

float SistemaVentas::VerCostoCarrito() const {
	float total = 0.0f;
	const vector<LineaVenta>& items = m_carrito.VerItems();
	for (size_t i = 0; i < items.size(); ++i) {
		total += CalcularCostoLinea(items[i].VerCodigoProducto(),
								 items[i].VerCantidad(),
								 -1.0f);
	}
	return total;
}

float SistemaVentas::VerGananciaCarrito() const {
	return VerIngresoCarrito() - VerCostoCarrito();
}

float SistemaVentas::VerTotalCarrito() const {
	return VerGananciaCarrito();
}

float SistemaVentas::CalcularCostoLinea(const string &codigoProducto,
							 int cantidad,
							 float precioCompraUnitario) const {
	float costoUnitario = precioCompraUnitario;
	if (costoUnitario < 0.0f) {
		costoUnitario = ObtenerPrecioCompraPorCodigo(codigoProducto);
	}
	return cantidad * costoUnitario;
}

float SistemaVentas::CalcularGananciaLinea(const string &codigoProducto,
							   int cantidad,
							   float precioVentaUnitario) const {
	return (cantidad * precioVentaUnitario) - CalcularCostoLinea(codigoProducto, cantidad, -1.0f);
}





bool SistemaVentas::ConfirmarCompra(const string &fecha) {
	if (!HayUsuarioLogueado()) return false;
	
	const vector<LineaVenta> &items = m_carrito.VerItems();
	if (items.size() == 0) return false;
	
	
	for (size_t i = 0; i < items.size(); ++i) {
		const string &codigoItem = items[i].VerCodigoProducto();
		
		bool yaValidado = false;
		for (size_t k = 0; k < i; ++k) {
			if (items[k].VerCodigoProducto() == codigoItem) {
				yaValidado = true;
				break;
			}
		}
		if (yaValidado) continue;
		
		int cantidadTotal = 0;
		for (size_t j = 0; j < items.size(); ++j) {
			if (items[j].VerCodigoProducto() == codigoItem) {
				cantidadTotal += items[j].VerCantidad();
			}
		}
		
		int idxVar = -1;
		int idxProd = BuscarProductoPorSku(codigoItem, &idxVar);
		
		if (idxProd != -1) {
			int stock = m_productos[(size_t)idxProd].VerStockPorSku(codigoItem);
			if (cantidadTotal > stock) {
				return false;
			}
			continue;
		}
		
		
		idxProd = BuscarProductoPorCodigo(codigoItem);
		if (idxProd == -1) return false;
		if (cantidadTotal > m_productos[(size_t)idxProd].VerStock()) {
			return false;
		}
	}
	
	int numeroVenta = ProximoNumeroVenta(m_ventas);
	string fechaFinal = Recortar(fecha);
	FechaHoraValor fhValidacion;
	if (!ParseFechaHoraFlexible(fechaFinal, false, fhValidacion)) {
		return false;
	}
	fechaFinal = NormalizarFechaHoraVenta(fechaFinal);
	Venta v(numeroVenta, m_usuarios[(size_t)m_usuarioActual].VerEmail(), fechaFinal);
	
	
	for (size_t i = 0; i < items.size(); ++i) {
		const string &codigoItem = items[i].VerCodigoProducto();
		float precioCompraLinea = ObtenerPrecioCompraPorCodigo(codigoItem);
		LineaVenta lineaVenta(items[i].VerCodigoProducto(),
						  items[i].VerCantidad(),
						  items[i].VerPrecioUnitario(),
						  precioCompraLinea);
		v.AgregarLinea(lineaVenta);
		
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

bool SistemaVentas::EliminarVenta(int numeroVenta, const string &claveMaestra) {
	if (!TienePermisoAdmin(claveMaestra)) return false;
	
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

const vector<Venta>& SistemaVentas::VerVentas() const {
	return m_ventas;
}

bool SistemaVentas::BuscarVentaPorNumero(int numeroVenta, Venta &outVenta) const {
	for (size_t i = 0; i < m_ventas.size(); ++i) {
		if (m_ventas[i].VerNumeroVenta() == numeroVenta) {
			outVenta = m_ventas[i];
			return true;
		}
	}
	return false;
}

bool SistemaVentas::FiltrarVentas(const string &fechaHoraDesde,
						  const string &fechaHoraHasta,
						  const string &textoLibre,
						  vector<Venta> &outVentas,
						  string *error) const {
	outVentas.clear();
	if (error != NULL) *error = "";
	
	string desde = Recortar(fechaHoraDesde);
	string hasta = Recortar(fechaHoraHasta);
	string filtro = Recortar(textoLibre);
	
	bool usarDesde = desde.size() > 0;
	bool usarHasta = hasta.size() > 0;
	FechaHoraValor fhDesde;
	FechaHoraValor fhHasta;
	long long claveDesde = 0;
	long long claveHasta = 0;
	
	if (usarDesde) {
		if (!ParseFechaHoraFlexible(desde, false, fhDesde)) {
			if (error != NULL) *error = "Fecha/hora DESDE invalida. Usa dd/mm/aaaa HH:MM[:SS].";
			return false;
		}
		claveDesde = FechaHoraAClave(fhDesde);
	}
	if (usarHasta) {
		if (!ParseFechaHoraFlexible(hasta, true, fhHasta)) {
			if (error != NULL) *error = "Fecha/hora HASTA invalida. Usa dd/mm/aaaa HH:MM[:SS].";
			return false;
		}
		claveHasta = FechaHoraAClave(fhHasta);
	}
	if (usarDesde && usarHasta && claveDesde > claveHasta) {
		if (error != NULL) *error = "El rango no es valido: DESDE no puede ser mayor que HASTA.";
		return false;
	}
	
	for (size_t i = 0; i < m_ventas.size(); ++i) {
		const Venta &venta = m_ventas[i];
		
		if (filtro.size() > 0) {
			bool coincideTexto = false;
			if (ContieneTextoCaseInsensitive(venta.VerEmailComprador(), filtro) ||
				ContieneTextoCaseInsensitive(venta.VerFecha(), filtro)) {
				coincideTexto = true;
			} else {
				stringstream nroVentaTexto;
				nroVentaTexto << venta.VerNumeroVenta();
				if (ContieneTextoCaseInsensitive(nroVentaTexto.str(), filtro)) {
					coincideTexto = true;
				}
			}
			
			if (!coincideTexto) {
				const vector<LineaVenta> &lineas = venta.VerLineas();
				for (size_t j = 0; j < lineas.size(); ++j) {
					if (ContieneTextoCaseInsensitive(lineas[j].VerCodigoProducto(), filtro)) {
						coincideTexto = true;
						break;
					}
				}
			}
			
			if (!coincideTexto) {
				continue;
			}
		}
		
		if (usarDesde || usarHasta) {
			FechaHoraValor fhVenta;
			if (!ParseFechaHoraFlexible(venta.VerFecha(), false, fhVenta)) {
				continue;
			}
			
			long long claveVenta = FechaHoraAClave(fhVenta);
			if (usarDesde && claveVenta < claveDesde) continue;
			if (usarHasta && claveVenta > claveHasta) continue;
		}
		
		outVentas.push_back(venta);
	}
	
	return true;
}

SalesSummary SistemaVentas::CalcularResumenVentas(const vector<Venta> &ventas) const {
	SalesSummary resumen;
	resumen.cantidadVentas = static_cast<int>(ventas.size());
	
	for (size_t i = 0; i < ventas.size(); ++i) {
		const Venta &venta = ventas[i];
		const vector<LineaVenta> &lineas = venta.VerLineas();
		
		resumen.cantidadLineas += static_cast<int>(lineas.size());
		for (size_t j = 0; j < lineas.size(); ++j) {
			resumen.cantidadUnidades += lineas[j].VerCantidad();
		}
		
		float totalCobradoVenta = 0.0f;
		float totalCostoVenta = 0.0f;
		float totalGananciaVenta = 0.0f;
		CalcularTotalesVenta(venta, totalCobradoVenta, totalCostoVenta, totalGananciaVenta);
		
		resumen.totalCobrado += totalCobradoVenta;
		resumen.totalCosto += totalCostoVenta;
		resumen.totalGanancia += totalGananciaVenta;
	}
	
	if (resumen.cantidadVentas > 0) {
		float denom = static_cast<float>(resumen.cantidadVentas);
		resumen.promedioCobrado = resumen.totalCobrado / denom;
		resumen.promedioCosto = resumen.totalCosto / denom;
		resumen.promedioGanancia = resumen.totalGanancia / denom;
	}
	
	return resumen;
}
