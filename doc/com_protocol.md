# RFC: R-Type Game Communication Protocol

## Introduction

### Purpose

This document describes the binary communication protocol used in the "R-Type" game, a cooperative multiplayer Shmup-type game.
The intention is to enable anyone to develop a client that is compatible with our game server.

### Scope

This protocol covers all communications between the client and the server, including session initiation, game state transfer,
player commands, and error handling.

## Protocol Overview

### Binary Protocol

The protocol uses a binary format for efficiency and speed. Each message is structured with multiple fields,
including a header and a body.

### UDP Usage

UDP is chosen for its low latency. Messages can be lost or arrive out of sequence; hence, the protocol must handle these scenarios.

## Message Structure

### General Format

Each message follows this format:

Header: Identifies the message type, size, and other metadata.
Body: Specific data for the message.

### Message Types

Initialization: Establishes a connection between the client and server.
GameState: Transmits the current state of the game.
PlayerCommand: Sends player commands.
ServerResponse: Server response to player commands.

## Detailed Message Specifications

### Initialization Message

Field 1: Protocol version.
Field 2: Session ID.

### GameState Message

Field 1: Player positions.
Field 2: Enemy states.

### PlayerCommand Message

Field 1: Command (e.g., move, shoot).
Field 2: Command parameters.

## Examples

### Example 1: Player Connection Initialization

Client to Server: Request to Join
- Message Type: Initialization Request
- Fields:
    - Protocol Version: 1.0
    - Client ID: [Unique Client Identifier]

Server to Client: Acknowledgement
- Message Type: Initialization Acknowledgement
- Fields:
    Session ID: [Generated Session Identifier]
    Status: Success/Failure

### Example 2: Game State Update

Server to Client: Game State
- Message Type: GameState
- Fields:
    - Player Positions: [Array of Player Positions]
    - Enemy States: [Array of Enemy Types and Positions]
    - Game Time: [Current Game Time]

### Example 3: Player Command - Move

Client to Server: Move Command
- Message Type: PlayerCommand
- Fields:
    - Command Type: Move
    - Direction: Up/Down/Left/Right
    - Player ID: [Unique Player Identifier]

Server to Client: Move Acknowledgement
- Message Type: ServerResponse
- Fields:
    - Response to: Move
    - Status: Success/Failure
    - Updated Position: [New Player Position]

### Example 4: Handling Lost Messages

Scenario: Lost PlayerCommand Message
- Description: A PlayerCommand message is lost in transmission.
- Client Action: Client retransmits the command after a timeout.
- Server Action: Server processes the retransmitted command upon receipt.

### Example 5: Malformed Message Handling

Scenario: Malformed Game State Message
- Description: Server sends a GameState message with missing fields.
- Server Action: Server logs the error and re-attempts to send a complete GameState message.
- Client Action: Client ignores the malformed message and waits for the next update.

## Error Handling

### Malformed Messages

Strategy: Ignore malformed messages.
Logging: Record errors for later analysis.

### Lost or Out-of-Sequence Messages

Strategy: Use retransmission mechanisms or state recovery.

## Implementation Guidelines

### Client Implementation

Guidelines: How to implement a client in accordance with this protocol.

### Server Implementation

Guidelines: Tips for setting up the server.

## Conclusion

This document provides a framework for the development and implementation of the communication protocol for the "R-Type" game.
It is crucial that implementations adhere to these specifications to ensure a consistent and secure gaming experience.
