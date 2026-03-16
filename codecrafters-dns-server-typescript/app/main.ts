import * as dgram from "node:dgram";
import { Buffer } from "node:buffer";
import DNSHeader, { Opcode, ResponseCode, type TDNSHeader } from "./header";

// You can use print statements as follows for debugging, they'll be visible when running tests.
console.log("Logs from your program will appear here!");

const defaultHeaders: TDNSHeader = {
    id: 1234,
    qr: 1 << 15,
    opcode: Opcode.STANDARD_QUERY,
    aa: 0,
    tc: 0,
    rd: 0,
    ra: 0,
    z: 0,
    rcode: ResponseCode.NO_ERROR,
    qdcount: 0,
    ancount: 0,
    nscount: 0,
    arcount: 0
}

const udpSocket: dgram.Socket = dgram.createSocket("udp4");
udpSocket.bind(2053, "127.0.0.1");

udpSocket.on("message", (data: Buffer, remoteAddr: dgram.RemoteInfo) => {
    try {
        console.log(`Received data from ${remoteAddr.address}:${remoteAddr.port}`);
        // const rdata = DNSHeader.write(defaultHeaders);
        // const response = Buffer.concat([rdata]);

        const response = Buffer.alloc(12);
        response.writeUInt16BE(0x1234, 0); // Transaction ID

        let flags = 0; // 16 bits flag
        flags |= 1 << 15; // QR: Response
        flags |= 0 << 11; // OPCODE: Standard query (4 bits)
        flags |= 0 << 10; // AA: Authoritative answer
        flags |= 0 << 9; // TC: Truncated
        flags |= 0 << 8; // RD: Recursion desired
        flags |= 0 << 7; // RA
        flags |= 0 << 4; // Z
        flags |= 0; // RCODE (4 bits)
        // flags |= 0 << 16; // QDCOUNT
        // flags |= 0 << 16; // ANCOUNT
        // flags |= 0 << 16; // NSCOUNT
        // flags |= 0 << 16; // ARCOUNT

        response.writeUInt16BE(flags, 2); // QD COUNT
        response.writeUInt16BE(0, 4);  // AN COUNT
        response.writeUInt16BE(0, 8);  // NSCOUNT
        response.writeInt16BE(0, 10); // ARCOUNT

        udpSocket.send(response, remoteAddr.port, remoteAddr.address);
    } catch (e) {
        console.log(`Error sending data: ${e}`);
    }
});
