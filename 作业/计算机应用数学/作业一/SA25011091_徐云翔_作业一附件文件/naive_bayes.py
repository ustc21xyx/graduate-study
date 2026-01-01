import pandas as pd
import numpy as np
from sklearn.naive_bayes import CategoricalNB
from sklearn.preprocessing import LabelEncoder
from sklearn.model_selection import train_test_split
from sklearn.metrics import classification_report, confusion_matrix, accuracy_score
import matplotlib.pyplot as plt
import seaborn as sns

def load_data(train_path, test_path):
    """加载训练和测试数据"""
    # 根据作业描述定义列名
    column_names = [
        'age', 'workclass', 'fnlwgt', 'education', 'marital_status',
        'occupation', 'relationship', 'race', 'sex', 'native_country', 'income'
    ]

    # 读取数据
    train_df = pd.read_csv(train_path, header=None, names=column_names)
    test_df = pd.read_csv(test_path, header=None, names=column_names)

    return train_df, test_df

def explore_data(df, dataset_name="Dataset"):
    """探索数据集"""
    print(f"\n=== {dataset_name} Overview ===")
    print(f"Shape: {df.shape}")
    print(f"\nFirst few rows:")
    print(df.head())
    print(f"\nData types:")
    print(df.dtypes)
    print(f"\nMissing values:")
    print(df.isnull().sum())
    print(f"\nIncome distribution:")
    print(df['income'].value_counts())
    print(f"\nUnique values in categorical columns:")
    categorical_cols = df.select_dtypes(include=['object']).columns
    for col in categorical_cols:
        print(f"{col}: {df[col].nunique()} unique values")

def preprocess_data(train_df, test_df):
    """预处理数据"""
    print("\n=== Data Preprocessing ===")

    # 处理缺失值（用众数填充）
    categorical_cols = ['workclass', 'education', 'marital_status', 'occupation',
                       'relationship', 'race', 'sex', 'native_country']

    for col in categorical_cols:
        if col in train_df.columns:
            # 合并训练集和测试集的众数
            all_data = pd.concat([train_df[col], test_df[col]])
            mode_value = all_data.mode()[0]

            train_df[col] = train_df[col].fillna(mode_value)
            test_df[col] = test_df[col].fillna(mode_value)

    # 移除fnlwgt列（这个列通常对分类没有帮助）
    if 'fnlwgt' in train_df.columns:
        train_df = train_df.drop('fnlwgt', axis=1)
        test_df = test_df.drop('fnlwgt', axis=1)

    return train_df, test_df

def encode_features(train_df, test_df):
    """编码分类特征"""
    print("\n=== Feature Encoding ===")

    # 分离特征和标签
    X_train = train_df.drop('income', axis=1)
    y_train = train_df['income']
    X_test = test_df.drop('income', axis=1)
    y_test = test_df['income']

    # 对分类特征进行编码
    categorical_cols = X_train.select_dtypes(include=['object']).columns
    numerical_cols = X_train.select_dtypes(include=[np.number]).columns

    print(f"Categorical columns: {list(categorical_cols)}")
    print(f"Numerical columns: {list(numerical_cols)}")

    # 对数值特征进行分箱处理
    for col in numerical_cols:
        X_train[col] = pd.cut(X_train[col], bins=10, labels=False)
        X_test[col] = pd.cut(X_test[col], bins=10, labels=False)

    # 对所有特征使用LabelEncoder
    label_encoders = {}
    for col in X_train.columns:
        le = LabelEncoder()
        # 合并训练集和测试集来确保编码一致性
        all_values = pd.concat([X_train[col], X_test[col]], axis=0)
        le.fit(all_values)

        X_train[col] = le.transform(X_train[col])
        X_test[col] = le.transform(X_test[col])
        label_encoders[col] = le

    # 对标签进行编码
    label_encoder = LabelEncoder()
    y_train_encoded = label_encoder.fit_transform(y_train)
    y_test_encoded = label_encoder.transform(y_test)

    return X_train, X_test, y_train_encoded, y_test_encoded, label_encoder, label_encoders

def train_naive_bayes(X_train, y_train, alpha=1.0):
    """训练朴素贝叶斯分类器"""
    print(f"\n=== Training Naive Bayes Classifier (alpha={alpha}) ===")

    # 使用CategoricalNB，因为所有特征都是分类的
    nb_classifier = CategoricalNB(alpha=alpha)
    nb_classifier.fit(X_train, y_train)

    return nb_classifier

