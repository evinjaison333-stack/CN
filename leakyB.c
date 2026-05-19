#include <stdio.h>

int main() {
    int bucket_size, num_packets, out_rate;
    int incoming[100];
    int current_volume = 0;

    printf("Enter the bucket size: ");
    scanf("%d", &bucket_size);
    printf("Enter the number of inputs: ");
    scanf("%d", &num_packets);
    printf("Enter the packet outgoing rate: ");
    scanf("%d", &out_rate);

    // Phase 1: Collect all inputs first (matches required output format)
    for (int i = 0; i < num_packets; i++) {
        printf("\nEnter incoming packet size: ");
        scanf("%d", &incoming[i]);
    }

    printf("\nPacket\tSize\tStatus\t\tTransmitted\tBucket Left\n");

    // Phase 2: Process and Print
    for (int i = 0; i < num_packets; i++) {
        int size = incoming[i];
        int is_dropped = 0;

        // Check if the packet fits in the remaining space of the bucket
        if (size <= (bucket_size - current_volume)) {
            current_volume += size;
        } else {
            is_dropped = 1;
        }

        // Transmit either the outgoing rate, or whatever is left (if less than out_rate)
        int transmitted = (current_volume < out_rate) ? current_volume : out_rate;
        current_volume -= transmitted;

        printf("%-6d %-6d %-10s %-12d %-6d\n",
               i + 1, size, is_dropped ? "Dropped" : "Accepted", transmitted, current_volume);
    }

    // Phase 3: Drain whatever is left in the bucket
    while (current_volume > 0) {
        int transmitted = (current_volume < out_rate) ? current_volume : out_rate;
        current_volume -= transmitted;
        printf("Remaining :\tTransmitted: %d\tBucket Left: %d\n", transmitted, current_volume);
    }

    return 0;
}