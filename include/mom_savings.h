#ifndef GUARD_MOM_SAVINGS_H
#define GUARD_MOM_SAVINGS_H

#include "global.h"

// Hoenn & Seek (Brock, Dec 3): Mom shops 15 times less often but buys 15 at a time.
// Every threshold and cost is multiplied by MOM_BULK_FACTOR, and so is every
// quantity she buys. Decorations are the exception: she still buys one doll, at the
// higher threshold, for the doll's normal price (see Mom_GiftThreshold in mom_savings.c).
#if IS_HNS
#define MOM_BULK_FACTOR 15
#else
#define MOM_BULK_FACTOR 1
#endif

#define MOM_RANDOM_THRESHOLD (2300 * MOM_BULK_FACTOR)   // berries: once per this much saved from battles
#define MOM_BERRY_QUANTITY   (5 * MOM_BULK_FACTOR)
#define MOM_BERRY_COST       (100 * MOM_BULK_FACTOR)
#define MOM_MAX_MONEY 999999

// The table holds HnS's original single-item values; the factor is applied in code.
struct MomGiftSequential
{
    u16 itemId;
    u32 threshold;
    u32 cost;
    bool8 isDecoration;
};

void Mom_EnableSaving(bool8 enable);
bool8 Mom_IsSavingEnabled(void);
u32 Mom_GetBalance(void);
bool8 Mom_TryDepositMoney(u32 amount);
bool8 Mom_AutoDepositFromBattle(u32 amount);
bool8 Mom_TryWithdrawMoney(u32 amount);
bool8 Mom_CheckForGiftPurchase(u32 newBalance, u32 oldBalance, bool8 isAutomatic);
void Mom_EnsureInitialized(void);
void InitMomSavings(void);
bool8 Mom_TryTriggerGiftCall(void);
void Special_MomOpenDepositInput(void);
void Special_MomOpenWithdrawInput(void);

#endif // GUARD_MOM_SAVINGS_H
