#include "ProductDialogGUI.h"
#include <wx/msgdlg.h>
#include <wx/choicdlg.h>
#include <wx/checkbox.h>
#include <wx/textdlg.h>
#include <sstream>

static bool EsDigitoSimple(char c)
{
	return c >= '0' && c <= '9';
}

static bool EsLetraMayusculaSimple(char c)
{
	return c >= 'A' && c <= 'Z';
}

static bool EsLetraMinusculaSimple(char c)
{
	return c >= 'a' && c <= 'z';
}

static bool EsAlfaNumSimple(char c)
{
	return EsDigitoSimple(c) || EsLetraMayusculaSimple(c) || EsLetraMinusculaSimple(c);
}

static char AMayusculaSimple(char c)
{
	if (EsLetraMinusculaSimple(c))
	{
		return c - ('a' - 'A');
	}
	return c;
}

static std::string SanitizarSkuToken(const std::string& valor, const std::string& fallback)
{
	std::string out = "";
	for (size_t i = 0; i < valor.size(); ++i)
	{
		char c = valor[i];
		if (EsAlfaNumSimple(c))
		{
			out += AMayusculaSimple(c);
		}
	}
	if (out.size() == 0)
	{
		return fallback;
	}
	return out;
}

static std::string ConstruirSku(const std::string& codigo, const std::string& color, const std::string& talle)
{
	std::string cod = SanitizarSkuToken(codigo, "PRD");
	std::string col = SanitizarSkuToken(color, "NA");
	std::string tal = SanitizarSkuToken(talle, "UNI");
	return cod + "-" + col + "-" + tal;
}

class VariantEditorDialog : public wxDialog
{
private:
	wxTextCtrl* m_txtColor;
	wxTextCtrl* m_txtTalle;
	wxTextCtrl* m_txtStock;
	wxTextCtrl* m_txtLargo;
	wxTextCtrl* m_txtAncho;
	wxTextCtrl* m_txtPrecioOverride;
	wxCheckBox* m_chkActiva;
	std::string m_codigoProducto;
	
	bool ParseFloat(const wxString& s, float& out) const
	{
		std::stringstream ss;
		ss << s.ToStdString();
		ss >> out;
		return !ss.fail() && ss.eof();
	}
	
	bool ParseInt(const wxString& s, int& out) const
	{
		std::stringstream ss;
		ss << s.ToStdString();
		ss >> out;
		return !ss.fail() && ss.eof();
	}
	
public:
	VariantEditorDialog(wxWindow* parent, const std::string& codigoProducto, const ProductVariant* original)
		: wxDialog(parent,
				   wxID_ANY,
				   original ? "Editar variante" : "Agregar variante",
				   wxDefaultPosition,
				   wxDefaultSize,
				   wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER),
		m_txtColor(NULL),
		m_txtTalle(NULL),
		m_txtStock(NULL),
		m_txtLargo(NULL),
		m_txtAncho(NULL),
		m_txtPrecioOverride(NULL),
		m_chkActiva(NULL),
		m_codigoProducto(codigoProducto)
	{
		wxBoxSizer* sMain = new wxBoxSizer(wxVERTICAL);
		wxFlexGridSizer* fg = new wxFlexGridSizer(0, 2, 6, 6);
		fg->AddGrowableCol(1, 1);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Color"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtColor = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtColor, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Talle"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtTalle = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtTalle, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Stock"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtStock = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtStock, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Largo"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtLargo = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtLargo, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Ancho"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtAncho = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtAncho, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Precio override (opcional)"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtPrecioOverride = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtPrecioOverride, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Activa"), 0, wxALIGN_CENTER_VERTICAL);
		m_chkActiva = new wxCheckBox(this, wxID_ANY, "");
		m_chkActiva->SetValue(true);
		fg->Add(m_chkActiva, 1, wxEXPAND);
		
		sMain->Add(fg, 1, wxALL | wxEXPAND, 8);
		sMain->Add(CreateSeparatedButtonSizer(wxOK | wxCANCEL), 0, wxALL | wxEXPAND, 8);
		SetSizerAndFit(sMain);
		
		if (original != NULL)
		{
			m_txtColor->SetValue(original->VerColor());
			m_txtTalle->SetValue(original->VerTalle());
			m_txtStock->SetValue(wxString::Format("%d", original->VerStock()));
			m_txtLargo->SetValue(wxString::Format("%.2f", original->VerLargo()));
			m_txtAncho->SetValue(wxString::Format("%.2f", original->VerAncho()));
			if (original->TienePrecioVentaOverride())
			{
				m_txtPrecioOverride->SetValue(wxString::Format("%.2f", original->VerPrecioVentaOverride()));
			}
			m_chkActiva->SetValue(original->EstaActiva());
		}
	}
	