def evaluate_model(classifier, X_test, y_test, label_encoder):
    """评估模型性能"""
    print("\n=== Model Evaluation ===")

    # 进行预测
    y_pred = classifier.predict(X_test)

    # 计算准确率
    accuracy = accuracy_score(y_test, y_pred)
    print(f"Accuracy: {accuracy:.4f}")

    # 生成分类报告
    print("\nClassification Report:")
    # 获取类别名称
    class_names = label_encoder.classes_
    report = classification_report(y_test, y_pred, target_names=class_names, output_dict=True)
    print(classification_report(y_test, y_pred, target_names=class_names))

    # 生成混淆矩阵
    print("\nConfusion Matrix:")
    cm = confusion_matrix(y_test, y_pred)
    print(cm)

    # 可视化混淆矩阵
    plt.figure(figsize=(8, 6))
    sns.heatmap(cm, annot=True, fmt='d', cmap='Blues',
                xticklabels=class_names, yticklabels=class_names)
    plt.title('Confusion Matrix')
    plt.ylabel('True Label')
    plt.xlabel('Predicted Label')
    plt.tight_layout()
    plt.savefig('confusion_matrix.png', dpi=300, bbox_inches='tight')
    plt.show()

    return y_pred, accuracy, report

def save_predictions(test_df, y_pred, label_encoder, output_path):
    """保存预测结果"""
    print(f"\n=== Saving Predictions to {output_path} ===")

    # 将预测结果转换回原始标签
    y_pred_labels = label_encoder.inverse_transform(y_pred)

    # 创建结果数据框
    result_df = test_df.copy()
    result_df['predicted_income'] = y_pred_labels

    # 保存到CSV
    result_df.to_csv(output_path, index=False)
    print(f"Predictions saved to {output_path}")

    # 显示预测分布
    print("\nPredicted income distribution:")
    print(result_df['predicted_income'].value_counts())

def analyze_alpha_effect(X_train, y_train, X_test, y_test, label_encoder, alphas=[0.1, 0.5, 1.0, 2.0, 5.0]):
    """分析不同alpha参数对结果的影响"""
    print("\n=== Analyzing Effect of Different Alpha Values ===")

    results = {}

    for alpha in alphas:
        print(f"\nTesting alpha = {alpha}")

        # 训练模型
        classifier = train_naive_bayes(X_train, y_train, alpha)

        # 评估模型
        y_pred, accuracy, report = evaluate_model(classifier, X_test, y_test, label_encoder)

        results[alpha] = {
            'accuracy': accuracy,
            'precision': report['weighted avg']['precision'],
            'recall': report['weighted avg']['recall'],
            'f1_score': report['weighted avg']['f1-score']
        }

        print(f"Alpha {alpha}: Accuracy = {accuracy:.4f}, F1-Score = {results[alpha]['f1_score']:.4f}")

    # 可视化结果
    alphas_list = list(results.keys())
    metrics = ['accuracy', 'precision', 'recall', 'f1_score']

    plt.figure(figsize=(10, 6))
    for metric in metrics:
        values = [results[alpha][metric] for alpha in alphas_list]
        plt.plot(alphas_list, values, marker='o', label=metric.capitalize())

    plt.xlabel('Alpha (Laplace Smoothing Parameter)')
    plt.ylabel('Score')
    plt.title('Effect of Alpha on Naive Bayes Performance')
    plt.legend()
    plt.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig('alpha_effect.png', dpi=300, bbox_inches='tight')
    plt.show()

    return results

def main():
    """主函数"""
    print("=== Naive Bayes Classifier for Income Prediction ===")

    # 1. 加载数据
    print("\n1. Loading data...")
    train_df, test_df = load_data("Bayesian_Dataset_train.csv", "Bayesian_Dataset_test.csv")

    # 2. 探索数据
    print("\n2. Exploring data...")
    explore_data(train_df, "Training Dataset")
    explore_data(test_df, "Test Dataset")

    # 3. 预处理数据
    print("\n3. Preprocessing data...")
    train_df_processed, test_df_processed = preprocess_data(train_df, test_df)

    # 4. 编码特征
    print("\n4. Encoding features...")
    X_train, X_test, y_train, y_test, label_encoder, feature_encoders = encode_features(
        train_df_processed, test_df_processed)

    # 5. 训练朴素贝叶斯分类器
    print("\n5. Training Naive Bayes classifier...")
    nb_classifier = train_naive_bayes(X_train, y_train, alpha=1.0)

    # 6. 评估模型
    print("\n6. Evaluating model...")
    y_pred, accuracy, report = evaluate_model(nb_classifier, X_test, y_test, label_encoder)

    # 7. 保存预测结果
    print("\n7. Saving predictions...")
    save_predictions(test_df_processed, y_pred, label_encoder, "test_predictions.csv")

    # 8. 分析不同alpha参数的影响（可选）
    print("\n8. Analyzing effect of different alpha values...")
    alpha_results = analyze_alpha_effect(X_train, y_train, X_test, y_test, label_encoder)

    print("\n=== Analysis Complete ===")
    print(f"Files generated:")
    print(f"- test_predictions.csv: Test set with predictions")
    print(f"- confusion_matrix.png: Confusion matrix visualization")
    print(f"- alpha_effect.png: Alpha parameter effect analysis")

if __name__ == "__main__":
    main()