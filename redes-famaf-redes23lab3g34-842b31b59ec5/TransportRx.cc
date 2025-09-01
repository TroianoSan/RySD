#ifndef TRANSPORTRX
#define TRANSPORTRX

#include <omnetpp.h>
#include <string.h>
#include <packet_m.h>

using namespace omnetpp;

class TransportRx : public cSimpleModule{
    private:
        cQueue buffer;

        cMessage *endServiceEvent;

        simtime_t serviceTime;

        cOutVector bufferSizeVector;
        cOutVector packetDropVector;
        int packetsDropped = 0;

    public:
        TransportRx();
        virtual ~TransportRx();
    protected:
        virtual void initialize();
        virtual void finish();
        virtual void handleMessage(cMessage *msg);
        virtual void sendPacket();
        virtual void enqueueMsg(cMessage *msg);
};
Define_Module(TransportRx);

TransportRx::TransportRx() {
    endServiceEvent = NULL;
}

TransportRx::~TransportRx() {
    cancelAndDelete(endServiceEvent);
}

void TransportRx::initialize() {

    buffer.setName("buffer");
    bufferSizeVector.setName("bufferSize");
    packetDropVector.setName("packetDrop");

    endServiceEvent = new cMessage("endService");

}

void TransportRx::finish() {
}

void TransportRx::sendPacket(){
    if (!buffer.isEmpty()) {
        // Eliminar pkt de la cola
        cPacket *pkt = (cPacket*)buffer.pop();
        // Enviar paquete eliminado de la cola
        if (pkt->getKind() == 2){
           send(pkt,"toOut$o");
           scheduleAt(simTime() + serviceTime, endServiceEvent);
        } else {
           send(pkt, "toApp");
           serviceTime = pkt->getDuration();
           scheduleAt(simTime() + serviceTime, endServiceEvent);
        }
    }
}


void TransportRx::enqueueMsg(cMessage *msg){

    if (buffer.getLength() >= (int) par("bufferSize")){
        //drop the packet
        delete msg;
        this->bubble("packet_dropped");
        packetDropVector.record(1); // Originalmente el valor en record era 1
    }
    else{
        int umbral = 0.70 * (int) par("bufferSize");

        if (buffer.getLength() >= umbral) {
            alertaPacket *alertaPkt = new alertaPacket();
            alertaPkt->setKind(2);
            alertaPkt->setByteLength(12);
            alertaPkt->setUmbralRSP(true);
            buffer.insertBefore(buffer.front(), alertaPkt);
        }

        //enqueue packet
        buffer.insert(msg);

        //data
        bufferSizeVector.record(buffer.getLength());

        // if server is idle
        if (!endServiceEvent-> isScheduled()){ // Si no estoy atendiendo, empiezo a
            //start Service
            scheduleAt(simTime()+0, endServiceEvent);
        }

    }
}

void TransportRx::handleMessage(cMessage *msg) {

    // if msg is signaling an endServiceEvent
    if (msg == endServiceEvent) {
        // if packet in buffer, send next one
        sendPacket();
    } else { // if msg is a data packet, enqueue the packet
        enqueueMsg(msg);
    }

}

#endif
