#include <stdio.h>
#include "pub_handler.h"
#include "nng/mqtt/packet.h"


/**
 * 
 * enum data structure that encapsulate
 * all the raft status options for each node
 * running on the raft group.
 */
enum raft_options {
    
    /**
     * the node running under this status
     * can't process write requests, is just allowed
     * to forware write requests to the leader.
     */
    RAFT_STATUS_FOLLOWER = 1,
    
    /**
     * this status flag represent the first node
     * that broadcast the election message, accepted
     * via majority qourum.
     */
    RAFT_STATUS_CANDIDATE = 2,
    
    /**
     * only one node in the raft group can be represented
     * by this flag.
     */
    RAFT_STATUS_LEADER = 3
};

enum raft_message_type {
    REPLICATION_MESSAGE = 1,
    HEARTBEATING_MESSAGE = 2,
    VOTE_MESSAGE = 3
};

struct raft {
    uint16_t term;

    enum raft_options replica_status;

    uint16_t qourum_counter;
    uint16_t majority_qourum;
};

typedef struct raft raft;

struct raft_replication_msg {
    options data;

    enum raft_message_type msg_type;

    uint16_t term;
    uint16_t log_index;
};

union options {
    pub_packet_struct publisher_msg;
    packet_subscribe sub_msg;
    packet_unsubscribe unsub_msg;
};

typedef struct raft_replication_msg raft_replication_msg;

struct raft_election_msg {
    uint16_t sender_status;
    uint16_t term;

    enum raft_message_type msg_type;
};

typedef struct raft_election_msg raft_election_msg;

extern raft *
raft_alloc();

/**
 * distributed agreement for acheiving a global
 * view of the cluster.
 */
extern void
raft_cluster_initialization(raft *nano_raft);

extern void
raft_handle_heartbeat(raft *nano_raft, const raft_election_msg *message);


extern void
raft_broadcast_vote(raft *nano_raft, const raft_election_msg *message);

extern void
raft_broadcast_heartbeat(raft *nano_raft, const raft_election_msg *message);

/**
 * this function provide a basic broadcast abstraction for spread the
 * publisher messages to the entire raft group.
 */
extern void
raft_pub_broadcaster(raft* nano_raft, const raft_replication_msg *message);

/**
 * this function help the leader to disseminate the messages sent by 
 * subscribers.
 */
extern void
raft_sub_broadcaster(raft* nano_raft, const raft_replication_msg *message);

extern raft_replication_msg *
create_replication_message();

extern raft_election_msg *
create_election_message();