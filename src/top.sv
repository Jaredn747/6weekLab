`include "src/sprite_buf_EX1.sv"

// Exercise 2 files
// `include "src/spiReceiver.sv"
// `include "src/sprite_buf_Ex2.sv"


module top (
    input CLK,

    // Comment these out for Exercise 1
    // Uncomment for Exercise 2

    // input SPI_SCK,
    // input SPI_MOSI,
    // input SPI_CS,

    output LCD_CLK,
    output LCD_DEN,
    output [4:0] LCD_R,
    output [5:0] LCD_G,
    output [4:0] LCD_B
);

    assign LCD_CLK = CLK;

    parameter H_ACTIVE = 480;
    parameter H_TOTAL  = 525;
    parameter V_ACTIVE = 272;
    parameter V_TOTAL  = 285;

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

    wire [15:0] pixel;
    wire [7:0]  read_address;

    // Your working sprite orientation
    assign read_address = {x_counter[3:0], y_counter[3:0]};



    // ex 1
  

    dp_buffer sprite_memory (
        .clk(CLK),
        .raddr(read_address),
        .rdata(pixel)
    );


    // ex 2
    /*
    wire [15:0] spi_rx_data;
    wire        spi_we;

    reg [7:0] write_addr = 8'd0;

    always @(posedge CLK) begin
        if (spi_we) begin
            write_addr <= write_addr + 1;
        end
    end

    spiReceiver my_spi_rx (
        .clk(CLK),
        .sck(SPI_SCK),
        .mosi(SPI_MOSI),
        .cs(SPI_CS),
        .data_out(spi_rx_data),
        .data_ready(spi_we)
    );

    dp_buffer sprite_memory (
        .clk(CLK),

        .raddr(read_address),
        .rdata(pixel),

        .waddr(write_addr),
        .wdata(spi_rx_data),
        .we(spi_we)
    );
    */


    reg [4:0] r_out;
    reg [5:0] g_out;
    reg [4:0] b_out;

    always @(*) begin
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