	bool ConstruirVariante(ProductVariant& outVariante, wxString& error) const
	{
		std::string color = m_txtColor->GetValue().ToStdString();
		std::string talle = m_txtTalle->GetValue().ToStdString();
		int stock = 0;
		float largo = 0.0f;
		float ancho = 0.0f;
		
		if (color.size() == 0 || talle.size() == 0)
		{
			error = "Color y talle son obligatorios.";
			return false;
		}
		if (!ParseInt(m_txtStock->GetValue(), stock) || stock < 0)
		{
			error = "Stock invalido (>= 0).";
			return false;
		}
		if (!ParseFloat(m_txtLargo->GetValue(), largo) || largo < 0.0f)
		{
			error = "Largo invalido (>= 0).";
			return false;
		}
		if (!ParseFloat(m_txtAncho->GetValue(), ancho) || ancho < 0.0f)
		{
			error = "Ancho invalido (>= 0).";
			return false;
		}
		
		std::string skuGenerado = ConstruirSku(m_codigoProducto, color, talle);
		outVariante = ProductVariant(skuGenerado, color, talle, stock, largo, ancho);
		
		std::string precioOverrideTxt = m_txtPrecioOverride->GetValue().ToStdString();
		if (precioOverrideTxt.size() > 0)
		{
			float precioOverride = 0.0f;
			if (!ParseFloat(m_txtPrecioOverride->GetValue(), precioOverride) || precioOverride < 0.0f)
			{
				error = "Precio override invalido (>= 0) o vacio.";
				return false;
			}
			outVariante.CambiarPrecioVentaOverride(precioOverride);
		}
		
		outVariante.CambiarActiva(m_chkActiva->GetValue());
		return true;
	}
};

ProductDialogGUI::ProductDialogGUI(wxWindow* parent,
								   SistemaVentas* sistema,
								   const Producto* productoEditar,
								   const std::string& claveMaestraSesion)
	: ProductDialog(parent),
	m_sistema(sistema),
	m_edicion(false),
	m_original("", "", "", "", "", "", 0.0f, 0.0f, true),
	m_claveMaestraSesion(claveMaestraSesion),
	m_huboCambiosCatalogo(false)
{
	ConfigurarFormularioCatalogoPro();
	
	if (productoEditar != NULL)
	{
		m_edicion = true;
		m_original = *productoEditar;
		
		lblTitulo->SetLabel("Editar producto");
		txtCode->SetValue(m_original.VerCodigo());
		txtCode->Enable(false);
		
		txtNombre->SetValue(m_original.VerNombre());
		txtTipo->SetValue(m_original.VerTipo());
		txtGenero->SetValue(m_original.VerGenero());
		txtPrecioCompra->SetValue(wxString::Format("%.2f", m_original.VerPrecioCompra()));
		txtPrecioVenta->SetValue(wxString::Format("%.2f", m_original.VerPrecioVenta()));
		txtDescripcion->SetValue(m_original.VerDescripcion());
		btnActivo->SetValue(m_original.EstaActivo());
		RefrescarCategorias(m_original.VerCategoria());
		
		m_variantesTrabajo = m_original.VerVariantes();
	}
	else
	{
		m_edicion = false;
		lblTitulo->SetLabel("Nuevo producto");
		txtCode->Enable(true);
		txtPrecioCompra->SetValue("0");
		txtPrecioVenta->SetValue("0");
		txtGenero->SetValue("");
		txtTipo->SetValue("");
		txtDescripcion->SetValue("");
		btnActivo->SetValue(true);
		RefrescarCategorias("");
	}
	
	RefrescarListaVariantes();
}

