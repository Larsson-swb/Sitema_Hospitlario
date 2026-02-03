#include <iostream>
#include <fstream>
#include <string>
#include <locale>
#include <clocale>
#include <limits>

using namespace std;

const int MAX = 100;
const int COL = 10;

/* ================= MATRICES Y CONTADORES ================= */
string pacientes[MAX][COL], medicos[MAX][COL], enfermeras[MAX][COL], consultas[MAX][COL];
int totalPacientes = 0, totalMedicos = 0, totalEnfermeras = 0, totalConsultas = 0;

/* ================= UTILIDADES ================= */
bool esNumero(const string &s) {
    if (s.empty()) return false;
    for (int i = 0; i < (int)s.length(); i++) if (!isdigit(s[i])) return false;
    return true;
}

string leerTexto(const string &msg) {
    string x;
    cout << msg;
    getline(cin >> ws, x);
    return x;
}

string leerNumero(const string &msg) {
    string x;
    do {
        x = leerTexto(msg);
        if (!esNumero(x)) cout << "\n [!] Error: Ingrese solo digitos.\n\n";
    } while (!esNumero(x));
    return x;
}

int leerOpcion() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n [!] Ingrese un numero valido: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

/* ================= GESTION DE ARCHIVOS ================= */
void guardarCSV(string nom, string mat[][COL], int total) {
    ofstream f(nom.c_str(), ios::out | ios::trunc);
    if (!f) return;
    for (int i = 0; i < total; i++) {
        for (int j = 0; j < COL; j++) f << mat[i][j] << (j < COL - 1 ? "," : "");
        f << "\n";
    }
    f.close();
}

void cargarCSV(string nom, string mat[][COL], int &total) {
    ifstream f(nom.c_str());
    if (!f) return;
    string linea; total = 0;
    while (getline(f, linea) && total < MAX) {
        string dato = ""; int c = 0;
        for (int i = 0; i <= (int)linea.size(); i++) {
            if (i == (int)linea.size() || linea[i] == ',') {
                if (c < COL) mat[total][c++] = dato;
                dato = "";
            } else dato += linea[i];
        }
        total++;
    }
    f.close();
}

/* ================= ALGORITMOS ================= */
int buscar(string mat[][COL], int total, string clave, int col = 0) {
    for (int i = 0; i < total; i++) if (mat[i][col] == clave) return i;
    return -1;
}

void eliminarFila(string mat[][COL], int &total, int pos) {
    for (int i = pos; i < total - 1; i++)
        for (int j = 0; j < COL; j++) mat[i][j] = mat[i + 1][j];
    total--;
}

void ordenarBurbuja(string mat[][COL], int total, int col) {
    for (int i = 0; i < total - 1; i++)
        for (int j = 0; j < total - i - 1; j++)
            if (mat[j][col] > mat[j + 1][col])
                for (int k = 0; k < COL; k++) swap(mat[j][k], mat[j + 1][k]);
}

/* ================= ELIMINACION EN CASCADA ================= */
void eliminarCascadaPaciente(string id) {
    // Primero borramos las consultas asociadas a ese ID de paciente
    for (int i = 0; i < totalConsultas; i++) {
        if (consultas[i][0] == id) {
            eliminarFila(consultas, totalConsultas, i);
            i--; 
        }
    }
    guardarCSV("consultas.csv", consultas, totalConsultas);
}

/* ================= ACTUALIZACIONES ================= */
void actualizarEntidad(string mat[][COL], int total, string nomArchivo, string campos[]) {
    string id = leerNumero("\n Ingrese Cedula del registro a actualizar: ");
    int pos = buscar(mat, total, id);
    if (pos == -1) { cout << "\n [!] No encontrado.\n"; return; }
    
    cout << "\n --- ACTUALIZANDO DATOS ---\n";
    for (int i = 1; i < 10; i++) {
        mat[pos][i] = leerTexto(" " + campos[i] + " (" + mat[pos][i] + "): ");
    }
    guardarCSV(nomArchivo, mat, total);
    cout << "\n [OK] Registro actualizado.\n";
}

