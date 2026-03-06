#include "SalesDialogGUI.h"

#include <wx/msgdlg.h>
#include <wx/sizer.h>
#include <wx/textdlg.h>

#include <cstdlib>
#include <sstream>
#include <vector>

static bool ContainsString(const std::vector<std::string>& v, const std::string& val)
{
	for (size_t i = 0; i < v.size(); ++i)
	{
		if (v[i] == val) return true;
	}
	return false;
}

static std::string ToLower(const std::string& s)
{
	std::string out = s;
	for (size_t i = 0; i < out.size(); ++i)
	{
		char c = out[i];
		if (c >= 'A' && c <= 'Z')
		{
			out[i] = c + ('a' - 'A');
		}
	}
	return out;
}

static bool ContainsTextInsensitive(const std::string& text, const std::string& filter)
{
	if (filter.size() == 0) return true;
	return ToLower(text).find(ToLower(filter)) != std::string::npos;
}

static bool EsNumero(const std::string& s)
{
	if (s.size() == 0) return false;
	for (size_t i = 0; i < s.size(); ++i)
	{
		if (s[i] < '0' || s[i] > '9') return false;
	}
	return true;
}

static bool ValidarFormatoFechaHoraVenta(const std::string& texto, std::string& error)
{
	std::stringstream ss(texto);
	std::string fecha;
	std::string hora;
	std::string extra;
	ss >> fecha >> hora >> extra;
	if (fecha.size() == 0 || hora.size() == 0 || extra.size() > 0)
	{
		error = "Formato invalido. Usa: dd/mm/aaaa HH:MM";
		return false;
	}

	std::vector<std::string> f;
	{
		std::stringstream sf(fecha);
		std::string p;
		while (std::getline(sf, p, '/')) f.push_back(p);
	}
	if (f.size() != 3 || !EsNumero(f[0]) || !EsNumero(f[1]) || !EsNumero(f[2]))
	{
		error = "Fecha invalida. Usa: dd/mm/aaaa";
		return false;
	}

	int dia = atoi(f[0].c_str());
	int mes = atoi(f[1].c_str());
	int anio = atoi(f[2].c_str());
	if (dia < 1 || dia > 31 || mes < 1 || mes > 12 || anio < 1)
	{
		error = "Fecha fuera de rango. Dia 1-31, mes 1-12.";
		return false;
	}

	std::vector<std::string> h;
	{
		std::stringstream sh(hora);
		std::string p;
		while (std::getline(sh, p, ':')) h.push_back(p);
	}
	if (h.size() != 2 || !EsNumero(h[0]) || !EsNumero(h[1]))
	{
		error = "Hora invalida. Usa: HH:MM (por ejemplo 14:30).";
		return false;
	}

	int hh = atoi(h[0].c_str());
	int mm = atoi(h[1].c_str());
	if (hh < 0 || hh > 23 || mm < 0 || mm > 59)
	{
		error = "Hora fuera de rango. Hora 0-23 y minutos 0-59.";
		return false;
	}

	return true;
}

static void SeleccionarProductoEnLista(wxListCtrl* list, const std::string& codigo)
{
	if (list == NULL) return;
	for (long i = 0; i < list->GetItemCount(); ++i)
	{
		if (list->GetItemText(i, 0).ToStdString() == codigo)
		{
			list->SetItemState(i, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
			list->EnsureVisible(i);
			break;
		}
	}
}

SalesDialogGUI::SalesDialogGUI(wxWindow* parent, SistemaVentas* sistema)
	: SalesDialogBase(parent),
	m_sistema(sistema),
	m_filtro(""),
	m_codigoProductoSeleccionado(""),
	m_ventasFiltradas(),
	m_txtFiltroVentas(NULL),
	m_txtFechaDesde(NULL),
	m_txtFechaHasta(NULL),
	m_btnAplicarFiltroVentas(NULL),
	m_btnLimpiarFiltroVentas(NULL),
	m_btnVerDetalleVenta(NULL),
	m_lblVentasFiltradas(NULL),
	m_lblLineasFiltradas(NULL),
	m_lblUnidadesFiltradas(NULL),
	m_lblTotalCobradoFiltrado(NULL),
	m_lblTotalCostoFiltrado(NULL),
	m_lblTotalGananciaFiltrado(NULL),
	m_lblPromedioCobradoFiltrado(NULL),
	m_lblPromedioCostoFiltrado(NULL),
	m_lblPromedioGananciaFiltrado(NULL),
	m_lblTotalCobradoCarrito(NULL),
	m_lblTotalCostoCarrito(NULL)
{
	m_spnCant->SetRange(1, 9999);
	m_spnCant->SetValue(1);
	m_txtBuscar->SetHint("codigo, nombre, categoria, tipo");
	m_txtBuscar->SetWindowStyleFlag(m_txtBuscar->GetWindowStyleFlag() | wxTE_PROCESS_ENTER);

	ConstruirPanelAnalitica();
	ConfigurarListas();
	RefrescarProductos();
	RefrescarCarrito();
	RefrescarHistorial();

	if (m_btnAplicarFiltroVentas != NULL)
	{
		m_btnAplicarFiltroVentas->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(SalesDialogGUI::OnAplicarFiltroVentasClick), NULL, this);
	}
	
	if (m_btnLimpiarFiltroVentas != NULL)
	{
		m_btnLimpiarFiltroVentas->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(SalesDialogGUI::OnLimpiarFiltroVentasClick), NULL, this);
	}
	
	if (m_txtFechaDesde != NULL)
	{
		m_txtFechaDesde->Connect(wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(SalesDialogGUI::OnFechaDesdeEnter), NULL, this);
	}
	if (m_txtFechaHasta != NULL)
	{
		m_txtFechaHasta->Connect(wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(SalesDialogGUI::OnFechaHastaEnter), NULL, this);
	}
	if (m_txtFiltroVentas != NULL)
	{
		m_txtFiltroVentas->Connect(wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(SalesDialogGUI::OnFiltroVentasEnter), NULL, this);
	}
	
	if (m_btnVerDetalleVenta != NULL)
	{
		m_btnVerDetalleVenta->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(SalesDialogGUI::OnVerDetalleVentaClick), NULL, this);
	}
	
}

