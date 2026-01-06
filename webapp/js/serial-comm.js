/**
 * Serial Communication Module
 * Handles Web Serial API communication with RP2040
 */

class SerialComm {
    constructor() {
        this.port = null;
        this.reader = null;
        this.writer = null;
        this.isConnected = false;
        this.onStatusChange = null;
        this.onPokemonReceived = null;
        this.onError = null;
        this.readBuffer = '';
    }

    /**
     * Check if Web Serial API is supported
     */
    static isSupported() {
        return 'serial' in navigator;
    }

    /**
     * Connect to RP2040 via Web Serial
     */
    async connect() {
        if (!SerialComm.isSupported()) {
            throw new Error('Web Serial API not supported in this browser');
        }

        try {
            // Request a port
            this.port = await navigator.serial.requestPort();

            // Open the port
            await this.port.open({ baudRate: 115200 });

            this.isConnected = true;

            // Set up reader and writer
            const textDecoder = new TextDecoderStream();
            const readableStreamClosed = this.port.readable.pipeTo(textDecoder.writable);
            this.reader = textDecoder.readable.getReader();

            const textEncoder = new TextEncoderStream();
            const writableStreamClosed = textEncoder.readable.pipeTo(this.port.writable);
            this.writer = textEncoder.writable.getWriter();

            // Start reading
            this.startReading();

            // Send initial ping
            await this.send('PING');

            return true;
        } catch (error) {
            console.error('Connection error:', error);
            throw error;
        }
    }

    /**
     * Disconnect from RP2040
     */
    async disconnect() {
        if (this.reader) {
            await this.reader.cancel();
            this.reader = null;
        }

        if (this.writer) {
            await this.writer.close();
            this.writer = null;
        }

        if (this.port) {
            await this.port.close();
            this.port = null;
        }

        this.isConnected = false;
    }

    /**
     * Send a message to RP2040
     */
    async send(message) {
        if (!this.writer) {
            throw new Error('Not connected');
        }

        await this.writer.write(message + '\n');
    }

    /**
     * Start reading from serial port
     */
    async startReading() {
        try {
            while (true) {
                const { value, done } = await this.reader.read();

                if (done) {
                    break;
                }

                // Append to buffer
                this.readBuffer += value;

                // Process complete lines
                let newlineIndex;
                while ((newlineIndex = this.readBuffer.indexOf('\n')) >= 0) {
                    const line = this.readBuffer.substring(0, newlineIndex).trim();
                    this.readBuffer = this.readBuffer.substring(newlineIndex + 1);

                    if (line.length > 0) {
                        this.processMessage(line);
                    }
                }
            }
        } catch (error) {
            console.error('Read error:', error);
            if (this.onError) {
                this.onError(error);
            }
        }
    }

    /**
     * Process incoming message from RP2040
     */
    processMessage(message) {
        console.log('Received:', message);

        if (message.startsWith('STATUS:')) {
            const status = message.substring(7);
            if (this.onStatusChange) {
                this.onStatusChange(status);
            }
        }
        else if (message.startsWith('POKEMON:')) {
            const jsonData = message.substring(8);
            try {
                const pokemon = JSON.parse(jsonData);
                if (this.onPokemonReceived) {
                    this.onPokemonReceived(pokemon);
                }
            } catch (error) {
                console.error('Failed to parse Pokemon JSON:', error);
            }
        }
        else if (message.startsWith('ERROR:')) {
            const error = message.substring(6);
            if (this.onError) {
                this.onError(error);
            }
        }
        else if (message === 'PONG') {
            console.log('Ping successful');
        }
        else if (message === 'ACK') {
            console.log('Command acknowledged');
        }
    }

    /**
     * Request status from RP2040
     */
    async requestStatus() {
        await this.send('STATUS');
    }

    /**
     * Send updated Pokemon data
     */
    async sendPokemon(pokemon) {
        const json = JSON.stringify(pokemon);
        await this.send('POKEMON:' + json);
    }

    /**
     * Request trade back to Game Boy
     */
    async requestTradeBack() {
        await this.send('TRADE_BACK');
    }
}
