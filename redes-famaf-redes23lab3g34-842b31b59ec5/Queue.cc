#ifndef QUEUE
#define QUEUE

#include <string.h>
#include <omnetpp.h>
#include <packet_m.h>

using namespace omnetpp;

class Queue: public cSimpleModule {
private:
    cQueue buffer;
    cMessage *endServiceEvent;

    simtime_t serviceTime;

    cOutVector bufferSizeVector;
    cOutVector packetDropVector;
    int packetsDropped = 0;

public:
    Queue();
    virtual ~Queue();
protected:

    virtual void handleMessage(cMessage *msg);
    virtual void enqueueMsg(cMessage *msg);
    virtual void initialize();
    virtual void finish();
    virtual void sendPacket();
};

Define_Module(Queue);

Queue::Queue() {
    endServiceEvent = NULL;
}

Queue::~Queue() {
    cancelAndDelete(endServiceEvent);
}

void Queue::initialize() {
    buffer.setName("buffer");
    bufferSizeVector.setName("bufferSize");
    packetDropVector.setName("packetDrop");

    endServiceEvent = new cMessage("endService");
}

void Queue::finish() {
}

void Queue::sendPacket(){
    if (!buffer.isEmpty()) {
        // dequeue packet
        cPacket *pkt = (cPacket*) buffer.pop();
        // send packet
        send(pkt, "out");
        // start new service
        serviceTime = pkt->getDuration();
        scheduleAt(simTime() + serviceTime, endServiceEvent);
    }
}

void Queue::enqueueMsg(cMessage *msg){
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
            alertaPkt->setUmbralQSP(true);
            buffer.insertBefore(buffer.front(), alertaPkt);
        }

        //enqueue the packet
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



void Queue::handleMessage(cMessage *msg) {

    // if msg is signaling an endServiceEvent
    if (msg == endServiceEvent) {
        // if packet in buffer, send next one
        sendPacket();
    } else { // if msg is a data packet, enqueue the packet
        enqueueMsg(msg);
    }
}
#endif /* QUEUE */