bool ProductDialogGUI::ParseFloat(const wxString& s, float& out) const
{
	std::stringstream ss;
	ss << s.ToStdString();
	ss >> out;
	return !ss.fail() && ss.eof();
}

bool ProductDialogGUI::ParseInt(const wxString& s, int& out) const
{
	std::stringstream ss;
	ss << s.ToStdString();
	ss >> out;
	return !ss.fail() && ss.eof();
}

bool ProductDialogGUI::SolicitarClaveMaestra(std::string& claveMaestra)
{
	if (m_sistema->UsuarioActualEsAdmin())
	{
		claveMaestra = "";
		return true;
	}
	
	if (m_claveMaestraSesion.size() > 0 && m_sistema->EsClaveMaestraValida(m_claveMaestraSesion))
	{
		claveMaestra = m_claveMaestraSesion;
		return true;
	}
	
	wxTextEntryDialog dlgClave(this,
							   "Ingresa clave maestra para continuar:",
							   "Permiso requerido",
							   "",
							   wxOK | wxCANCEL | wxTE_PASSWORD);
	if (dlgClave.ShowModal() != wxID_OK)
	{
		return false;
	}
	
	claveMaestra = dlgClave.GetValue().ToStdString();
	if (!m_sistema->EsClaveMaestraValida(claveMaestra))
	{
		wxMessageBox("Clave maestra incorrecta.", "Permisos", wxOK | wxICON_ERROR, this);
		return false;
	}
	
	m_claveMaestraSesion = claveMaestra;
	return true;
}

void ProductDialogGUI::RefrescarCategorias(const std::string& categoriaSeleccionada)
{
	choiceCategoria->Clear();
	
	const std::vector<Category>& categorias = m_sistema->VerCategorias();
	for (size_t i = 0; i < categorias.size(); ++i)
	{
		if (!categorias[i].EstaActiva()) continue;
		choiceCategoria->Append(categorias[i].VerName());
	}
	
	if (categoriaSeleccionada.size() > 0)
	{
		int idx = choiceCategoria->FindString(categoriaSeleccionada);
		if (idx == wxNOT_FOUND)
		{
			choiceCategoria->Append(categoriaSeleccionada);
			idx = choiceCategoria->GetCount() - 1;
		}
		choiceCategoria->SetSelection(idx);
	}
	else if (choiceCategoria->GetCount() > 0)
	{
		choiceCategoria->SetSelection(0);
	}
}

void ProductDialogGUI::ConfigurarFormularioCatalogoPro()
{
	lblTitulo->SetLabel("Productos - Catalogo Pro");
	lblCode->SetLabel("Codigo (style)");
	lblNombre->SetLabel("Nombre");
	lblTipo->SetLabel("Tipo");
	lblGenero->SetLabel("Genero");
	lblPrecioCompra->SetLabel("Precio compra");
	lblPrecioVenta->SetLabel("Precio venta base");
	
	lblStock->Hide();
	txtStock->Hide();
	lblColores->Hide();
	txtColor->Hide();
	lblTalles->Hide();
	txtTalle->Hide();
	lblLargo->Hide();
	txtLargo->Hide();
	lblAncho->Hide();
	txtAncho->Hide();
	
	ConfigurarListaVariantes();
	
	this->Connect(wxEVT_CLOSE_WINDOW, wxCloseEventHandler(ProductDialogGUI::OnCloseDialog), NULL, this);
	
	SetMinSize(wxSize(720, 640));
	Layout();
}

