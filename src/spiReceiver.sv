module spiReceiver (
    input clk,
    input sck,
    input mosi,
    input cs,
    output reg [15:0] data_out = 16'd0,
    output reg data_ready = 1'b0
);

    reg [15:0] shift_reg = 16'd0;
    reg [4:0] bit_count = 5'd0;

    reg sck_sync_0 = 1'b0;
    reg sck_sync_1 = 1'b0;
    reg sck_prev   = 1'b0;

    reg mosi_sync_0 = 1'b0;
    reg mosi_sync_1 = 1'b0;

    reg cs_sync_0 = 1'b1;
    reg cs_sync_1 = 1'b1;

    wire sck_rising;

    assign sck_rising = (sck_sync_1 == 1'b1) && (sck_prev == 1'b0);

    always @(posedge clk) begin
        sck_sync_0 <= sck;
        sck_sync_1 <= sck_sync_0;
        sck_prev   <= sck_sync_1;

        mosi_sync_0 <= mosi;
        mosi_sync_1 <= mosi_sync_0;

        cs_sync_0 <= cs;
        cs_sync_1 <= cs_sync_0;

        data_ready <= 1'b0;

        if (cs_sync_1 == 1'b1) begin
            bit_count <= 5'd0;
            shift_reg <= 16'd0;
        end else begin
            if (sck_rising) begin
                shift_reg <= {shift_reg[14:0], mosi_sync_1};

                if (bit_count == 5'd15) begin
                    data_out <= {shift_reg[14:0], mosi_sync_1};
                    data_ready <= 1'b1;
                    bit_count <= 5'd0;
                end else begin
                    bit_count <= bit_count + 1;
                end
            end
        end
    end

endmodule