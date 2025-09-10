# 手動輸入資料
Summer <- c(1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2)
Water <- c("N-N", "N-S", "S-N", "S-S", "N-N", "N-S", "S-N", "S-S",
           "N-N", "N-S", "S-N", "S-S", "N-N", "N-S", "S-N", "S-S")
Value <- c(2.65, 2.46, 2.56, 2.43, 2.53, 2.36, 2.38, 2.50,
           2.25, 1.95, 2.01, 2.14, 2.20, 2.25, 1.98, 2.37)

# 建立資料框
data <- data.frame(Summer = factor(Summer), Water = factor(Water), Value = Value)

# 查看資料框
print(data)


# 進行雙因子 ANOVA 分析
anova_result <- aov(Value ~ Summer * Water, data = data)

# 顯示 ANOVA 結果
summary(anova_result)


# 計算總平均
grand_mean <- mean(data$Value)

# 計算 SST
SST <- sum((data$Value - grand_mean)^2)

# 輸出 SST
cat("SST =", SST, "\n")