void ProductDialogGUI::ConfigurarListaVariantes()
{
	listVariantes->ClearAll();
	listVariantes->InsertColumn(0, "SKU");
	listVariantes->InsertColumn(1, "Color");
	listVariantes->InsertColumn(2, "Talle");
	listVariantes->InsertColumn(3, "Stock");
	listVariantes->InsertColumn(4, "Largo");
	listVariantes->InsertColumn(5, "Ancho");
	listVariantes->InsertColumn(6, "PrecioVar");
	listVariantes->InsertColumn(7, "Activa");
	
	listVariantes->SetColumnWidth(0, 140);
	listVariantes->SetColumnWidth(1, 90);
	listVariantes->SetColumnWidth(2, 80);
	listVariantes->SetColumnWidth(3, 70);
	listVariantes->SetColumnWidth(4, 70);
	listVariantes->SetColumnWidth(5, 70);
	listVariantes->SetColumnWidth(6, 90);
	listVariantes->SetColumnWidth(7, 65);
}

void ProductDialogGUI::RefrescarListaVariantes()
{
	listVariantes->DeleteAllItems();
	for (size_t i = 0; i < m_variantesTrabajo.size(); ++i)
	{
		const ProductVariant& v = m_variantesTrabajo[i];
		long row = listVariantes->InsertItem((long)i, v.VerSku());
		listVariantes->SetItem(row, 1, v.VerColor());
		listVariantes->SetItem(row, 2, v.VerTalle());
		listVariantes->SetItem(row, 3, wxString::Format("%d", v.VerStock()));
		listVariantes->SetItem(row, 4, wxString::Format("%.2f", v.VerLargo()));
		listVariantes->SetItem(row, 5, wxString::Format("%.2f", v.VerAncho()));
		
		if (v.TienePrecioVentaOverride())
		{
			listVariantes->SetItem(row, 6, wxString::Format("%.2f", v.VerPrecioVentaOverride()));
		}
		else
		{
			listVariantes->SetItem(row, 6, "-");
		}
		
		listVariantes->SetItem(row, 7, v.EstaActiva() ? "Si" : "No");
	}
}

bool ProductDialogGUI::ObtenerSkuSeleccionado(std::string& sku) const
{
	long sel = listVariantes->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
	if (sel == -1) return false;
	sku = listVariantes->GetItemText(sel, 0).ToStdString();
	return true;
}

bool ProductDialogGUI::AbrirEditorVariante(ProductVariant& variante, bool edicion)
{
	ProductVariant base = variante;
	std::string codigoProducto = txtCode->GetValue().ToStdString();
	while (true)
	{
		VariantEditorDialog dlg(this, codigoProducto, edicion ? &base : NULL);
		if (dlg.ShowModal() != wxID_OK)
		{
			return false;
		}
		
		ProductVariant nueva("", "", "", 0, 0.0f, 0.0f);
		wxString error;
		if (dlg.ConstruirVariante(nueva, error))
		{
			variante = nueva;
			return true;
		}
		
		wxMessageBox(error, "Validacion", wxOK | wxICON_WARNING, this);
	}
}

void ProductDialogGUI::OnAgregarVarianteClick(wxCommandEvent& event)
{
	ProductVariant nueva("", "", "", 0, 0.0f, 0.0f);
	if (!AbrirEditorVariante(nueva, false))
	{
		return;
	}
	
	for (size_t i = 0; i < m_variantesTrabajo.size(); ++i)
	{
		if (m_variantesTrabajo[i].VerSku() == nueva.VerSku())
		{
			wxMessageBox("El SKU ya existe en este producto.", "Variante",
						 wxOK | wxICON_WARNING, this);
			return;
		}
		if (m_variantesTrabajo[i].VerColor() == nueva.VerColor() &&
			m_variantesTrabajo[i].VerTalle() == nueva.VerTalle())
		{
			wxMessageBox("Ya existe la combinacion Color + Talle.", "Variante",
						 wxOK | wxICON_WARNING, this);
			return;
		}
	}
	
	m_variantesTrabajo.push_back(nueva);
	RefrescarListaVariantes();
}