/* ================= REGISTROS ================= */
void regPaciente() {
    if (totalPacientes >= MAX) return;
    string id = leerNumero("\n Cedula Paciente: ");
    if (buscar(pacientes, totalPacientes, id) != -1) { cout << "\n [!] Ya existe.\n"; return; }
    pacientes[totalPacientes][0] = id;
    pacientes[totalPacientes][1] = leerTexto(" Nombre: ");
    pacientes[totalPacientes][2] = leerNumero(" Edad: ");
    pacientes[totalPacientes][3] = leerNumero(" Telefono: ");
    pacientes[totalPacientes][4] = leerTexto(" Genero: ");
    pacientes[totalPacientes][5] = leerTexto(" Direccion: ");
    pacientes[totalPacientes][6] = leerTexto(" Tipo Sangre: ");
    pacientes[totalPacientes][7] = leerTexto(" Alergias: ");
    pacientes[totalPacientes][8] = leerTexto(" Correo: ");
    pacientes[totalPacientes][9] = leerTexto(" Fecha Ingreso: ");
    totalPacientes++;
    guardarCSV("pacientes.csv", pacientes, totalPacientes);
}

void regMedico() {
    if (totalMedicos >= MAX) return;
    string id = leerNumero("\n Cedula Medico: ");
    if (buscar(medicos, totalMedicos, id) != -1) return;
    medicos[totalMedicos][0] = id;
    medicos[totalMedicos][1] = leerTexto(" Nombre: ");
    medicos[totalMedicos][2] = leerTexto(" Especialidad: ");
    medicos[totalMedicos][3] = leerTexto(" Horario: ");
    medicos[totalMedicos][4] = leerTexto(" Consultorio: ");
    medicos[totalMedicos][5] = leerTexto(" Experiencia: ");
    medicos[totalMedicos][6] = leerNumero(" Telefono: ");
    medicos[totalMedicos][7] = leerTexto(" Correo: ");
    medicos[totalMedicos][8] = leerTexto(" Genero: ");
    medicos[totalMedicos][9] = leerTexto(" Estado: ");
    totalMedicos++;
    guardarCSV("medicos.csv", medicos, totalMedicos);
}

void regEnfermera() {
    if (totalEnfermeras >= MAX) return;
    string id = leerNumero("\n Cedula Enfermera: ");
    if (buscar(enfermeras, totalEnfermeras, id) != -1) return;
    enfermeras[totalEnfermeras][0] = id;
    enfermeras[totalEnfermeras][1] = leerTexto(" Nombre: ");
    enfermeras[totalEnfermeras][2] = leerTexto(" Area: ");
    enfermeras[totalEnfermeras][3] = leerTexto(" Turno: ");
    enfermeras[totalEnfermeras][4] = leerTexto(" Experiencia: ");
    enfermeras[totalEnfermeras][5] = leerNumero(" Telefono: ");
    enfermeras[totalEnfermeras][6] = leerTexto(" Correo: ");
    enfermeras[totalEnfermeras][7] = leerTexto(" Genero: ");
    enfermeras[totalEnfermeras][8] = leerTexto(" Estado: ");
    enfermeras[totalEnfermeras][9] = leerTexto(" Fecha Ingreso: ");
    totalEnfermeras++;
    guardarCSV("enfermeras.csv", enfermeras, totalEnfermeras);
}

void regConsulta() {
    if (totalConsultas >= MAX) return;
    consultas[totalConsultas][0] = leerNumero("\n Cedula Paciente: ");
    consultas[totalConsultas][1] = leerTexto(" Nombre Medico: ");
    consultas[totalConsultas][2] = leerTexto(" Fecha: ");
    consultas[totalConsultas][3] = leerTexto(" Hora: ");
    consultas[totalConsultas][4] = leerTexto(" Tipo: ");
    consultas[totalConsultas][5] = leerTexto(" Sintomas: ");
    consultas[totalConsultas][6] = leerTexto(" Diagnostico: ");
    consultas[totalConsultas][7] = leerTexto(" Receta: ");
    consultas[totalConsultas][8] = leerNumero(" Costo: ");
    consultas[totalConsultas][9] = leerTexto(" Estado Pago: ");
    totalConsultas++;
    guardarCSV("consultas.csv", consultas, totalConsultas);
}

