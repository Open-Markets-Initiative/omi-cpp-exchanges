#pragma once

#include "../structs/ClientPacketHeader.hpp"
#include "../structs/ServerPacketHeader.hpp"

#include "DebugPacket.hpp"
#include "LoginRequestPacket.hpp"
#include "UnsequencedDataPacket.hpp"
#include "EnterOrderMessage.hpp"
#include "ReplaceOrderMessage.hpp"
#include "CancelOrderMessage.hpp"
#include "LoginAcceptedPacket.hpp"
#include "LoginRejectedPacket.hpp"
#include "SequencedDataPacket.hpp"
#include "OrderAcceptedMessage.hpp"
#include "ReplacedMessage.hpp"
#include "CanceledMessage.hpp"
#include "OrderExecutedMessage.hpp"
#include "RejectedOrderMessage.hpp"

#include "../messages/ClientHeartbeat.hpp"
#include "../messages/LogoutRequest.hpp"
#include "../messages/ServerHeartbeat.hpp"
#include "../messages/EndOfSession.hpp"
