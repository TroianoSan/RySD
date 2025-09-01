simple Generator
{
    parameters:
        volatile double generationInterval; // sec
        volatile int packetByteSize;
        @display("i=block/source");
    gates:
        output out;
}

simple Queue
{
    parameters:
        volatile double serviceTime; // sec
        volatile int bufferSize;
        @display("i=block/queue;q=buffer");
    gates:
        input in;
        output out;
}

simple Sink
{
    parameters:
        @display("i=block/sink");
    gates:
        input in;
}

simple TransportTx
{
	parameters:
	    int bufferSize;
	    @display("i=block/queue;q=buffer");
	gates:
	    input toApp;
	    inout toOut;
}
simple TransportRx
{
	parameters:
	    int bufferSize;
	    @display("i=block/queue;q=buffer");
	gates:
	    output toApp;
	    inout toOut;
}


module NodeTx
{
	parameters:
	    @display("i=block/routing");
	gates:
	    output out;
	    input in;
	submodules:
	    gen: Generator {
	    	parameters:
	    	    @display("p=75,50");
	    }
	    transTx: TransportTx {
	    	parameters:
	    	    @display("p=75,190");
	    }
	connections:
	    //gen.out --> queue.in;
	    //queue.out --> out;	    
	    in --> transTx.toOut$i;
	    gen.out--> transTx.toApp;
	    transTx.toOut$o --> out;
}

module NodeRx
{
	parameters:
	    @display("i=block/routing");
	gates:
	    input in;
	    output out;
	submodules:
	    sink: Sink {
	    	parameters:
	    	    @display("p=75,50");
	    }
	    transRx: TransportRx {
	    	parameters:
	    	    @display("p=75,190");
	    }
	connections:
		//analisis
		//in --> queue.in;
		//case study 1:
		//queue.out --> { datarate = 0.5 Mbps; } --> sink.in;
		//case study 2;
		//queue.out --> { datarate = 1Mbps; } --> sink.in;
		//diseno
		
		in --> transRx.toOut$i;
		transRx.toOut$o --> out;
		//case study 1:
		transRx.toApp --> { datarate = 0.5Mbps; } --> sink.in;
		//case study2;
		//transRx.toApp --> { datarate = 1Mbps; } --> sink.in;
}


network Network
{
    @display("bgl=2");
    submodules:
        nodeTx: NodeTx {
            @display("p=30,30");
        }
        queue: Queue {
            @display("p=130,30");
        }
        queueret: Queue {
        	@display("p=130,75");
        }
        nodeRx: NodeRx {
            @display("p=230,30");
        }
    connections:
        nodeTx.out --> { datarate = 1Mbps; delay = 100us; } --> queue.in;
        
        //case study 1:
        //queue.out --> { datarate = 1Mbps; delay = 100us; } --> nodeRx.in;
        //case study 2:
        //queue.out --> { datarate = 0.5Mbps; delay = 100us; } --> nodeRx.in;
        
        //case study 1: Diseno
        queue.out --> { datarate = 1Mbps; delay = 100us; } --> nodeRx.in;
        //case study 2: Diseno
        //queue.out --> { datarate = 0.5Mbps; delay = 100us; } --> nodeRx.in;
        
        
        nodeRx.out --> { datarate = 0.5Mbps; delay = 100us; } --> queueret.in;
        queueret.out --> { datarate = 0.5Mbps; delay = 100us; } --> nodeTx.in;
}