void SalesDialogGUI::OnFiltrarProductosClick(wxCommandEvent& event)
{
	m_filtro = m_txtBuscar->GetValue().ToStdString();
	RefrescarProductos();
}

void SalesDialogGUI::OnFiltrarProductosEnter(wxCommandEvent& event)
{
	m_filtro = m_txtBuscar->GetValue().ToStdString();
	RefrescarProductos();
}

void SalesDialogGUI::OnProductoSeleccionado(wxListEvent& event)
{
	std::string codigo;
	if (ObtenerCodigoSeleccionadoProductos(codigo))
	{
		m_codigoProductoSeleccionado = codigo;
	}
	RefrescarSelectorVariantes();
}

void SalesDialogGUI::OnColorSeleccionado(wxCommandEvent& event)
{
	RefrescarTallesPorColor();
}

void SalesDialogGUI::OnTalleSeleccionado(wxCommandEvent& event)
{
	std::string codigo;
	std::string sku;
	if (ObtenerSeleccionVariante(codigo, sku))
	{
		const std::vector<Producto>& v = m_sistema->VerProductos();
		for (size_t i = 0; i < v.size(); ++i)
		{
			if (v[i].VerCodigo() == codigo)
			{
				int stock = v[i].VerStockPorSku(sku);
				m_lblStockVariante->SetLabel(wxString::Format("Stock variante: %d", stock));
				m_spnCant->SetRange(1, stock > 0 ? stock : 1);
				if (m_spnCant->GetValue() > (stock > 0 ? stock : 1))
				{
					m_spnCant->SetValue(stock > 0 ? stock : 1);
				}
				break;
			}
		}
	}
}

void SalesDialogGUI::OnAgregarCarritoClick(wxCommandEvent& event)
{
	std::string codigo;
	std::string sku;
	if (!ObtenerSeleccionVariante(codigo, sku))
	{
		wxMessageBox("Selecciona producto, color y talle.", "Venta", wxOK | wxICON_WARNING, this);
		return;
	}
	
	int cant = m_spnCant->GetValue();
	bool ok = m_sistema->AgregarAlCarrito(codigo, sku, cant);
	if (!ok)
	{
		wxMessageBox("No se pudo agregar (stock insuficiente, variante inactiva o datos invalidos).",
					 "Carrito", wxOK | wxICON_ERROR, this);
		return;
	}
	
	RefrescarCarrito();
	RefrescarProductos();
	SeleccionarProductoEnLista(m_lstProductos, codigo);
	RefrescarSelectorVariantes();
}

void SalesDialogGUI::OnCancelarVentaClick(wxCommandEvent& event)
{
	int r = wxMessageBox("Cancelar la venta? (se vacia el carrito)", "Cancelar",
						 wxYES_NO | wxICON_QUESTION, this);
	if (r != wxYES) return;
	
	m_sistema->VaciarCarrito();
	RefrescarCarrito();
}

void SalesDialogGUI::OnFinalizarCompraClick(wxCommandEvent& event)
{
	wxTextEntryDialog dlg(this,
						  "Ingresa fecha y hora de venta.\nFormato: dd/mm/aaaa HH:MM",
						  "Confirmar compra",
						  "",
						  wxOK | wxCANCEL);
	if (dlg.ShowModal() != wxID_OK) return;
	
	std::string fechaHora = dlg.GetValue().ToStdString();
	std::string errorFormato;
	if (!ValidarFormatoFechaHoraVenta(fechaHora, errorFormato))
	{
		wxMessageBox(errorFormato, "Formato de fecha/hora", wxOK | wxICON_WARNING, this);
		return;
	}
	
	bool ok = m_sistema->ConfirmarCompra(fechaHora);
	if (!ok)
	{
		wxMessageBox("No se pudo confirmar (carrito vacio, stock invalido o fecha/hora con formato incorrecto).",
					 "Confirmar", wxOK | wxICON_ERROR, this);
		return;
	}
	
	wxMessageBox("Venta registrada.", "Confirmar", wxOK | wxICON_INFORMATION, this);
	RefrescarProductos();
	RefrescarCarrito();
	RefrescarHistorial();
}

void SalesDialogGUI::OnRefrescarHistorialClick(wxCommandEvent& event)
{
	RefrescarHistorial();
}