/* ================= BUSQUEDAS ================= */
void menuBusquedas() {
    int op;
    do {
        cout << "\n =======================================";
        cout << "\n          MODULO DE BUSQUEDAS";
        cout << "\n =======================================";
        cout << "\n 1. Paciente(Cedula/Citas)  2. Paciente(Sangre)  3. Medico(Espec)";
        cout << "\n 4. Medico(Nombre)          5. Enfermera(Area)   6. Consulta(Cedula)";
        cout << "\n 7. Consulta(Fecha)         8. Consulta(Tipo)    9. Citas Pendientes";
        cout << "\n 10. Paciente(Edad)         0. Volver";
        cout << "\n ---------------------------------------";
        cout << "\n Opcion: "; op = leerOpcion();
        if (op == 0) break;
        string x = (op != 9) ? leerTexto("\n Dato a buscar: ") : "";
        cout << "\n RESULTADOS:\n --------------------------------------------------\n";
        for (int i = 0; i < MAX; i++) {
            if (op == 1 && i < totalPacientes && pacientes[i][0] == x) {
                cout << "  [PACIENTE] ID: " << pacientes[i][0] << " | Nombre: " << pacientes[i][1] << "\n  Citas:\n";
                for(int j=0; j<totalConsultas; j++) if(consultas[j][0]==x) cout << "   - " << consultas[j][2] << " | " << consultas[j][1] << "\n";
            }
            if (op == 2 && i < totalPacientes && pacientes[i][6] == x) cout << "  " << pacientes[i][1] << "\n";
            if (op == 3 && i < totalMedicos && medicos[i][2] == x) cout << "  Dr. " << medicos[i][1] << "\n";
            if (op == 4 && i < totalMedicos && medicos[i][1] == x) cout << "  ID: " << medicos[i][0] << " | " << medicos[i][2] << "\n";
            if (op == 5 && i < totalEnfermeras && enfermeras[i][2] == x) cout << "  Enf. " << enfermeras[i][1] << "\n";
            if (op == 6 && i < totalConsultas && consultas[i][0] == x) cout << "  Fecha: " << consultas[i][2] << " | Dr. " << consultas[i][1] << "\n";
            if (op == 7 && i < totalConsultas && consultas[i][2] == x) cout << "  ID Paciente: " << consultas[i][0] << "\n";
            if (op == 8 && i < totalConsultas && consultas[i][4] == x) cout << "  ID Paciente: " << consultas[i][0] << "\n";
            if (op == 9 && i < totalConsultas && (consultas[i][9] == "Pendiente" || consultas[i][9] == "pendiente")) cout << "  ID: " << consultas[i][0] << " | " << consultas[i][2] << "\n";
            if (op == 10 && i < totalPacientes && pacientes[i][2] == x) cout << "  " << pacientes[i][1] << "\n";
        }
        cout << " --------------------------------------------------\n";
    } while (op != 0);
}

/* ================= MENUS DE GESTION ================= */
void menuPacientes() {
    string c[] = {"ID","Nombre","Edad","Tel","Gen","Dir","Sangre","Alergia","Correo","Ingreso"};
    int op;
    do {
        cout << "\n --- PACIENTES ---\n 1. Registrar\n 2. Listar\n 3. Eliminar \n 4. Actualizar\n 5. Ordenar\n 0. Volver\n Opcion: "; op = leerOpcion();
        if (op == 1) regPaciente();
        if (op == 2) { cout << "\n ID | NOMBRE\n"; for(int i=0; i<totalPacientes; i++) cout << " " << pacientes[i][0] << " | " << pacientes[i][1] << "\n"; }
        if (op == 3) { 
            string id = leerNumero("\n Cedula a borrar: "); 
            int p = buscar(pacientes, totalPacientes, id); 
            if (p != -1) { 
                eliminarCascadaPaciente(id);
                eliminarFila(pacientes, totalPacientes, p); 
                guardarCSV("pacientes.csv", pacientes, totalPacientes);
                cout << "\n [OK] Paciente y sus consultas eliminados.\n";
            } 
        }
        if (op == 4) actualizarEntidad(pacientes, totalPacientes, "pacientes.csv", c);
        if (op == 5) { ordenarBurbuja(pacientes, totalPacientes, 1); guardarCSV("pacientes.csv", pacientes, totalPacientes); }
    } while (op != 0);
}

