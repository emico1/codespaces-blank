// Aplicación para encontrar el bot master de un botnet
#include <iostream>
#include <iomanip>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <string>
#include <sstream>

struct Adjacents {
    int adjacents;
    std::string dirIp; 

    // constructor
    // Complejidad: O(1)
    Adjacents(int nadj=0, std::string ip="") {
        adjacents = nadj;
        dirIp = ip;
    }

    // sobrecarga el operador de ordenamiento para que la priority_queue ordene de mayor a menor por adjacents
    // Complejidad: O(1)
    bool operator<(const Adjacents &adj) const
    {
        return adjacents < adj.adjacents;
    }
};

// extrae solo la IP de una cadena con formato IP:Puerto
// Complejidad: O(n) donde n es la longitud de la cadena
std::string extractIP(const std::string &ipWithPort) {
    size_t colonPos = ipWithPort.find(':');
    if (colonPos != std::string::npos) {
        return ipWithPort.substr(0, colonPos);
    }
    return ipWithPort;
}

// lee las direcciones de ip y crea el mapa de ips a nodos
// Complejidad: O(n)
void readIPs(int n, std::unordered_map<std::string, int> &ipMap)
{
    std::string ip;
    for (int i = 0; i < n; i++) {
        std::cin >> ip;
        ipMap[ip] = i;
    }
}

// lee las incidencias y crea el grafo como una lista de adyacencias usando sets para evitar duplicados y contar fan-out único
// Complejidad: O(m)
void createGraph(int m, std::unordered_map<std::string, int> &ipMap, std::vector<std::vector<std::string>> &grafo) 
{
    std::string line;
    std::vector<std::unordered_set<std::string>> uniqueGraph(grafo.size());
    
    for (int i = 0; i < m; i++) {
        std::getline(std::cin, line);
        std::istringstream iss(line);
        
        std::string mes, dia, hora, origenConPuerto, destinoConPuerto;
        iss >> mes >> dia >> hora >> origenConPuerto >> destinoConPuerto;
        
        std::string origen = extractIP(origenConPuerto);
        std::string destino = extractIP(destinoConPuerto);
        
        if (ipMap.find(origen) != ipMap.end()) {
            int idx = ipMap[origen];
            uniqueGraph[idx].insert(destino);
        }
    }
    
    for (int i = 0; i < grafo.size(); i++) {
        for (const std::string& ip : uniqueGraph[i]) {
            grafo[i].push_back(ip);
        }
    }
}

// despliega una Lista de Adyacencias
// Complejidad: O(n + m) donde n es número de nodos y m el total de aristas
void printAdjList(std::vector<std::vector<int>> const &adjLst) {
    int n = adjLst.size();
    int m;
    std::cout << "Lista de Adyacencias" << std::endl;
    for (int source = 0; source < n; source++)
    {
        std::cout << source << ":";
        m = adjLst[source].size();
        for (int target = 0; target < m; target++) {
            std::cout << " " << adjLst[source][target];
        }
        std::cout << std::endl;
    }
}

// crea un heap usando la cantidad de adyacentes a un grafo como prioridad
// Complejidad: O(n log n)
void createHeap(const std::vector<std::vector<std::string>> &graph, std::priority_queue<Adjacents> &heap, std::unordered_map<std::string, int> &ipMap)
{
    std::unordered_map<int, std::string> reverseMap;
    
    for (auto& pair : ipMap) {
        reverseMap[pair.second] = pair.first;
    }
    
    int n = graph.size();
    for (int i = 0; i < n; i++) {
        int fanOut = graph[i].size();
        std::string ip = reverseMap[i];
        heap.push(Adjacents(fanOut, ip));
    }
}

// despliega los candidatos a bot master
// Complejidad: O(k log n) donde k es el número de candidatos con máximo fan-out
void botMaster(std::priority_queue<Adjacents> &heap) 
{
    std::priority_queue<Adjacents> tempHeap = heap;
    
    if (tempHeap.empty()) return;
    
    int maxFanOut = tempHeap.top().adjacents;
    
    std::cout << "Candidatos a Bot Master (Fan-out = " << maxFanOut << "):" << std::endl;
    
    while (!tempHeap.empty() && tempHeap.top().adjacents == maxFanOut) {
        std::cout << "dirIp: " << std::setw(15) << tempHeap.top().dirIp << std::endl;
        tempHeap.pop();
    }
}

// despliega las n direcciones Ip con mayores fan-out excluyendo los candidatos a Bot Master
// Complejidad: O(n log n)
void maxFanOut(std::priority_queue<Adjacents> &heap, int n) 
{
    std::priority_queue<Adjacents> tempHeap = heap;
    
    if (tempHeap.empty()) return;
    
    int maxFanOut = tempHeap.top().adjacents;
    
    while (!tempHeap.empty() && tempHeap.top().adjacents == maxFanOut) {
        tempHeap.pop();
    }
    
    std::cout << "Las " << n << " direcciones de Ip con mayor fan-out:" << std::endl;
    
    int count = 0;
    while (!tempHeap.empty() && count < n) {
        Adjacents top = tempHeap.top();
        std::cout << "DirIp: " << std::setw(15) << top.dirIp 
             << " fan-out: " << top.adjacents << std::endl;
        tempHeap.pop();
        count++;
    }
}

int main()
{
    int n, m;
    std::string dummy;

    std::cin >> n >> m;
    std::getline(std::cin, dummy);

    std::unordered_map<std::string, int> map; 
    std::vector<std::vector<std::string>> graph(n); 
    std::priority_queue<Adjacents> heap;

    readIPs(n, map);
    createGraph(m, map, graph);
    createHeap(graph, heap, map);
    botMaster(heap);
    maxFanOut(heap, 10);

    return 0;
}