void SalesDialogGUI::OnAplicarFiltroVentasClick(wxCommandEvent& event)
{
	RefrescarHistorial();
}

void SalesDialogGUI::OnLimpiarFiltroVentasClick(wxCommandEvent& event)
{
	if (m_txtFiltroVentas != NULL) m_txtFiltroVentas->SetValue("");
	if (m_txtFechaDesde != NULL) m_txtFechaDesde->SetValue("");
	if (m_txtFechaHasta != NULL) m_txtFechaHasta->SetValue("");
	RefrescarHistorial();
}

void SalesDialogGUI::OnFechaDesdeEnter(wxCommandEvent& event)
{
	RefrescarHistorial();
}

void SalesDialogGUI::OnFechaHastaEnter(wxCommandEvent& event)
{
	RefrescarHistorial();
}

void SalesDialogGUI::OnFiltroVentasEnter(wxCommandEvent& event)
{
	RefrescarHistorial();
}

void SalesDialogGUI::OnVerDetalleVentaClick(wxCommandEvent& event)
{
	MostrarDetalleVentaSeleccionada();
}

void SalesDialogGUI::OnHistorialActivado(wxListEvent& event)
{
	MostrarDetalleVentaSeleccionada();
}

void SalesDialogGUI::OnEliminarVentaClick(wxCommandEvent& event)
{
	int numeroVenta = 0;
	if (!ObtenerNumeroVentaSeleccionada(numeroVenta))
	{
		wxMessageBox("Selecciona una venta del historial.", "Eliminar venta", wxOK | wxICON_WARNING, this);
		return;
	}
	
	int r = wxMessageBox("Eliminar la venta seleccionada? Esta accion no se puede deshacer.",
						 "Eliminar venta", wxYES_NO | wxICON_QUESTION, this);
	if (r != wxYES) return;
	
	std::string claveMaestra = "";
	if (!m_sistema->UsuarioActualEsAdmin())
	{
		wxTextEntryDialog dlgClave(this,
								   "No sos admin. Ingresa clave maestra para eliminar ventas:",
								   "Permiso requerido",
								   "",
								   wxOK | wxCANCEL | wxTE_PASSWORD);
		if (dlgClave.ShowModal() != wxID_OK) return;
		
		claveMaestra = dlgClave.GetValue().ToStdString();
		if (!m_sistema->EsClaveMaestraValida(claveMaestra))
		{
			wxMessageBox("Clave maestra incorrecta.", "Permisos", wxOK | wxICON_ERROR, this);
			return;
		}
	}
	
	if (!m_sistema->EliminarVenta(numeroVenta, claveMaestra))
	{
		wxMessageBox("No se pudo eliminar la venta.", "Eliminar venta", wxOK | wxICON_ERROR, this);
		return;
	}
	
	RefrescarHistorial();
}

