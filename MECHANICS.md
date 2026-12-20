<div align="center">

# Hormar Game: Game Mechanics

![Version](https://img.shields.io/badge/Version-1.3-ff7aa2?style=for-the-badge&labelColor=24292f)
![Type](https://img.shields.io/badge/Guide-Player_Handbook-38bdf8?style=for-the-badge&labelColor=24292f)

**Everything you need to know about how the game works**

</div>

---

> [!WARNING]
> **Spoilers ahead!** This file explains the rules and formulas behind the game. If you'd rather discover everything on your own, stop reading here.

## Table of Contents

- [Starting Stats](#starting-stats)
- [Combat](#combat)
- [Escaping](#escaping)
- [Honor](#honor)
- [Victory Rewards](#victory-rewards)
- [Levels and Acts](#levels-and-acts)
- [First Aid](#first-aid)
- [Bazaar](#bazaar)
- [Statistics](#statistics)

---

## Starting Stats

| Stat | Starting value |
| :--- | :---: |
| ❤️ HP | 100 |
| 💰 Mora | 1000 |
| ✨ Experience (EXP) | 100 |
| 🎖️ Level | 1 |
| 🗡️ Hit power | 15 |
| 🛡️ Honor | 100 |
| 🧪 Health potions | 1 |
| 🎟️ Lottery tickets | 0 |
| 🎒 Inventory slots | 12 |

---

## Combat

### The enemy

Before each fight, one of 10 enemies is picked at random: **Ghul, Mulus, Tirgios, Cerber, Maddok, Barbatos, Naheila, Ozhi, Szkielet**, or **Szerp**. Every enemy has **100 HP**.

The enemy's damage per turn is:

```text
enemy damage = base enemy power + random 1-10
```

- Base enemy power starts at **5** and goes up by **10** every time you level up.
- Enemy damage is rolled **once**, at the start of the fight. You see it on screen before you decide, and it never changes during the fight.
- If your honor is low, the enemy gets an extra **+1 to +3** damage (see [Honor](#honor)).

> [!NOTE]
> **Example:** You're level 1, so the base is 5. The roll gives 7, so the enemy deals **12** damage per turn.

### Fight flow

Before the fight, you choose **[ X ]** to start it or **[ E ]** to run away.

The fight is played in turns:

1. **You attack** and deal damage equal to your hit power.
2. **The enemy attacks** (if it's still alive) and deals its damage to you.

There's no randomness during the fight, so all damage is fixed. Since you strike first, if you kill the enemy with your attack, it never gets to hit back.

The fight ends when either side reaches 0 HP.

> [!IMPORTANT]
> Your HP **does not regenerate** after a fight. Keep an eye on your potions!

### Defeat

If your HP drops to 0, the game is over.

---

## Escaping

Running away counts as an **abandoned fight** in your statistics. Depending on the situation, you may also lose honor for it (see [Honor](#honor)).

---

## Honor

Honor is your reputation. You start with **100 points**, and it can never drop below 0.

### Gaining honor

Every **won fight** gives you:

```text
5-10 points + level bonus
```

| Character level | Level bonus |
| :--- | :---: |
| 1-5 | none |
| 6-10 | +1-4 |
| 11-15 | +4-8 |
| 16+ | +8-12 |

> [!NOTE]
> **Example:** At level 3, you earn 5-10 honor per win. At level 12, you earn 9-18.

### Losing honor

You lose honor by **running away from a weaker enemy**. It's a penalty for cowardice.

```text
penalty = your hit power - enemy damage   (max 25)
```

> [!NOTE]
> **Example:** You have 40 power and the enemy deals 30. You run and lose **10** honor.
> **Example:** You have 100 power and the enemy deals 20. The difference is 80, but you only lose **25** honor.

You lose **no honor** if:

- you have **50 HP or less** (running when you're hurt is a smart move),
- the enemy is **as strong or stronger** than you.

### Low honor

If you have **50 honor or less**, every enemy deals **+1 to +3** extra damage.

> [!TIP]
> Protect your honor. When it drops too low, fights get harder!

### High honor

High honor boosts the rewards for won fights:

| Honor | Bonus Mora | Bonus EXP |
| :--- | :---: | :---: |
| below 125 | none | none |
| 125-149 | +100-250 | +500-750 |
| 150-174 | +250-500 | +750-1250 |
| 175+ | +500-1000 | +1250-1650 |

The bonus is based on your honor **before** that fight.

---

## Victory Rewards

| Reward | Amount |
| :--- | :--- |
| 💰 Mora | 500-2000 (+ honor bonus) |
| ✨ EXP | 1000-3000 (+ honor bonus) |
| 🛡️ Honor | 5-10 (+ level bonus) |
| 🎒 Loot | one random item, if you have a free slot |

### Loot

After a won fight, if you have a free inventory slot, you receive one random item: **Dagger (Sztylet), Crossbow (Kusza), Monster Venom (Jad Potwora), Chainmail (Kolczuga)**, or **Blade (Ostrze)**. It goes into a random free slot. If your inventory is full (12 slots), you get no loot.

Loot items don't give any combat bonuses. You can **sell them at the [Bazaar](#bazaar)** for Mora.

---

## Levels and Acts

After each won fight, if you have **at least 3500 EXP**, you level up. A level-up gives you:

- **-3500 EXP** (the points are "spent"),
- **+1 level**,
- **+5 hit power**,
- **+1500 Mora**,
- **stronger enemies** (+10 to their base power).

You can gain **at most one level** per fight.

| Level | Act |
| :---: | :---: |
| 1-4 | 1 |
| 5-9 | 2 |
| 10-14 | 3 |
| 15+ | 4 |

---

## First Aid

A health potion **restores all your HP**, no matter how much was missing. You can't use one at full health. Every use counts toward your statistics.

---

## Bazaar

At the Bazaar, you can **sell loot** and **buy** potions, tickets, and Fury Essences.

### Selling loot

Merchants pay a fixed price per item. You say how many you want to sell (no more than you own).

| Merchant | Buys | Price per item |
| :--- | :--- | :---: |
| Kowal Borko (Blacksmith) | Blade (Ostrze) | 245 Mora |
| Kowal Borko (Blacksmith) | Dagger (Sztylet) | 260 Mora |
| Mag Lahib (Wizard) | Monster Venom (Jad Potwora) | 415 Mora |
| Tropicielka Zireael (Tracker) | Chainmail (Kolczuga) | 432 Mora |
| Tropicielka Zireael (Tracker) | Crossbow (Kusza) | 713 Mora |

> [!NOTE]
> **Example:** You sell 3 Crossbows to Zireael and get 3 × 713 = **2139 Mora**.

Selling an item frees up its inventory slot, so you can find new loot.

### Buying

| Merchant | Item | Price per item | Effect |
| :--- | :--- | :---: | :--- |
| Mag Lahib (Wizard) | Fury Essence (Esencja Furii) | 3500 Mora | **+5 hit power** per essence |
| Alchemik Ronin (Alchemist) | Health Potion (Mikstura Zdrowia) | 540 Mora | restores all HP |
| Kanciarz Mietek (Hustler) | Lottery Ticket (Los na Loterię) | 450 Mora | lets you play the lottery |

- Every purchase shows the total cost and asks you to **confirm** (`Y` / `N`).
- You can't buy more than your Mora allows.
- Fury Essences work **instantly and permanently**. They don't go into your inventory, your hit power just goes up.

> [!NOTE]
> **Example:** You buy 2 Fury Essences for 7000 Mora and your hit power goes up by 10.

### Lottery (Kanciarz Mietek)

1. Buy a ticket from Mietek (450 Mora), then choose **2. Use a ticket**.
2. Pick a number from **1 to 10**. Each play uses up one ticket.
3. A number from 1 to 10 is drawn. If it matches yours, you win **1500 Mora**.

Your chance of winning is **1 in 10**. A ticket costs 450 Mora and the prize is 1500, so on average you lose money. Treat the lottery as fun, not as a way to make money.

---

## Statistics

The **Statistics** menu shows your honor, EXP, hit power, fights played, won, and abandoned, and potions used.

The **power score** is a general rating of your character:

```text
power score = (hit power × hit power) / (max HP + 50)
```

The higher it is, the stronger your character.

---

<div align="center">

&copy; 2026 Amelia Misiek

</div>
