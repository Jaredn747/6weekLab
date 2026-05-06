`include "src/sprite_buf_EX1.sv"

// using what i use for lab week 5 and a little different tho 
module top (
    input CLK,          
    output LCD_CLK,     
    output LCD_DEN,    
    output [4:0] LCD_R, 
    output [5:0] LCD_G, 
    output [4:0] LCD_B 
);

    assign LCD_CLK = CLK;

    // Timing parameters
    parameter H_ACTIVE = 480;
    parameter H_TOTAL  = 525;

    parameter V_ACTIVE = 272;
    parameter V_TOTAL  = 285;

    // Counters
    reg [9:0] x_counter = 0;
    reg [9:0] y_counter = 0;

    always @(posedge CLK) begin
        if (x_counter < H_TOTAL - 1) begin
            x_counter <= x_counter + 1;
        end else begin
            x_counter <= 0;

            if (y_counter < V_TOTAL - 1) begin
                y_counter <= y_counter + 1;
            end else begin
                y_counter <= 0;
            end
        end
    end


    assign LCD_DEN = (x_counter < H_ACTIVE) && (y_counter < V_ACTIVE);

    // Sprite memory wires
    wire [15:0] pixel;
    wire [7:0] pixel_address;

    // how to output
    assign pixel_address = {x_counter[3:0], y_counter[3:0]};

    // Sprite buffer
    dp_buffer sprite_memory (
        .clk(CLK),
        .raddr(pixel_address),
        .rdata(pixel)
    );

    reg [4:0] r_out;
    reg [5:0] g_out;
    reg [4:0] b_out;

    always @(*) begin
        // default black
        r_out = 5'd0;
        g_out = 6'd0;
        b_out = 5'd0;

        if (LCD_DEN) begin
            r_out = pixel[15:11];
            g_out = pixel[10:5];
            b_out = pixel[4:0];
        end
    end

    assign LCD_R = r_out;
    assign LCD_G = g_out;
    assign LCD_B = b_out;

endmodule