void ProductDialogGUI::OnEditarVarianteClick(wxCommandEvent& event)
{
	std::string sku;
	if (!ObtenerSkuSeleccionado(sku))
	{
		wxMessageBox("Selecciona una variante.", "Editar variante",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	size_t idx = 0;
	bool found = false;
	for (size_t i = 0; i < m_variantesTrabajo.size(); ++i)
	{
		if (m_variantesTrabajo[i].VerSku() == sku)
		{
			idx = i;
			found = true;
			break;
		}
	}
	if (!found) return;
	
	ProductVariant editada = m_variantesTrabajo[idx];
	if (!AbrirEditorVariante(editada, true))
	{
		return;
	}
	
	for (size_t i = 0; i < m_variantesTrabajo.size(); ++i)
	{
		if (i == idx) continue;
		if (m_variantesTrabajo[i].VerSku() == editada.VerSku())
		{
			wxMessageBox("El SKU ya existe en otra variante.", "Editar variante",
						 wxOK | wxICON_WARNING, this);
			return;
		}
		if (m_variantesTrabajo[i].VerColor() == editada.VerColor() &&
			m_variantesTrabajo[i].VerTalle() == editada.VerTalle())
		{
			wxMessageBox("Ya existe la combinacion Color + Talle.", "Editar variante",
						 wxOK | wxICON_WARNING, this);
			return;
		}
	}
	
	m_variantesTrabajo[idx] = editada;
	RefrescarListaVariantes();
}

void ProductDialogGUI::OnQuitarVarianteClick(wxCommandEvent& event)
{
	std::string sku;
	if (!ObtenerSkuSeleccionado(sku))
	{
		wxMessageBox("Selecciona una variante.", "Quitar variante",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	int r = wxMessageBox("Quitar variante seleccionada?", "Quitar variante",
						 wxYES_NO | wxICON_QUESTION, this);
	if (r != wxYES) return;
	
	for (size_t i = 0; i < m_variantesTrabajo.size(); ++i)
	{
		if (m_variantesTrabajo[i].VerSku() == sku)
		{
			m_variantesTrabajo.erase(m_variantesTrabajo.begin() + i);
			break;
		}
	}
	
	RefrescarListaVariantes();
}

void ProductDialogGUI::OnGestionCategoriasClick(wxCommandEvent& event)
{
	std::string claveMaestra = "";
	if (!SolicitarClaveMaestra(claveMaestra))
	{
		return;
	}
	
	wxArrayString acciones;
	acciones.Add("Agregar categoria");
	acciones.Add("Activar / desactivar categoria");
	acciones.Add("Eliminar categoria");
	
	wxSingleChoiceDialog dlgAccion(this,
								   "Selecciona una accion para categorias.",
								   "Categorias",
								   acciones);
	if (dlgAccion.ShowModal() != wxID_OK)
	{
		return;
	}
	
	std::string categoriaAntes = "";
	if (choiceCategoria->GetSelection() != wxNOT_FOUND)
	{
		categoriaAntes = choiceCategoria->GetStringSelection().ToStdString();
	}
	
	int accion = dlgAccion.GetSelection();
	if (accion == 0)
	{
		wxTextEntryDialog dlgNombre(this, "Nombre de la nueva categoria:", "Agregar categoria");
		if (dlgNombre.ShowModal() != wxID_OK) return;
		
		std::string nombre = dlgNombre.GetValue().ToStdString();
		if (nombre.size() == 0)
		{
			wxMessageBox("El nombre no puede estar vacio.", "Categorias",
						 wxOK | wxICON_WARNING, this);
			return;
		}
		
		int r = wxMessageBox("La categoria estara activa?", "Estado categoria",
							 wxYES_NO | wxICON_QUESTION, this);
		bool activa = (r == wxYES);
		
		if (!m_sistema->AgregarCategoria(nombre, activa, claveMaestra))
		{
			wxMessageBox("No se pudo agregar la categoria (puede estar repetida).", "Categorias",
						 wxOK | wxICON_ERROR, this);
			return;
		}
		
		RefrescarCategorias(nombre);
		return;
	}
	
	const std::vector<Category>& categorias = m_sistema->VerCategorias();
	if (categorias.size() == 0)
	{
		wxMessageBox("No hay categorias cargadas.", "Categorias",
					 wxOK | wxICON_INFORMATION, this);
		RefrescarCategorias(categoriaAntes);
		return;
	}
	
	wxArrayString items;
	for (size_t i = 0; i < categorias.size(); ++i)
	{
		std::string estado = categorias[i].EstaActiva() ? "Activa" : "Inactiva";
		std::string item = categorias[i].VerName() + " [" + estado + "]";
		items.Add(item.c_str());
	}
	
	wxSingleChoiceDialog dlgCategoria(this,
									  "Selecciona una categoria.",
									  "Categorias",
									  items);
	if (dlgCategoria.ShowModal() != wxID_OK)
	{
		RefrescarCategorias(categoriaAntes);
		return;
	}
	
	int idxSel = dlgCategoria.GetSelection();
	if (idxSel < 0 || idxSel >= static_cast<int>(categorias.size()))
	{
		RefrescarCategorias(categoriaAntes);
		return;
	}
	
	const Category& cat = categorias[(size_t)idxSel];
	if (accion == 1)
	{
		bool nuevoEstado = !cat.EstaActiva();
		if (!m_sistema->CambiarActivoCategoria(cat.VerId(), nuevoEstado, claveMaestra))
		{
			wxMessageBox("No se pudo actualizar el estado.", "Categorias",
						 wxOK | wxICON_ERROR, this);
		}
		else
		{
			wxMessageBox(nuevoEstado ? "Categoria activada." : "Categoria desactivada.",
						 "Categorias", wxOK | wxICON_INFORMATION, this);
		}
		RefrescarCategorias(categoriaAntes);
		return;
	}
	
	std::vector<Producto> productosAfectados = m_sistema->VerProductosPorCategoria(cat.VerId());
	std::stringstream msg;
	msg << "Estas por eliminar la categoria \"" << cat.VerName() << "\".\n";
	if (productosAfectados.size() > 0)
	{
		msg << "\nTambien se eliminaran " << productosAfectados.size() << " producto(s):\n";
		for (size_t i = 0; i < productosAfectados.size(); ++i)
		{
			msg << " - [" << productosAfectados[i].VerCodigo() << "] "
				<< productosAfectados[i].VerNombre() << "\n";
		}
	}
	else
	{
		msg << "\nNo hay productos asociados a esta categoria.\n";
	}
	msg << "\nEsta accion NO se puede deshacer.\n\nContinuar?";
	
	int r = wxMessageBox(msg.str(), "Categorias",
						 wxYES_NO | wxICON_WARNING, this);
	if (r != wxYES)
	{
		RefrescarCategorias(categoriaAntes);
		return;
	}
	
	int productosEliminados = 0;
	if (!m_sistema->EliminarCategoria(cat.VerId(), claveMaestra, &productosEliminados))
	{
		wxMessageBox("No se pudo eliminar la categoria.\n"
					 "Verifica si alguno de esos productos esta siendo usado en el carrito actual.",
					 "Categorias", wxOK | wxICON_ERROR, this);
	}
	else
	{
		m_huboCambiosCatalogo = true;
		wxMessageBox(wxString::Format("Categoria eliminada.\nProductos eliminados en cadena: %d", productosEliminados),
					 "Categorias", wxOK | wxICON_INFORMATION, this);
		
		if (m_edicion)
		{
			bool sigueExistiendo = false;
			const std::vector<Producto>& productos = m_sistema->VerProductos();
			for (size_t i = 0; i < productos.size(); ++i)
			{
				if (productos[i].VerCodigo() == m_original.VerCodigo())
				{
					sigueExistiendo = true;
					break;
				}
			}
			
			if (!sigueExistiendo)
			{
				wxMessageBox("El producto que estabas editando fue eliminado por la cascada.\n"
							 "Se cerrara este formulario para refrescar el listado.",
							 "Categorias", wxOK | wxICON_INFORMATION, this);
				EndModal(wxID_APPLY);
				return;
			}
		}
	}
	
	std::string categoriaRefresco = categoriaAntes;
	if (categoriaRefresco.size() > 0)
	{
		bool existe = false;
		const std::vector<Category>& categoriasActuales = m_sistema->VerCategorias();
		for (size_t i = 0; i < categoriasActuales.size(); ++i)
		{
			if (categoriasActuales[i].VerName() == categoriaRefresco)
			{
				existe = true;
				break;
			}
		}
		if (!existe)
		{
			categoriaRefresco = "";
		}
	}
	RefrescarCategorias(categoriaRefresco);
}

void ProductDialogGUI::chkActivo(wxCommandEvent& event)
{
	event.Skip();
}

void ProductDialogGUI::OnSavepClick(wxCommandEvent& event)
{
	std::string claveMaestra = "";
	if (!SolicitarClaveMaestra(claveMaestra))
	{
		return;
	}
	
	std::string codigo = txtCode->GetValue().ToStdString();
	std::string nombre = txtNombre->GetValue().ToStdString();
	std::string tipo = txtTipo->GetValue().ToStdString();
	std::string genero = txtGenero->GetValue().ToStdString();
	std::string categoria = "";
	if (choiceCategoria->GetSelection() != wxNOT_FOUND)
	{
		categoria = choiceCategoria->GetStringSelection().ToStdString();
	}
	std::string descripcion = txtDescripcion->GetValue().ToStdString();
	bool activo = btnActivo->GetValue();
	
	float precioCompra = 0.0f;
	float precioVenta = 0.0f;
	
	if (codigo.size() == 0 || nombre.size() == 0)
	{
		wxMessageBox("Codigo y Nombre son obligatorios.", "Validacion",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	if (!ParseFloat(txtPrecioCompra->GetValue(), precioCompra) || precioCompra < 0.0f)
	{
		wxMessageBox("PrecioCompra invalido (debe ser >= 0).", "Validacion",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	if (!ParseFloat(txtPrecioVenta->GetValue(), precioVenta) || precioVenta <= 0.0f)
	{
		wxMessageBox("PrecioVenta invalido (debe ser > 0).", "Validacion",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	if (m_variantesTrabajo.size() == 0)
	{
		wxMessageBox("Debes cargar al menos una variante.", "Validacion",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	if (categoria.size() == 0)
	{
		wxMessageBox("Debes seleccionar una categoria.", "Validacion",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	Producto p(codigo,
			   nombre,
			   descripcion,
			   categoria,
			   tipo,
			   genero,
			   precioCompra,
			   precioVenta,
			   activo);
	
	for (size_t i = 0; i < m_variantesTrabajo.size(); ++i)
	{
		if (!p.AgregarVariante(m_variantesTrabajo[i]))
		{
			wxMessageBox("Hay variantes repetidas (SKU o Color+Talle).", "Validacion",
						 wxOK | wxICON_WARNING, this);
			return;
		}
	}
	
	bool ok = false;
	if (m_edicion)
	{
		ok = m_sistema->ModificarProducto(p, claveMaestra);
	}
	else
	{
		ok = m_sistema->AgregarProducto(p, claveMaestra);
	}
	
	if (!ok)
	{
		wxMessageBox("No se pudo guardar el producto (codigo, SKU o variantes en conflicto).", "Error",
					 wxOK | wxICON_ERROR, this);
		return;
	}
	
	EndModal(wxID_OK);
}

void ProductDialogGUI::OnCancelpClick(wxCommandEvent& event)
{
	if (m_huboCambiosCatalogo)
	{
		EndModal(wxID_APPLY);
		return;
	}
	EndModal(wxID_CANCEL);
}

void ProductDialogGUI::OnCloseDialog(wxCloseEvent& event)
{
	if (IsModal())
	{
		if (m_huboCambiosCatalogo)
		{
			EndModal(wxID_APPLY);
			return;
		}
		EndModal(wxID_CANCEL);
		return;
	}
	event.Skip();
}
