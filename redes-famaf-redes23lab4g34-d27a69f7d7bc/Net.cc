#ifndef NET
#define NET

#include <string.h>
#include <omnetpp.h>
#include <packet_m.h>

using namespace omnetpp;

class Net: public cSimpleModule {
private:
    unsigned int cantnodos{0};
    bool infoadquirida{false};
    bool alternar{true};
    cQueue buffer;

    void sendPacket(Packet *pkt);
    void sendBufferPackets();
public:
    Net();
    virtual ~Net();
protected:
    virtual void initialize();
    virtual void finish();
    virtual void handleMessage(cMessage *msg);
};

Define_Module(Net);

#endif /* NET */

Net::Net() {
}

Net::~Net() {
}

void Net::initialize() {
    Packet *topoPacket = new Packet();

    topoPacket->setKind(2); // el nro 2 indica que son paquetes de info
    topoPacket->setByteLength(1000);
    topoPacket->setSource(this->getParentModule()->getIndex());
    topoPacket->setHopCount(0);
    topoPacket->setDestination(this->getParentModule()->getIndex()); // Tiene que llegar a si mismo.

    send(topoPacket, "toLnk$o", 0); // envia por la puerta 0
}

void Net::finish() {
}

void Net::sendPacket(Packet *pkt){

    int destino = pkt->getDestination();
    int fuente = this->getParentModule()->getIndex();

    int dist_izq = (destino - fuente) % cantnodos;
    int dist_der = cantnodos - dist_izq;

    int puerta_salida;

    // Nos fijamos cual es el camino mas corto
    // Si la distancia de la derecha es menor, enviar por la derecha
    if (dist_izq > dist_der){
        puerta_salida = 0;
    }
    // Si la distancia de la izquierda es menor, enviar por la izquierda
    else if (dist_der > dist_izq){
        puerta_salida = 1;
    }
    // Si la distancia de los 2 lados son iguales, ir alternando.
    else{
        puerta_salida = alternar;
        alternar = !alternar;
    }

    send(pkt, "toLnk$o", puerta_salida);
}

void Net::sendBufferPackets(){
    while (!buffer.isEmpty()){
        Packet *pkt = (Packet *) buffer.pop();
        sendPacket(pkt);
    }
}

void Net::handleMessage(cMessage *msg) {

    // All msg (events) on net are packets
    Packet *pkt = (Packet *) msg;

    // Si es el destino y es paquete de info para reconocer la topologia
    if (pkt->getDestination() == this->getParentModule()->getIndex() && pkt->getKind() == 2) {
        cantnodos = pkt->getHopCount()+1;
        infoadquirida = true;
        delete (pkt);
    }
    // If this node is the final destination, send to App
    else if (pkt->getDestination() == this->getParentModule()->getIndex()){
        send(pkt, "toApp$o");
    }

    // Si el paquete no fue generado en este nodo(Ingreso de otro nodo)
    // Entonces mandarlo por el lado donde no ingreso.
    else if(pkt->arrivedOn("toLnk$i")) {

        if (pkt->getKind() == 2) {
            pkt->setHopCount(pkt->getHopCount() + 1);
        }

        if(pkt->arrivedOn("toLnk$i", 0)) {
            send(pkt, "toLnk$o", 1);
        }

        else{
            send(pkt,"toLnk$o", 0);
        }

    }
    // If not, forward the packet to some else... to who?
    else {

        buffer.insert(pkt);

        if (infoadquirida){
            sendBufferPackets();
        }
    }
}