void SalesDialogGUI::ConstruirPanelAnalitica()
{
	wxBoxSizer* sizerPrincipal = dynamic_cast<wxBoxSizer*>(GetSizer());
	if (sizerPrincipal == NULL) return;

	wxBoxSizer* sizerTotalesCarrito = dynamic_cast<wxBoxSizer*>(m_btnFinalizar->GetContainingSizer());
	if (sizerTotalesCarrito != NULL)
	{
		wxStaticText* lblCobrado = new wxStaticText(this, wxID_ANY, "Cobrado carrito:");
		m_lblTotalCobradoCarrito = new wxStaticText(this, wxID_ANY, "0.00");
		wxStaticText* lblCosto = new wxStaticText(this, wxID_ANY, "Costo carrito:");
		m_lblTotalCostoCarrito = new wxStaticText(this, wxID_ANY, "0.00");

		sizerTotalesCarrito->Insert(2, lblCobrado, 0, wxLEFT | wxRIGHT | wxALIGN_CENTER_VERTICAL, 5);
		sizerTotalesCarrito->Insert(3, m_lblTotalCobradoCarrito, 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 5);
		sizerTotalesCarrito->Insert(4, lblCosto, 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 5);
		sizerTotalesCarrito->Insert(5, m_lblTotalCostoCarrito, 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 5);
	}

	wxStaticBoxSizer* sizerFiltros = new wxStaticBoxSizer(wxVERTICAL, this, "Filtros de historial");
	wxBoxSizer* filaFiltros = new wxBoxSizer(wxHORIZONTAL);

	filaFiltros->Add(new wxStaticText(this, wxID_ANY, "Desde"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 5);
	m_txtFechaDesde = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(170, -1), wxTE_PROCESS_ENTER);
	m_txtFechaDesde->SetHint("dd/mm/aaaa HH:MM");
	filaFiltros->Add(m_txtFechaDesde, 0, wxRIGHT, 8);

	filaFiltros->Add(new wxStaticText(this, wxID_ANY, "Hasta"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 5);
	m_txtFechaHasta = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(170, -1), wxTE_PROCESS_ENTER);
	m_txtFechaHasta->SetHint("dd/mm/aaaa HH:MM");
	filaFiltros->Add(m_txtFechaHasta, 0, wxRIGHT, 8);

	filaFiltros->Add(new wxStaticText(this, wxID_ANY, "Texto"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 5);
	m_txtFiltroVentas = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
	m_txtFiltroVentas->SetHint("email, nro venta, fecha o SKU");
	filaFiltros->Add(m_txtFiltroVentas, 1, wxRIGHT, 8);

	m_btnAplicarFiltroVentas = new wxButton(this, wxID_ANY, "Aplicar filtros");
	filaFiltros->Add(m_btnAplicarFiltroVentas, 0, wxRIGHT, 5);
	m_btnLimpiarFiltroVentas = new wxButton(this, wxID_ANY, "Limpiar");
	filaFiltros->Add(m_btnLimpiarFiltroVentas, 0, 0, 5);

	sizerFiltros->Add(filaFiltros, 1, wxEXPAND | wxALL, 5);

	wxStaticBoxSizer* sizerResumen = new wxStaticBoxSizer(wxVERTICAL, this, "Resumen del filtro actual");
	wxBoxSizer* fila1 = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* fila2 = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* fila3 = new wxBoxSizer(wxHORIZONTAL);

	fila1->Add(new wxStaticText(this, wxID_ANY, "Ventas:"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 4);
	m_lblVentasFiltradas = new wxStaticText(this, wxID_ANY, "0");
	fila1->Add(m_lblVentasFiltradas, 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 16);

	fila1->Add(new wxStaticText(this, wxID_ANY, "Lineas:"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 4);
	m_lblLineasFiltradas = new wxStaticText(this, wxID_ANY, "0");
	fila1->Add(m_lblLineasFiltradas, 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 16);

	fila1->Add(new wxStaticText(this, wxID_ANY, "Unidades:"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 4);
	m_lblUnidadesFiltradas = new wxStaticText(this, wxID_ANY, "0");
	fila1->Add(m_lblUnidadesFiltradas, 0, wxALIGN_CENTER_VERTICAL, 0);

	fila2->Add(new wxStaticText(this, wxID_ANY, "Cobrado total:"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 4);
	m_lblTotalCobradoFiltrado = new wxStaticText(this, wxID_ANY, "0.00");
	fila2->Add(m_lblTotalCobradoFiltrado, 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 16);

	fila2->Add(new wxStaticText(this, wxID_ANY, "Costo total:"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 4);
	m_lblTotalCostoFiltrado = new wxStaticText(this, wxID_ANY, "0.00");
	fila2->Add(m_lblTotalCostoFiltrado, 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 16);

	fila2->Add(new wxStaticText(this, wxID_ANY, "Ganancia total:"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 4);
	m_lblTotalGananciaFiltrado = new wxStaticText(this, wxID_ANY, "0.00");
	fila2->Add(m_lblTotalGananciaFiltrado, 0, wxALIGN_CENTER_VERTICAL, 0);

	fila3->Add(new wxStaticText(this, wxID_ANY, "Prom. cobrado/venta:"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 4);
	m_lblPromedioCobradoFiltrado = new wxStaticText(this, wxID_ANY, "0.00");
	fila3->Add(m_lblPromedioCobradoFiltrado, 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 16);

	fila3->Add(new wxStaticText(this, wxID_ANY, "Prom. costo/venta:"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 4);
	m_lblPromedioCostoFiltrado = new wxStaticText(this, wxID_ANY, "0.00");
	fila3->Add(m_lblPromedioCostoFiltrado, 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 16);

	fila3->Add(new wxStaticText(this, wxID_ANY, "Prom. ganancia/venta:"), 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 4);
	m_lblPromedioGananciaFiltrado = new wxStaticText(this, wxID_ANY, "0.00");
	fila3->Add(m_lblPromedioGananciaFiltrado, 0, wxALIGN_CENTER_VERTICAL, 0);

	sizerResumen->Add(fila1, 0, wxLEFT | wxRIGHT | wxTOP, 5);
	sizerResumen->Add(fila2, 0, wxALL, 5);
	sizerResumen->Add(fila3, 0, wxLEFT | wxRIGHT | wxBOTTOM, 5);

	sizerPrincipal->Insert(7, sizerFiltros, 0, wxLEFT | wxRIGHT | wxEXPAND, 5);
	sizerPrincipal->Insert(8, sizerResumen, 0, wxLEFT | wxRIGHT | wxEXPAND, 5);

	wxBoxSizer* sizerBtnsHist = dynamic_cast<wxBoxSizer*>(m_btnRefrescarHist->GetContainingSizer());
	if (sizerBtnsHist != NULL)
	{
		m_btnVerDetalleVenta = new wxButton(this, wxID_ANY, "Ver detalle");
		sizerBtnsHist->Insert(1, m_btnVerDetalleVenta, 0, wxALL, 5);
	}

	Layout();
}

void SalesDialogGUI::ConfigurarListas()
{
	m_lstProductos->ClearAll();
	m_lstProductos->InsertColumn(0, "Codigo");
	m_lstProductos->InsertColumn(1, "Nombre");
	m_lstProductos->InsertColumn(2, "Categoria");
	m_lstProductos->InsertColumn(3, "Precio vta");
	m_lstProductos->InsertColumn(4, "Stock total");
	m_lstProductos->SetColumnWidth(0, 90);
	m_lstProductos->SetColumnWidth(1, 220);
	m_lstProductos->SetColumnWidth(2, 130);
	m_lstProductos->SetColumnWidth(3, 90);
	m_lstProductos->SetColumnWidth(4, 90);

	m_lstCarrito->ClearAll();
	m_lstCarrito->InsertColumn(0, "SKU");
	m_lstCarrito->InsertColumn(1, "Cant");
	m_lstCarrito->InsertColumn(2, "P. venta U.");
	m_lstCarrito->InsertColumn(3, "P. compra U.");
	m_lstCarrito->InsertColumn(4, "Cobrado");
	m_lstCarrito->InsertColumn(5, "Costo");
	m_lstCarrito->InsertColumn(6, "Ganancia");
	m_lstCarrito->SetColumnWidth(0, 170);
	m_lstCarrito->SetColumnWidth(1, 55);
	m_lstCarrito->SetColumnWidth(2, 85);
	m_lstCarrito->SetColumnWidth(3, 85);
	m_lstCarrito->SetColumnWidth(4, 90);
	m_lstCarrito->SetColumnWidth(5, 90);
	m_lstCarrito->SetColumnWidth(6, 90);

	m_lstHistorial->ClearAll();
	m_lstHistorial->InsertColumn(0, "Nro");
	m_lstHistorial->InsertColumn(1, "Fecha/hora");
	m_lstHistorial->InsertColumn(2, "Cliente");
	m_lstHistorial->InsertColumn(3, "Lineas");
	m_lstHistorial->InsertColumn(4, "Unidades");
	m_lstHistorial->InsertColumn(5, "Cobrado");
	m_lstHistorial->InsertColumn(6, "Costo");
	m_lstHistorial->InsertColumn(7, "Ganancia");
	m_lstHistorial->SetColumnWidth(0, 55);
	m_lstHistorial->SetColumnWidth(1, 140);
	m_lstHistorial->SetColumnWidth(2, 190);
	m_lstHistorial->SetColumnWidth(3, 65);
	m_lstHistorial->SetColumnWidth(4, 75);
	m_lstHistorial->SetColumnWidth(5, 95);
	m_lstHistorial->SetColumnWidth(6, 95);
	m_lstHistorial->SetColumnWidth(7, 95);
}

bool SalesDialogGUI::ObtenerCodigoSeleccionadoProductos(std::string& codigo) const
{
	long sel = m_lstProductos->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
	if (sel == -1) return false;
	codigo = m_lstProductos->GetItemText(sel, 0).ToStdString();
	return true;
}

bool SalesDialogGUI::ObtenerSeleccionVariante(std::string& codigoProducto, std::string& skuVariante) const
{
	if (!ObtenerCodigoSeleccionadoProductos(codigoProducto))
	{
		return false;
	}
	if (m_choiceColor->GetSelection() == wxNOT_FOUND || m_choiceTalle->GetSelection() == wxNOT_FOUND)
	{
		return false;
	}

	std::string color = m_choiceColor->GetStringSelection().ToStdString();
	std::string talle = m_choiceTalle->GetStringSelection().ToStdString();

	const std::vector<Producto>& productos = m_sistema->VerProductos();
	for (size_t i = 0; i < productos.size(); ++i)
	{
		if (productos[i].VerCodigo() != codigoProducto) continue;

		const std::vector<ProductVariant>& vars = productos[i].VerVariantes();
		for (size_t j = 0; j < vars.size(); ++j)
		{
			if (!vars[j].EstaActiva()) continue;
			if (vars[j].VerColor() == color && vars[j].VerTalle() == talle)
			{
				skuVariante = vars[j].VerSku();
				return true;
			}
		}
	}

	return false;
}

bool SalesDialogGUI::ObtenerNumeroVentaSeleccionada(int& numeroVenta) const
{
	long sel = m_lstHistorial->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
	if (sel == -1) return false;

	numeroVenta = atoi(m_lstHistorial->GetItemText(sel, 0).ToStdString().c_str());
	return numeroVenta > 0;
}

void SalesDialogGUI::RefrescarProductos()
{
	std::string codigoPrevio;
	ObtenerCodigoSeleccionadoProductos(codigoPrevio);
	if (codigoPrevio.size() == 0)
	{
		codigoPrevio = m_codigoProductoSeleccionado;
	}

	m_lstProductos->DeleteAllItems();

	const std::vector<Producto>& productos = m_sistema->VerProductos();
	long row = 0;
	for (size_t i = 0; i < productos.size(); ++i)
	{
		const Producto& p = productos[i];
		if (!p.EstaActivo()) continue;

		if (m_filtro.size() != 0)
		{
			if (!ContainsTextInsensitive(p.VerCodigo(), m_filtro) &&
				!ContainsTextInsensitive(p.VerNombre(), m_filtro) &&
				!ContainsTextInsensitive(p.VerCategoria(), m_filtro) &&
				!ContainsTextInsensitive(p.VerTipo(), m_filtro))
			{
				continue;
			}
		}

		long r = m_lstProductos->InsertItem(row, p.VerCodigo());
		m_lstProductos->SetItem(r, 1, p.VerNombre());
		m_lstProductos->SetItem(r, 2, p.VerCategoria());
		m_lstProductos->SetItem(r, 3, wxString::Format("%.2f", p.VerPrecioVenta()));
		m_lstProductos->SetItem(r, 4, wxString::Format("%d", p.VerStock()));
		row++;
	}

	if (codigoPrevio.size() > 0)
	{
		SeleccionarProductoEnLista(m_lstProductos, codigoPrevio);
	}

	if (m_lstProductos->GetSelectedItemCount() == 0 && m_lstProductos->GetItemCount() > 0)
	{
		m_lstProductos->SetItemState(0, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
		m_lstProductos->EnsureVisible(0);
	}

	std::string codigoSel;
	if (ObtenerCodigoSeleccionadoProductos(codigoSel))
	{
		m_codigoProductoSeleccionado = codigoSel;
	}

	RefrescarSelectorVariantes();
}

void SalesDialogGUI::RefrescarSelectorVariantes()
{
	m_choiceColor->Clear();
	m_choiceTalle->Clear();
	m_lblStockVariante->SetLabel("Stock variante: -");

	std::string codigo;
	if (!ObtenerCodigoSeleccionadoProductos(codigo))
	{
		return;
	}

	m_codigoProductoSeleccionado = codigo;

	const std::vector<Producto>& productos = m_sistema->VerProductos();
	for (size_t i = 0; i < productos.size(); ++i)
	{
		if (productos[i].VerCodigo() != codigo) continue;

		const std::vector<ProductVariant>& vars = productos[i].VerVariantes();
		std::vector<std::string> colores;
		for (size_t j = 0; j < vars.size(); ++j)
		{
			if (!vars[j].EstaActiva()) continue;
			if (!ContainsString(colores, vars[j].VerColor()))
			{
				colores.push_back(vars[j].VerColor());
			}
		}

		for (size_t j = 0; j < colores.size(); ++j)
		{
			m_choiceColor->Append(colores[j]);
		}

		if (m_choiceColor->GetCount() > 0)
		{
			m_choiceColor->SetSelection(0);
			RefrescarTallesPorColor();
		}
		break;
	}
}

void SalesDialogGUI::RefrescarTallesPorColor()
{
	m_choiceTalle->Clear();
	m_lblStockVariante->SetLabel("Stock variante: -");

	if (m_choiceColor->GetSelection() == wxNOT_FOUND)
	{
		return;
	}

	std::string codigo;
	if (!ObtenerCodigoSeleccionadoProductos(codigo))
	{
		return;
	}

	std::string color = m_choiceColor->GetStringSelection().ToStdString();
	const std::vector<Producto>& productos = m_sistema->VerProductos();

	for (size_t i = 0; i < productos.size(); ++i)
	{
		if (productos[i].VerCodigo() != codigo) continue;

		const std::vector<ProductVariant>& vars = productos[i].VerVariantes();
		for (size_t j = 0; j < vars.size(); ++j)
		{
			if (!vars[j].EstaActiva()) continue;
			if (vars[j].VerColor() == color)
			{
				m_choiceTalle->Append(vars[j].VerTalle());
			}
		}

		if (m_choiceTalle->GetCount() > 0)
		{
			m_choiceTalle->SetSelection(0);
			std::string sku;
			std::string codigoProducto;
			if (ObtenerSeleccionVariante(codigoProducto, sku))
			{
				int stock = productos[i].VerStockPorSku(sku);
				m_lblStockVariante->SetLabel(wxString::Format("Stock variante: %d", stock));
				m_spnCant->SetRange(1, stock > 0 ? stock : 1);
				if (m_spnCant->GetValue() > (stock > 0 ? stock : 1))
				{
					m_spnCant->SetValue(stock > 0 ? stock : 1);
				}
			}
		}
		break;
	}
}

void SalesDialogGUI::RefrescarCarrito()
{
	m_lstCarrito->DeleteAllItems();

	const std::vector<LineaVenta>& items = m_sistema->VerCarritoItems();
	for (size_t i = 0; i < items.size(); ++i)
	{
		const LineaVenta& lv = items[i];
		float precioVentaUnitario = lv.VerPrecioUnitario();
		float precioCompraUnitario = m_sistema->CalcularCostoLinea(lv.VerCodigoProducto(), 1, -1.0f);
		float totalCobradoLinea = lv.VerCantidad() * precioVentaUnitario;
		float totalCostoLinea = lv.VerCantidad() * precioCompraUnitario;
		float totalGananciaLinea = totalCobradoLinea - totalCostoLinea;

		long r = m_lstCarrito->InsertItem((long)i, lv.VerCodigoProducto());
		m_lstCarrito->SetItem(r, 1, wxString::Format("%d", lv.VerCantidad()));
		m_lstCarrito->SetItem(r, 2, wxString::Format("%.2f", precioVentaUnitario));
		m_lstCarrito->SetItem(r, 3, wxString::Format("%.2f", precioCompraUnitario));
		m_lstCarrito->SetItem(r, 4, wxString::Format("%.2f", totalCobradoLinea));
		m_lstCarrito->SetItem(r, 5, wxString::Format("%.2f", totalCostoLinea));
		m_lstCarrito->SetItem(r, 6, wxString::Format("%.2f", totalGananciaLinea));
	}

	if (m_lblTotalCobradoCarrito != NULL)
	{
		m_lblTotalCobradoCarrito->SetLabel(wxString::Format("%.2f", m_sistema->VerIngresoCarrito()));
	}
	if (m_lblTotalCostoCarrito != NULL)
	{
		m_lblTotalCostoCarrito->SetLabel(wxString::Format("%.2f", m_sistema->VerCostoCarrito()));
	}
	m_lblTotal->SetLabel(wxString::Format("%.2f", m_sistema->VerGananciaCarrito()));
}

void SalesDialogGUI::RefrescarHistorial()
{
	m_lstHistorial->DeleteAllItems();
	m_ventasFiltradas.clear();

	std::string fechaDesde = (m_txtFechaDesde != NULL) ? m_txtFechaDesde->GetValue().ToStdString() : "";
	std::string fechaHasta = (m_txtFechaHasta != NULL) ? m_txtFechaHasta->GetValue().ToStdString() : "";
	std::string textoFiltro = (m_txtFiltroVentas != NULL) ? m_txtFiltroVentas->GetValue().ToStdString() : "";

	std::string error;
	if (!m_sistema->FiltrarVentas(fechaDesde, fechaHasta, textoFiltro, m_ventasFiltradas, &error))
	{
		wxMessageBox(error, "Filtro de ventas", wxOK | wxICON_WARNING, this);
		ActualizarResumenFiltrado();
		return;
	}

	for (size_t i = 0; i < m_ventasFiltradas.size(); ++i)
	{
		const Venta& venta = m_ventasFiltradas[i];
		float cobrado = 0.0f;
		float costo = 0.0f;
		int unidades = 0;

		const std::vector<LineaVenta>& lineas = venta.VerLineas();
		for (size_t j = 0; j < lineas.size(); ++j)
		{
			const LineaVenta& lv = lineas[j];
			cobrado += lv.CalcularSubtotal();
			float costoUnitario = lv.TienePrecioCompraUnitario()
				? lv.VerPrecioCompraUnitario()
				: m_sistema->CalcularCostoLinea(lv.VerCodigoProducto(), 1, -1.0f);
			costo += lv.VerCantidad() * costoUnitario;
			unidades += lv.VerCantidad();
		}
		float ganancia = cobrado - costo;

		long row = m_lstHistorial->InsertItem((long)i, wxString::Format("%d", venta.VerNumeroVenta()));
		m_lstHistorial->SetItem(row, 1, venta.VerFecha());
		m_lstHistorial->SetItem(row, 2, venta.VerEmailComprador());
		m_lstHistorial->SetItem(row, 3, wxString::Format("%d", (int)lineas.size()));
		m_lstHistorial->SetItem(row, 4, wxString::Format("%d", unidades));
		m_lstHistorial->SetItem(row, 5, wxString::Format("%.2f", cobrado));
		m_lstHistorial->SetItem(row, 6, wxString::Format("%.2f", costo));
		m_lstHistorial->SetItem(row, 7, wxString::Format("%.2f", ganancia));
	}

	ActualizarResumenFiltrado();
}

void SalesDialogGUI::ActualizarResumenFiltrado()
{
	SalesSummary resumen = m_sistema->CalcularResumenVentas(m_ventasFiltradas);

	if (m_lblVentasFiltradas != NULL) {
		m_lblVentasFiltradas->SetLabel(wxString::Format("%d", resumen.cantidadVentas));
	}
	if (m_lblLineasFiltradas != NULL) {
		m_lblLineasFiltradas->SetLabel(wxString::Format("%d", resumen.cantidadLineas));
	}
	if (m_lblUnidadesFiltradas != NULL) {
		m_lblUnidadesFiltradas->SetLabel(wxString::Format("%d", resumen.cantidadUnidades));
	}
	if (m_lblTotalCobradoFiltrado != NULL) {
		m_lblTotalCobradoFiltrado->SetLabel(wxString::Format("%.2f", resumen.totalCobrado));
	}
	if (m_lblTotalCostoFiltrado != NULL) {
		m_lblTotalCostoFiltrado->SetLabel(wxString::Format("%.2f", resumen.totalCosto));
	}
	if (m_lblTotalGananciaFiltrado != NULL) {
		m_lblTotalGananciaFiltrado->SetLabel(wxString::Format("%.2f", resumen.totalGanancia));
	}
	if (m_lblPromedioCobradoFiltrado != NULL) {
		m_lblPromedioCobradoFiltrado->SetLabel(wxString::Format("%.2f", resumen.promedioCobrado));
	}
	if (m_lblPromedioCostoFiltrado != NULL) {
		m_lblPromedioCostoFiltrado->SetLabel(wxString::Format("%.2f", resumen.promedioCosto));
	}
	if (m_lblPromedioGananciaFiltrado != NULL) {
		m_lblPromedioGananciaFiltrado->SetLabel(wxString::Format("%.2f", resumen.promedioGanancia));
	}
}

void SalesDialogGUI::MostrarDetalleVentaSeleccionada()
{
	int numeroVenta = 0;
	if (!ObtenerNumeroVentaSeleccionada(numeroVenta))
	{
		wxMessageBox("Selecciona una venta para ver detalle.", "Detalle de venta", wxOK | wxICON_WARNING, this);
		return;
	}

	Venta venta;
	if (!m_sistema->BuscarVentaPorNumero(numeroVenta, venta))
	{
		wxMessageBox("No se encontro la venta seleccionada.", "Detalle de venta", wxOK | wxICON_ERROR, this);
		return;
	}

	float totalCobrado = 0.0f;
	float totalCosto = 0.0f;
	const std::vector<LineaVenta>& lineas = venta.VerLineas();

	wxDialog dlg(this,
				 wxID_ANY,
				 "Detalle de venta",
				 wxDefaultPosition,
				 wxSize(920, 520),
				 wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER);

	std::stringstream ssCabecera;
	ssCabecera << "Venta Nro: " << venta.VerNumeroVenta() << "\n";
	ssCabecera << "Fecha y hora: " << venta.VerFecha() << "\n";
	ssCabecera << "Cliente: " << venta.VerEmailComprador();

	wxBoxSizer* sizerMain = new wxBoxSizer(wxVERTICAL);
	wxStaticText* lblCabecera = new wxStaticText(
		&dlg,
		wxID_ANY,
		ssCabecera.str());
	sizerMain->Add(lblCabecera, 0, wxALL | wxEXPAND, 10);

	wxListCtrl* listDetalle = new wxListCtrl(&dlg,
											  wxID_ANY,
											  wxDefaultPosition,
											  wxDefaultSize,
											  wxLC_REPORT | wxLC_SINGLE_SEL);
	listDetalle->InsertColumn(0, "SKU");
	listDetalle->InsertColumn(1, "Cantidad");
	listDetalle->InsertColumn(2, "P. venta U.");
	listDetalle->InsertColumn(3, "P. compra U.");
	listDetalle->InsertColumn(4, "Cobrado");
	listDetalle->InsertColumn(5, "Costo");
	listDetalle->InsertColumn(6, "Ganancia");
	listDetalle->SetColumnWidth(0, 220);
	listDetalle->SetColumnWidth(1, 75);
	listDetalle->SetColumnWidth(2, 95);
	listDetalle->SetColumnWidth(3, 95);
	listDetalle->SetColumnWidth(4, 105);
	listDetalle->SetColumnWidth(5, 105);
	listDetalle->SetColumnWidth(6, 105);

	for (size_t i = 0; i < lineas.size(); ++i)
	{
		const LineaVenta& lv = lineas[i];
		float precioCompraU = lv.TienePrecioCompraUnitario()
			? lv.VerPrecioCompraUnitario()
			: m_sistema->CalcularCostoLinea(lv.VerCodigoProducto(), 1, -1.0f);
		float cobradoLinea = lv.CalcularSubtotal();
		float costoLinea = lv.VerCantidad() * precioCompraU;
		float gananciaLinea = cobradoLinea - costoLinea;
		totalCobrado += cobradoLinea;
		totalCosto += costoLinea;

		long row = listDetalle->InsertItem((long)i, lv.VerCodigoProducto());
		listDetalle->SetItem(row, 1, wxString::Format("%d", lv.VerCantidad()));
		listDetalle->SetItem(row, 2, wxString::Format("%.2f", lv.VerPrecioUnitario()));
		listDetalle->SetItem(row, 3, wxString::Format("%.2f", precioCompraU));
		listDetalle->SetItem(row, 4, wxString::Format("%.2f", cobradoLinea));
		listDetalle->SetItem(row, 5, wxString::Format("%.2f", costoLinea));
		listDetalle->SetItem(row, 6, wxString::Format("%.2f", gananciaLinea));
	}

	sizerMain->Add(listDetalle, 1, wxLEFT | wxRIGHT | wxBOTTOM | wxEXPAND, 10);

	wxStaticBoxSizer* sizerTotales = new wxStaticBoxSizer(wxHORIZONTAL, &dlg, "Totales");
	sizerTotales->Add(new wxStaticText(&dlg, wxID_ANY, wxString::Format("Cobrado: %.2f", totalCobrado)),
					  0,
					  wxALL | wxALIGN_CENTER_VERTICAL,
					  8);
	sizerTotales->Add(new wxStaticText(&dlg, wxID_ANY, wxString::Format("Costo: %.2f", totalCosto)),
					  0,
					  wxALL | wxALIGN_CENTER_VERTICAL,
					  8);
	sizerTotales->Add(new wxStaticText(&dlg, wxID_ANY, wxString::Format("Ganancia: %.2f", (totalCobrado - totalCosto))),
					  0,
					  wxALL | wxALIGN_CENTER_VERTICAL,
					  8);
	sizerMain->Add(sizerTotales, 0, wxLEFT | wxRIGHT | wxBOTTOM | wxEXPAND, 10);

	wxStdDialogButtonSizer* sizerBtn = new wxStdDialogButtonSizer();
	sizerBtn->AddButton(new wxButton(&dlg, wxID_OK));
	sizerBtn->Realize();
	sizerMain->Add(sizerBtn, 0, wxLEFT | wxRIGHT | wxBOTTOM | wxALIGN_RIGHT, 10);

	dlg.SetSizer(sizerMain);
	dlg.Layout();
	dlg.CentreOnParent();
	dlg.ShowModal();
}
