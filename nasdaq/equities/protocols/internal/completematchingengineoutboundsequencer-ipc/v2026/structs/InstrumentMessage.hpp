#pragma once

#include "internal/matchingengine-ipc/v2026/structs/InstrumentMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/Symbol.hpp"
#include "../types/Locate.hpp"
#include "../types/Reference.hpp"
#include "../types/RoundLot.hpp"
#include "../types/RoundLotsOnly.hpp"
#include "../types/MarketCategory.hpp"
#include "../types/FinancialStatus.hpp"
#include "../types/IssueClassification.hpp"
#include "../types/IssueSubType.hpp"
#include "../types/Authenticity.hpp"
#include "../types/ShortSaleThreshold.hpp"
#include "../types/ShortSaleRestricted.hpp"
#include "../types/RegSho.hpp"
#include "../types/IpoFlag.hpp"
#include "../types/IpoPrice.hpp"
#include "../types/LuldTier.hpp"
#include "../types/LuldReference.hpp"
#include "../types/LuldUpper.hpp"
#include "../types/LuldLower.hpp"
#include "../types/EtpFlag.hpp"
#include "../types/EtpLeverage.hpp"
#include "../types/Inverse.hpp"
#include "../types/MarketMaker.hpp"
#include "../types/PrimaryMarketMaker.hpp"
#include "../types/MarketMakerMode.hpp"
#include "../types/MarketParticipantState.hpp"
#include "../types/MwcbLevel1.hpp"
#include "../types/MwcbLevel2.hpp"
#include "../types/MwcbLevel3.hpp"
#include "../types/AverageDailyVolume.hpp"
#include "../types/Listed.hpp"
#include "../types/Engine.hpp"

namespace nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026 {

using ::nasdaq::nsmequities::matchingengine::ipc::v2026::instrument_message;

}