void menuMedicos() {
    string c[] = {"ID","Nombre","Espec","Hora","Consul","Exp","Tel","Correo","Gen","Est"};
    int op;
    do {
        cout << "\n --- MEDICOS ---\n 1. Registrar\n 2. Listar\n 3. Eliminar\n 4. Actualizar\n 5. Ordenar\n 0. Volver\n Opcion: "; op = leerOpcion();
        if (op == 1) regMedico();
        if (op == 2) { for(int i=0; i<totalMedicos; i++) cout << " " << medicos[i][0] << " | " << medicos[i][1] << " | " << medicos[i][2] << "\n"; }
        if (op == 3) { string id = leerNumero("\n Cedula: "); int p = buscar(medicos, totalMedicos, id); if (p != -1) { eliminarFila(medicos, totalMedicos, p); guardarCSV("medicos.csv", medicos, totalMedicos); } }
        if (op == 4) actualizarEntidad(medicos, totalMedicos, "medicos.csv", c);
        if (op == 5) { ordenarBurbuja(medicos, totalMedicos, 1); guardarCSV("medicos.csv", medicos, totalMedicos); }
    } while (op != 0);
}

void menuEnfermeras() {
    string c[] = {"ID","Nombre","Area","Turno","Exp","Tel","Correo","Gen","Est","Ingreso"};
    int op;
    do {
        cout << "\n --- ENFERMERAS ---\n 1. Registrar\n 2. Listar\n 3. Eliminar\n 4. Actualizar\n 5. Ordenar\n 0. Volver\n Opcion: "; op = leerOpcion();
        if (op == 1) regEnfermera();
        if (op == 2) { for(int i=0; i<totalEnfermeras; i++) cout << " " << enfermeras[i][0] << " | " << enfermeras[i][1] << " | " << enfermeras[i][2] << "\n"; }
        if (op == 3) { string id = leerNumero("\n Cedula: "); int p = buscar(enfermeras, totalEnfermeras, id); if (p != -1) { eliminarFila(enfermeras, totalEnfermeras, p); guardarCSV("enfermeras.csv", enfermeras, totalEnfermeras); } }
        if (op == 4) actualizarEntidad(enfermeras, totalEnfermeras, "enfermeras.csv", c);
        if (op == 5) { ordenarBurbuja(enfermeras, totalEnfermeras, 1); guardarCSV("enfermeras.csv", enfermeras, totalEnfermeras); }
    } while (op != 0);
}

void menuConsultas() {
    string c[] = {"ID Pac","Medico","Fecha","Hora","Tipo","Sintoma","Diag","Receta","Costo","Estado"};
    int op;
    do {
        cout << "\n --- CONSULTAS ---\n 1. Registrar\n 2. Listar\n 3. Eliminar \n 4. Actualizar\n 0. Volver\n Opcion: "; op = leerOpcion();
        if (op == 1) regConsulta();
        if (op == 2) { for(int i=0; i<totalConsultas; i++) cout << " " << consultas[i][0] << " | " << consultas[i][2] << " | " << consultas[i][1] << " | " << consultas[i][9] << "\n"; }
        if (op == 3) { 
            string id = leerNumero("\n Cedula Paciente de la cita: "); 
            int p = buscar(consultas, totalConsultas, id); 
            if (p != -1) { eliminarFila(consultas, totalConsultas, p); guardarCSV("consultas.csv", consultas, totalConsultas); } 
        }
        if (op == 4) actualizarEntidad(consultas, totalConsultas, "consultas.csv", c);
    } while (op != 0);
}

/* ================= MAIN ================= */
int main() {
    setlocale(LC_ALL, "");
    cargarCSV("pacientes.csv", pacientes, totalPacientes);
    cargarCSV("medicos.csv", medicos, totalMedicos);
    cargarCSV("enfermeras.csv", enfermeras, totalEnfermeras);
    cargarCSV("consultas.csv", consultas, totalConsultas);

    int op;
    do {
        cout << "\n =======================================";
        cout << "\n     SISTEMA HOSPITALARIO ";
        cout << "\n =======================================";
        cout << "\n 1. Pacientes\n 2. Medicos\n 3. Enfermeras\n 4. Consultas\n 5. Busquedas\n 0. Salir";
        cout << "\n ---------------------------------------";
        cout << "\n Opcion: "; op = leerOpcion();
        switch(op) {
            case 1: menuPacientes(); break;
            case 2: menuMedicos(); break;
            case 3: menuEnfermeras(); break;
            case 4: menuConsultas(); break;
            case 5: menuBusquedas(); break;
        }
    } while (op != 0);
    return 0;
}
