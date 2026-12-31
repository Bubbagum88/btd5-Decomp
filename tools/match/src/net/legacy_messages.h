// What the phones and the matchmaking server say to each other. Class names and tags are in the binary, field names are ours.
#pragma once
#include "network_message.h"

int GetMatchPlatform();                                  // 0x7bda14
int GetGameVersion();                               // 0x7bda3c

// A message that is only its tag.
class CStringNetworkMessage : public CNetworkMessage {
public:
  CStringNetworkMessage(const std::string &t) {
    tag = t;
    Write(tag);
  }
  virtual bool Decode(const CNetworkMessage &message) {
    data = message.data;
    std::string text;
    return Read(text) && text == tag;
  }
  std::string tag;                                  // +0x40
};

namespace LegacyNet {
// "Find me an opponent": two strings are empty in a quick match, a player and a match in a private one.
class CLookingForGameMessage : public CNetworkMessage {
public:
  CLookingForGameMessage(int r, const std::string &a, const std::string &b, float s) : rating(r), spread(s), player(a), match(b) {
    tag = "PLZ";
    platform = GetMatchPlatform();
    version = GetGameVersion();
    Write(tag);
    Write(rating);
    Write(spread);
    Write(platform);
    Write(version);
    Write(player);
    Write(match);
  }
  virtual bool Decode(CNetworkMessage &message) {
    data = message.data;
    std::string text = tag;
    return Read(text) && Read(rating) && Read(spread) && Read(platform) && Read(version) && Read(player) && Read(match) && text == tag;
  }
  std::string tag;                                  // +0x40
  int rating;                                       // +0x58
  float spread;
  int platform, version;                            // +0x60
  std::string player, match;                        // +0x68
};

class CCreatePrivateMatchMessage : public CNetworkMessage {
public:
  CCreatePrivateMatchMessage(const std::string &p) : tag("CPM"), platform(GetMatchPlatform()), version(GetGameVersion()), player(p) {
    Write(tag);
    Write(platform);
    Write(version);
    Write(player);
  }
  virtual bool Decode(CNetworkMessage &message) {
    data = message.data;
    std::string text = tag;
    return Read(text) && Read(platform) && Read(version) && Read(player) && text == tag && !player.empty();
  }
  std::string tag;                                  // +0x40
  int platform, version;                            // +0x58
  std::string player;                               // +0x60
};

class CInvitePlayerToMatchMessage : public CNetworkMessage {
public:
  CInvitePlayerToMatchMessage(const std::string &m, const std::vector<std::string> &p) : tag("IPM"), match(m), players(p) {
    Write(tag);
    Write(match);
    Write((unsigned)players.size());
    for (unsigned i = 0; i < players.size(); ++i) Write(players[i]);
  }
  virtual bool Decode(CNetworkMessage &message) {
    data = message.data;
    std::string text = tag;
    if (Read(text) && Read(match) && text == tag) {
      unsigned count;
      if (Read(count)) {
        bool ok = true;
        for (unsigned i = 0; ok && i < count; ++i) {
          std::string text;
          ok = Read(text);
          if (ok) players.push_back(text);
        }
        return ok && !match.empty();
      }
    }
    return false;
  }
  std::string tag;                                  // +0x40
  std::string match;                                // +0x58
  std::vector<std::string> players;                 // +0x70
};

class CFindInvitedGamesMessage : public CNetworkMessage {
public:
  CFindInvitedGamesMessage(const std::string &p) : tag("FIG"), player(p) {
    Write(tag);
    Write(player);
  }
  virtual bool Decode(CNetworkMessage &message) {
    data = message.data;
    std::string text = tag;
    return Read(text) && Read(player) && text == tag && !player.empty();
  }
  std::string tag;                                  // +0x40
  std::string player;                               // +0x58
};

// Goes to the other phone and straight back, with the time it was sent.
class CLatencyTestMessage : public CNetworkMessage {
public:
  CLatencyTestMessage(unsigned long t, int s, int a, int b) : time(t), side(s), unknown4c(a), unknown50(b), tag("ECHO") {
    Write(tag);
    Write(time);
    Write(side);
    Write(unknown4c);
    Write(unknown50);
  }
  virtual bool Decode(const CNetworkMessage &message) {
    data = message.data;
    std::string text = tag;
    if (Read(text) && text == tag && Read(time) && Read(side) && Read(unknown4c)) {
      if (!Read(unknown50)) unknown50 = 0;
      return true;
    }
    return false;
  }
  unsigned long time;                               // +0x40, ms
  int side;                                         // +0x48, 1 = sent by the left side
  int unknown4c, unknown50;
  std::string tag;                                  // +0x58
};

class CSpecifyMatchTicketMessage : public CNetworkMessage {
public:
  CSpecifyMatchTicketMessage(int t, int u, float a, float b, bool f, const std::string &p)
      : tag("TKT"), ticket(t), unknown5c(u), unknown60(a), unknown68(b), flag(f), text(p) {
    Write(tag);
    Write(ticket);
    Write(unknown5c);
    Write(unknown60);
    Write(unknown68);
    Write((int)flag);
    Write(text);
  }
  virtual bool Decode(const CNetworkMessage &message) {
    data = message.data;
    std::string kind = tag;
    int value;
    if (Read(kind) && kind == tag && Read(ticket) && Read(unknown5c) && Read(unknown60) && Read(unknown68) && Read(value) && Read(text)) {
      flag = value != 0;
      return true;
    }
    return false;
  }
  std::string tag;                                  // +0x40
  int ticket, unknown5c;                            // +0x58
  double unknown60, unknown68;
  bool flag;                                        // +0x70
  std::string text;                                 // +0x78
};

class CConnectedToPlayerMessage : public CStringNetworkMessage {
public:
  CConnectedToPlayerMessage() : CStringNetworkMessage("THX") {}
};
class CVersionUnsupportedMessage : public CStringNetworkMessage {
public:
  CVersionUnsupportedMessage() : CStringNetworkMessage("NUP") {}
};
class CLeftSideMessage : public CStringNetworkMessage {
public:
  CLeftSideMessage() : CStringNetworkMessage("LFT") {}
};
class CRightSideMessage : public CStringNetworkMessage {
public:
  CRightSideMessage() : CStringNetworkMessage("RGT") {}
};
class CReadyToPlayMessage : public CStringNetworkMessage {
public:
  CReadyToPlayMessage() : CStringNetworkMessage("RDY") {}
};

// The server's "here is your opponent": where the other phone is, and the ticket to show it.
class CRequestGameMessage : public CNetworkMessage {
public:
  CRequestGameMessage(std::string h, int p, unsigned long t) : host(h), port(p), ticket(t) {
    tag = "REQ";
    Write(tag);
    Write(host);
    Write(port);
    Write(ticket);
  }
  virtual bool Decode(const CNetworkMessage &message) {
    data = message.data;
    std::string text = tag;
    return Read(text) && Read(host) && Read(port) && Read(ticket) && text == tag;
  }
  std::string tag;                                  // +0x40
  std::string host;                                 // +0x58
  int port;                                         // +0x70
  unsigned long ticket;                             // +0x78
};

class CAcceptGameMessage : public CNetworkMessage {
public:
  CAcceptGameMessage(int v) : value(v) {
    tag = "ACC";
    Write(tag);
    Write(value);
  }
  virtual bool Decode(const CNetworkMessage &message) {
    data = message.data;
    std::string text = tag;
    return Read(text) && Read(value) && text == tag;
  }
  std::string tag;                                  // +0x40
  int value;                                        // +0x58
};

class CNotifyInvitedGamesMessage : public CNetworkMessage {
public:
  CNotifyInvitedGamesMessage(std::vector<std::string> g) : tag("NIG"), games(g) {
    Write(tag);
    Write((unsigned)games.size());
    for (unsigned i = 0; i < games.size(); ++i) Write(games[i]);
  }
  virtual bool Decode(const CNetworkMessage &message) {
    data = message.data;
    std::string text = tag;
    if (Read(text) && text == tag) {
      unsigned count;
      if (Read(count)) {
        bool ok = true;
        for (unsigned i = 0; ok && i < count; ++i) {
          std::string text;
          ok = Read(text);
          if (ok) games.push_back(text);
        }
        return ok;
      }
    }
    return false;
  }
  std::string tag;                                  // +0x40
  std::vector<std::string> games;                   // +0x58
};

// Answers "ECHO": the time a message took.
class CLatencyReportMessage : public CNetworkMessage {
public:
  CLatencyReportMessage(unsigned long l) : tag("ECHR"), latency(l) {
    Write(tag);
    Write(latency);
  }
  virtual bool Decode(const CNetworkMessage &message) {
    data = message.data;
    std::string text = tag;
    return Read(text) && Read(latency) && text == tag;
  }
  std::string tag;                                  // +0x40
  unsigned long latency;                            // +0x58, ms
};
}
