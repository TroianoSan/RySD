#ifndef TRANSPORTTX
#define TRANSPORTTX

#include <omnetpp.h>
#include <string.h>
#include <packet_m.h>


using namespace omnetpp;

class TransportTx : public cSimpleModule {
private:
    // data
    cQueue buffer;

    double msgDelay; // Esto es el tiempo adicional que va a tardar en mandar un mensaje

    simtime_t serviceTime;

    cMessage *endServiceEvent;

    cOutVector bufferSizeVector;

public:
    TransportTx();
    virtual ~TransportTx();
protected:
    virtual void initialize();
    virtual void finish();
    virtual void handleMessage(cMessage *msg);
    virtual void sendPacket();
    virtual void enqueueMsg(cMessage *msg);
};

Define_Module(TransportTx);

TransportTx::TransportTx() {
    endServiceEvent = NULL;
}

TransportTx::~TransportTx() {
    cancelAndDelete(endServiceEvent);
}

void TransportTx::initialize() {
    buffer.setName("buffer");
    bufferSizeVector.setName("bufferSize");

    msgDelay = 0.0;
    endServiceEvent = new cMessage("endService");
}

void TransportTx::finish() {
}

void TransportTx::sendPacket() {
    if (!buffer.isEmpty()) {
        // dequeue packet
        cPacket *pkt = (cPacket*) buffer.pop();
        // send packet
        send(pkt, "toOut$o");
        // start new service
        serviceTime = pkt->getDuration();
        serviceTime = (serviceTime +  (serviceTime*msgDelay));
        scheduleAt(simTime() + serviceTime, endServiceEvent);
    }
}

void TransportTx::enqueueMsg(cMessage *msg){

    if (buffer.getLength() >= (int) par("bufferSize")){
        //drop the packet
        delete msg;
        this->bubble("packet_dropped");
    }
    else{
        //enqueue the packet
        buffer.insert(msg);
        bufferSizeVector.record(buffer.getLength());

        // if server is idle
        if (!endServiceEvent-> isScheduled()){ // Si no estoy atendiendo, empiezo a
            //start Service
            scheduleAt(simTime()+0, endServiceEvent);
        }
    }
}

void TransportTx::handleMessage(cMessage *msg) {

    if (msgDelay >= 0.1){
        msgDelay -= 0.1;
    }

    if(msg->getKind() == 2) {
        alertaPacket *alertaPkt = (alertaPacket *)msg;
        msgDelay += 1.5;
        delete msg;
    } else {

        // if msg is signaling an endServiceEvent
        if (msg == endServiceEvent) {
            // if packet in buffer, send next one
            sendPacket();
        } else { // if msg is a data packet
            enqueueMsg(msg);
        }
    }
}
#endif /* QUEUE */
